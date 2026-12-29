/* "Object distance": shows objects before the game makes them.
 *
 * The game makes an object when the player is two squares from it, and an enemy starts to act then. That must stay, so this
 * only draws a picture of it: the object is made and run for two frames, then the memory is put back.
 * Only things that stand still are shown. */
#include <math.h>
#include "main.h"
#include "state.h"
#include "../gen/stages.h"

enum { SQUARE = 512, OBJECTS_MADE = 112, SITE = DRAW_SITES + 1, MODELS = 0x06094000, RAM = 0x06000000, LOW_RAM = 0x00200000,
       RAM_SIZE = 0x100000, STACK_SIZE = 0x4000, CHIP = 0x07FFFF00, CHIP_SIZE = 0x100 };
/* in an object, and its size */
enum { FLAGS = 0, NUMBER = 10, SHAPE = 13, RADIUS = 14, HIGH = 16, OFFSET = 44, SCALE = 68, ANGLE_Y = 90,
       AFTER = 97, HIDDEN = 100, MODEL = 102, FRAME = 104, MATRIX = 128, OBJECT = 240 };
/* in the list: 257 numbers, then for each its kind, strength, x, y, z, argument, number (and in this the room) */
enum { COUNT = 512, PLACES = 514, PLACE = 14, MOST = 512, PARTS = 8 };
enum { NEW = 0, MADE, NOTHING };
#ifdef RENDERER_GLES
enum { AT_ONCE = 2, ENOUGH = 4000000 };     /* a handheld needs 5 ms for each, and more in stage 6: no second one after 4 ms */
#else
enum { AT_ONCE = 4, ENOUGH = 0 };
#endif
enum { AGAIN = 1, WATCHED = 40, SOON = 3 };   /* AT_ONCE are made in a frame, and AGAIN made again; frames: that one must
                                                 * stand still, and until the game has made its own */

/* The kinds that stand where they are put. 100 more: some do, some drive off; 200 more: they face the player */
static const u8 standing[7][16] = {
    { 8, 10, 11, 216, 117, 221, 40, 48, 49, 51, 52, 53 },         /* targets, boxes, guns, tanks, signs, cars, boats */
    { 8, 10, 11, 216, 117, 221, 32, 35, 48, 49, 50, 52 },         /* turrets, searchlights, balloons on their ropes */
    { 10, 11, 216, 117, 40, 41, 48, 49 },                        /* cannons, hatches, flags, crates */
    { 8, 9, 10, 11, 216, 37, 42 },                           /* bombs and their places, guns of the base */
    { 8, 10, 11, 216, 117, 33, 34, 36, 37, 38, 39, 43 },         /* keycards, turrets, crushers, gates, drums */
    { 10, 11, 216, 221, 135, 63 },                                /* hover tanks, cars, crates */
    { 10, 11, 216, 117, 221, 37, 138, 63, 68 },                   /* guns in walls, rollers, barrels, the crystal */
};
typedef struct {
    u8 matrix[48], offset[12], scale[12];
    u16 model;
    s32 size;
} Part;
typedef struct { u8 state, count, near; Part parts[PARTS]; } Look;       /* near: frames that the game could have made it in */
static Look looks[MOST];
static int looks_stage = -1;
static int turn;                            /* whose turn it is to be made again */

void far_forget(void) { looks_stage = -1; }
void far_state(void) { KEEP(looks), KEEP(looks_stage), KEEP(turn); }

static int stands(int kind)
{
    int i;

    for (i = 0; i < (int)sizeof standing[0]; i++)
        if (standing[stage_number][i] % 100 == kind && kind)
            return standing[stage_number][i] / 100 + 1;
    return 0;
}

/* The game knows the ground's heights around the player only. It loads those around this place too */
static void load_heights(u32 place)
{
    const s32 x = r32s(place), z = r32s(place + 8);
    int i, k;

    w32s(stage_place(MAP_MIDDLE_X), (u32)(x + 0x1000000) & 0x3E000000u);
    w32s(stage_place(MAP_MIDDLE_Z), (u32)(z + 0x1000000) & 0x3E000000u);
    for (i = -1; i <= 1; i++)
        for (k = -1; k <= 1; k++) {
            const u32 column = (u32)((x >> 25) + k) & 31, row = (u32)((z >> 25) + i) & 31;
            library(stage_place(LOAD_MAP_SQUARE), 4, column, row, column, row);
        }
}

static u32 object(int n) { return stage_place(OBJECTS) + (u32)n * OBJECT; }

/* As draw_objects goes through them */
static void look_at(Look *l)
{
    int i, n, guard;

    l->count = 0;
    for (i = 0; i < OBJECTS_MADE; i++) {
        if ((r16u(object(i)) & 0x8003) != 0x8003)
            continue;
        for (n = i, guard = 0; n >= 0 && n < OBJECTS_MADE && guard < OBJECTS_MADE; n = r8s(object(n) + AFTER), guard++) {
            const u32 o = object(n);
            const int radius = r16u(o + RADIUS), high = r16u(o + HIGH);
            Part *p = &l->parts[l->count];
            if (r16u(o + HIDDEN) || r16u(o + FLAGS) & 0x80 || l->count == PARTS)
                continue;
            memcpy(p->matrix, at(o + MATRIX), sizeof p->matrix);
            memcpy(p->offset, at(o + OFFSET), sizeof p->offset);
            memcpy(p->scale, at(o + SCALE), sizeof p->scale);
            p->model = (u16)(r16u(o + MODEL) + r16u(o + FRAME));
            p->size = !r8u(o + SHAPE) ? radius : SDL_max(radius, high) * 4;
            l->count++;
        }
    }
}

static int moved(const Look *a, const Look *b)
{
    int i, k;

    if (a->count != b->count)
        return 1;
    for (i = 0; i < a->count; i++)
        for (k = 36; k < 48; k += 4) {          /* the matrix's place */
            u32 v, w;
            memcpy(&v, a->parts[i].matrix + k, 4);
            memcpy(&w, b->parts[i].matrix + k, 4);
            if (SDL_abs((s32)(SWAP32(v) - SWAP32(w)) >> 16) > 4)
                return 1;
        }
    return 0;
}

static int is_kept;                             /* in this frame: nothing changed since */

/* Asks the game how the thing at a place of the list looks when it is made */
static void make_look(Look *l, u32 place, int watch)
{
    static u8 kept[RAM_SIZE], kept_low[RAM_SIZE], kept_stack[STACK_SIZE];    /* some routines read what is left there */
    static u8 kept_chip[CHIP_SIZE];             /* its divider */
    static Look later;
    const u32 stack = guest_sp, player = stage_place(PLAYER) + 8;
    double dx, dz, far;
    u32 v;
    int n, i;

    if (!is_kept) {
        memcpy(kept, at(RAM), RAM_SIZE);
        memcpy(kept_low, at(LOW_RAM), RAM_SIZE);
    }
    is_kept = 1;
    memcpy(kept_chip, at(CHIP), CHIP_SIZE);
    memcpy(kept_stack, at(stack - STACK_SIZE), STACK_SIZE);
    v = guest_sp -= 16;
    w16u(stage_place(PAUSED), 0);
    library(stage_place(INIT_OBJECTS), 0);
    w32s(v, ((u32)r16s(place + 4) << 16) + 0x10000000u);
    w32s(v + 4, 0u - ((u32)r16s(place + 6) << 16));
    w32s(v + 8, ((u32)r16s(place + 8) << 16) + 0x10000000u);
    dx = (double)r32s(player) - r32s(v);        /* as far from it as when the game makes it: what is too far goes away */
    dz = (double)r32s(player + 8) - r32s(v + 8);
    far = sqrt(dx * dx + dz * dz) / (2 * SQUARE * 65536.0) + 1e-9;
    w32s(player, (u32)(s32)(r32s(v) + dx / far));
    w32s(player + 8, (u32)(s32)(r32s(v + 8) + dz / far));
    load_heights(v);
    n = (s32)library(stage_place(NEW_OBJECT), 4, r16u(place) & 255u, v, (u32)r16u(place + 10), 0u);
    l->state = NOTHING;
    if (n >= 0 && n < OBJECTS_MADE) {
        w16u(object(n) + NUMBER, r16u(place + 12) & 4095u);
        w16u(object(n) + ANGLE_Y, r16u(place) & 0xC000u);
        library(stage_place(OBJECT_TASK), 0);
        library(stage_place(OBJECT_TASK), 0);
        look_at(l);
        if (l->count)
            l->state = MADE;
        if (watch && l->count) {
            for (i = 0; i < WATCHED; i++)
                library(stage_place(OBJECT_TASK), 0);
            look_at(&later);
            if (moved(l, &later))
                l->state = NOTHING;
        }
    }
    guest_sp = stack;
    memcpy(at(RAM), kept, RAM_SIZE);
    memcpy(at(LOW_RAM), kept_low, RAM_SIZE);
    memcpy(at(CHIP), kept_chip, CHIP_SIZE);
    memcpy(at(stack - STACK_SIZE), kept_stack, STACK_SIZE);
}

static void draw_look(const Look *l, int number, int distance)
{
    const u32 view = stage_place(VIEW_MATRIX), m = guest_sp -= 48;
    int i;

    for (i = 0; i < l->count; i++) {
        const Part *p = &l->parts[i];
        const u32 model = r32u(MODELS + p->model * 4u);
        s32 on;
        if (!model)
            continue;
        memcpy(at(m), p->matrix, 48);
        slLoadMatrix(view);
        on = ball_seen(m + 36, p->size + 32);
        if (on < 0 || on >> 16 >= distance)
            continue;
        slMultiMatrix(m);
        memcpy(at(m), p->offset, 12);
        slTranslate(r32u(m), r32u(m + 4), r32u(m + 8));
        memcpy(at(m), p->scale, 12);
        slScale(r32u(m), r32u(m + 4), r32u(m + 8));
        drawn_by(SITE, 0, number * PARTS + i, 0);
        slPutPolygonS(model);
    }
    guest_sp += 48;
}

static void draw_all_far(void)
{
    const int distance = stage_number < 0 ? 0 : r16s(stage_place(VIEW_DISTANCE)) * (1 + settings.far_objects);
    u32 list;
    int i, count, x, z, wanted = AT_ONCE, again = AGAIN, next = 0;

    if (stage_number != looks_stage) {
        memset(looks, 0, sizeof looks);
        looks_stage = stage_number;
    }
    if (stage_number < 0 || (!settings.far_objects && !more_to_see()) || r16u(stage_place(NO_NEW_OBJECTS)))
        return;
    list = stage_place(PLACED_OBJECTS);
    count = SDL_min(r16u(list + COUNT), MOST);
    x = r32s(stage_place(PLAYER) + 8) >> 16;
    z = r32s(stage_place(PLAYER) + 16) >> 16;
    slPushMatrix();
    is_kept = 0;
    for (i = 0; i < count; i++) {
        const u32 p = list + PLACES + (u32)i * PLACE;
        const int number = r16u(p + 12), at_x = r16s(p + 4) + 0x1000, at_z = r16s(p + 8) + 0x1000, how = stands(r16u(p) & 255);
        if (!how || number >> 12 != r16s(stage_place(ROOM)) || r16u(stage_place(STRENGTH)) < r16u(p + 2))
            continue;
        if (r8u(stage_place(OBJECT_PLACED) + (number & 4095u))) {
            looks[i].near = SOON;
            continue;
        }
        if (SDL_abs((at_x >> 9) - (x >> 9)) > 2 || SDL_abs((at_z >> 9) - (z >> 9)) > 2)
            looks[i].near = 0;
        else if (looks[i].near == SOON)         /* the game's own are here; it makes them a frame after the player comes near */
            continue;
        else
            looks[i].near++;
        if (SDL_abs(at_x - x) > sight(distance) + SQUARE || SDL_abs(at_z - z) > sight(distance) + SQUARE)
            continue;
        if (looks[i].state == NEW && wanted) {
            const Uint64 from = SDL_GetTicksNS();
            wanted--;
            make_look(&looks[i], p, how == 2);
            if (ENOUGH && SDL_GetTicksNS() - from > ENOUGH)
                wanted = 0;
        }
        else if (how == 3 && looks[i].state == MADE && i >= turn && again && (AT_ONCE > 2 || wanted == AT_ONCE)) {
            again--;
            next = i + 1;
            make_look(&looks[i], p, 0);
        }
        if (looks[i].state == MADE) {
            draw_look(&looks[i], i, distance);
            is_kept = 0;                        /* SGL's matrices and lists */
        }
    }
    turn = again ? 0 : next;
    slPopMatrix();
}

void draw_far_objects(void)
{
    const Uint64 from = SDL_GetTicksNS();

    draw_all_far();
    perf_add(TIME_FAR, from);
}
