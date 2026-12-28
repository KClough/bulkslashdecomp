/* Smooth motion: draws pictures between two of the game's 30 a second.
 *
 * tools/translate.py puts a note before each call that draws: which call, and for which object. The same note in the next
 * frame is the same thing. What wasn't there before moves as the camera does. */
#include <math.h>
#include <stdlib.h>
#include "main.h"
#include "port.h"
#include "state.h"
#include "../gen/addresses.h"
#include "../gen/stages.h"

#define COMMANDS (r32u(A_CommandBuf) | 0x20000000u)
#define COMMAND_NEXT (SGL + 72)
enum { MOST_COMMANDS = 0x8000 };

typedef double Matrix[3][4];

typedef struct {
    u32 site, which;
    int age;
    u16 kind, model, found, moved;   /* moved: by `shown` */
    u32 shape;
    Matrix place;                   /* a model's; of a sprite the column 3: x, y on the screen, depth; and [0][0]: how large */
    float distance, middle_x, middle_y;
    Matrix back;                    /* from here to where it was a frame ago */
    Matrix shown;                   /* from where the game has it to where it is drawn */
} Thing;

typedef struct {
    Thing *things;
    int count, room;
    Matrix view;
    int in_stage, plain_ground;     /* plain: the ground is where the camera says */
    Turning turning[2];
    float sky[2];
} Frame;
static Frame frames[2], *now = &frames[0], *before = &frames[1];
static int *table;                  /* of `before`: by site and which */
static int table_size;
static int cut = 1;                 /* the camera is somewhere else at once */

typedef struct {
    u32 site, which;
    int age;
    u16 kind;
} Note;
static Note note, command_notes[MOST_COMMANDS];
static u32 noted;                           /* so many of them may be in use */
static u32 calls[DRAW_SITES + 2], tree_calls, tree;
static int tree_age;

/* ---- who draws ---- */

/* What only tells the player something doesn't glow, though it is drawn as shots and explosions are */
int spark_kind(int kind, int which)
{
    enum { MISSILE_TRAIL = 0, LOCK_ON = 1, SWORD_TRAIL = 2, TARGET_ARROW = 3 };

    if (which == MISSILE_TRAIL || which == SWORD_TRAIL)
        return kind;
    return (kind & ~SHINES) | DULL | (which == LOCK_ON || which == TARGET_ARROW ? A_MARK : 0);
}

int object_kind(int kind, int model)
{
    enum { TAKEN = 579, TAKEN_LAST = 584, ITEMS = 640, ITEMS_LAST = 646, ITEM_1 = 648, NAVIGATOR = 649, MARKS = 656, MARKS_LAST = 659, TAKEN_7 = 699 };

    if ((model >= TAKEN && model <= TAKEN_LAST) || (model >= MARKS && model <= MARKS_LAST) || model == TAKEN_7)
        return (kind & ~SHINES_A_LITTLE) | DULL | A_MARK;       /* what was found; arrows over targets, BOMB */
    return (model >= ITEMS && model <= ITEMS_LAST) || model == ITEM_1 || model == NAVIGATOR ? (kind & ~SHINES_A_LITTLE) | DULL : kind;
}

void drawn_by(int site, int kind, int which, int age)
{
    note.site = (u32)site;
    note.age = kind & OF_A_TREE ? tree_age : age;
    note.kind = (u16)kind;
    if (kind & OF_A_TREE)
        note.which = tree << 8 | (tree_calls++ & 255);
    else
        note.which = which >= 0 ? (u32)which : 0x80000000u | calls[site]++;
}

void tree_by(int site, int kind, int which, int age)
{
    tree_age = age;
    (void)kind;
    tree = (u32)site << 12 | (u32)(which + 1);
    tree_calls = 0;
}

u32 draw_sprite_by(int site, int kind, int which, int age, u32 routine, u32 place, u32 attributes, u32 angle)
{
    const int extra = wide_only;            /* the library's count is for what the Saturn shows */
    const u32 used = r32u(SGL + 116), models = r16u(SGL + 170);
    u32 from, to, result;

    if (extra) {
        sgl_drain();
        w32u(SGL + 116, 0);
    }
    from = ((r32u(COMMAND_NEXT) | 0x20000000u) - COMMANDS) / 4;
    result = library(routine, 3, place, attributes, angle);
    to = ((r32u(COMMAND_NEXT) | 0x20000000u) - COMMANDS) / 4;

    drawn_by(site, kind, which, age);
    if (to > from && from < MOST_COMMANDS)
        command_notes[from] = note, noted = SDL_max(noted, from + 1);
    note.site = 0;
    if (extra) {
        sgl_drain();
        w32u(SGL + 116, used);
        w16u(SGL + 170, models);
    }
    return result;
}

void motion_commands(void) { memset(command_notes, 0, noted * sizeof *command_notes), noted = 0; }

static void more_things(Frame *f, int count)
{
    if (count <= f->room)
        return;
    f->room = SDL_max(count, f->room * 2 + 1024);
    f->things = realloc(f->things, (size_t)f->room * sizeof *f->things);
    if (!f->things)
        fail("Not enough memory");
}

static Thing *new_thing(const Note *n)
{
    Thing *t;

    more_things(now, now->count + 1);
    t = &now->things[now->count++];
    memset(t, 0, sizeof *t);
    t->site = n->site;
    t->which = n->which;
    t->age = n->age;
    t->kind = n->kind;
    return t;
}

int moving_model(u32 shape, const float place[3][4], float distance, float middle_x, float middle_y)
{
    Thing *t;
    int i, j;

    if (!note.site)
        return -1;
    t = new_thing(&note);
    note.site = 0;
    t->model = 1;
    t->shape = shape;
    t->distance = distance;
    t->middle_x = middle_x;
    t->middle_y = middle_y;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 4; j++)
            t->place[i][j] = place[i][j];
    return now->count - 1;
}

int thing_kind(int thing) { return thing < 0 ? 0 : now->things[thing].kind; }

int moving_sprite(u32 command, const float at[4], u16 *kind)
{
    const u32 which = (command - COMMANDS) / 4;
    Thing *t;
    int i;

    *kind = FLAT;
    if (which >= MOST_COMMANDS || !command_notes[which].site)
        return -1;
    t = new_thing(&command_notes[which]);
    for (i = 0; i < 3; i++)
        t->place[i][3] = at[i];
    t->place[0][0] = at[3];
    *kind = t->kind;
    return now->count - 1;
}

static int is_plain_ground(void);

/* ---- where it was ---- */

static int inverse(const Matrix m, Matrix to)
{
    double d = 0;
    int i, j;

    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++) {
            const int a = (j + 1) % 3, b = (j + 2) % 3, c = (i + 1) % 3, e = (i + 2) % 3;
            to[i][j] = m[a][c] * m[b][e] - m[a][e] * m[b][c];
        }
    for (i = 0; i < 3; i++)
        d += m[0][i] * to[i][0];
    if (fabs(d) < 1e-9)
        return 0;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            to[i][j] /= d;
    for (i = 0; i < 3; i++)
        to[i][3] = -(to[i][0] * m[0][3] + to[i][1] * m[1][3] + to[i][2] * m[2][3]);
    return 1;
}

static void times(const Matrix a, const Matrix b, Matrix to)
{
    int i, j;

    for (i = 0; i < 3; i++)
        for (j = 0; j < 4; j++)
            to[i][j] = a[i][0] * b[0][j] + a[i][1] * b[1][j] + a[i][2] * b[2][j] + (j == 3 ? a[i][3] : 0);
}

static void nothing(Matrix m)
{
    int i, j;

    for (i = 0; i < 3; i++)
        for (j = 0; j < 4; j++)
            m[i][j] = i == j;
}

static u32 mix(u32 site, u32 which) { return (site * 0x9E3779B1u ^ which * 0x85EBCA6Bu) >> 7; }

static void make_table(void)
{
    int i, size = 256;

    while (size < before->count * 2)
        size *= 2;
    if (size > table_size) {
        table = realloc(table, (size_t)size * sizeof *table);
        if (!table)
            fail("Not enough memory");
        table_size = size;
    }
    for (i = 0; i < table_size; i++)
        table[i] = -1;
    for (i = 0; i < before->count; i++) {
        u32 h = mix(before->things[i].site, before->things[i].which) & (u32)(table_size - 1);
        while (table[h] >= 0)
            h = (h + 1) & (u32)(table_size - 1);
        table[h] = i;
    }
}

static const Thing *same_before(const Thing *t)
{
    u32 h = mix(t->site, t->which) & (u32)(table_size - 1);

    for (; table[h] >= 0; h = (h + 1) & (u32)(table_size - 1)) {
        const Thing *b = &before->things[table[h]];
        if (b->site == t->site && b->which == t->which && b->model == t->model)
            return b;
    }
    return 0;
}

/* Is it turned so far that half of the way would look crushed? */
static int turned_far(const Matrix a, const Matrix b)
{
    int i, j;

    for (j = 0; j < 3; j++) {
        double dot = 0, la = 0, lb = 0;
        for (i = 0; i < 3; i++) {
            dot += a[i][j] * b[i][j];
            la += a[i][j] * a[i][j];
            lb += b[i][j] * b[i][j];
        }
        if (la > 0 && lb > 0 && dot < 0.5 * sqrt(la * lb))
            return 1;
    }
    return 0;
}

/* What stands far away is only a picture (far.c). When the game makes the thing itself, that may look elsewhere or be on
 * another wave. The difference goes away little by little, in the picture only. */
enum { OBJECT_SITE = 29, FAR_SITE = DRAW_SITES + 1, EASED = 256 };
static struct {
    u32 site, which, shape;
    int left, all;
    double axis[3], angle, off[3];
    int seen;
} eased[EASED];

static void turn_about(const double axis[3], double angle, Matrix m)
{
    const double c = cos(angle), s = sin(angle), x = axis[0], y = axis[1], z = axis[2], d = 1 - c;

    nothing(m);
    m[0][0] = c + x * x * d, m[0][1] = x * y * d - z * s, m[0][2] = x * z * d + y * s;
    m[1][0] = x * y * d + z * s, m[1][1] = c + y * y * d, m[1][2] = y * z * d - x * s;
    m[2][0] = x * z * d - y * s, m[2][1] = y * z * d + x * s, m[2][2] = c + z * z * d;
}

/* What was drawn a frame ago where this is now, by the game if this is a picture and the other way round */
static const Thing *other_before(const Thing *t, const Matrix at, const Matrix world_before)
{
    const u32 site = t->site == FAR_SITE ? OBJECT_SITE : FAR_SITE;
    const Thing *best = 0;
    double least = 24 * 24;
    int i, j;

    for (i = 0; i < before->count; i++) {
        const Thing *b = &before->things[i];
        double far = 0;
        if (b->site != site || !b->model || b->shape != t->shape)
            continue;
        for (j = 0; j < 3; j++) {
            const double d = world_before[j][0] * b->place[0][3] + world_before[j][1] * b->place[1][3] + world_before[j][2] * b->place[2][3] +
                             world_before[j][3] - at[j][3];
            far += d * d;
        }
        if (far < least) {
            least = far;
            best = b;
        }
    }
    return best;
}

static void ease(Thing *t, const Matrix world, const Matrix world_before)
{
    const Thing *b = same_before(t);
    Matrix a, c, turn, to;
    double w;
    int i, j, k, n = -1;

    for (i = 0; i < EASED; i++)
        if (eased[i].left && eased[i].site == t->site && eased[i].which == t->which)
            n = i;
    if (b && t->site == OBJECT_SITE && t->age < b->age)     /* another object has its number now */
        b = 0;
    if (n >= 0 && (!b || eased[n].shape != t->shape)) {
        eased[n].left = 0;
        n = -1;
    }
    if (b && t->site == OBJECT_SITE && n < 0)
        return;
    times(world, t->place, a);
    if (!b || t->site == FAR_SITE) {        /* a picture is made again now and then: it turns by steps */
        const Thing *o = b ? b : other_before(t, a, world_before);
        double r[3][3], trace, angle, off = 0;
        if (!o)
            return;
        times(world_before, o->place, c);
        for (i = 0; i < 3; i++)
            for (j = 0; j < 3; j++) {
                r[i][j] = 0;
                for (k = 0; k < 3; k++) {   /* each column's length is the scale */
                    const double la = a[0][k] * a[0][k] + a[1][k] * a[1][k] + a[2][k] * a[2][k];
                    const double lc = c[0][k] * c[0][k] + c[1][k] * c[1][k] + c[2][k] * c[2][k];
                    r[i][j] += la > 0 && lc > 0 ? c[i][k] * a[j][k] / sqrt(la * lc) : 0;
                }
            }
        trace = (r[0][0] + r[1][1] + r[2][2] - 1) / 2;
        angle = acos(SDL_clamp(trace, -1.0, 1.0));
        for (i = 0; i < 3; i++)
            off += (c[i][3] - a[i][3]) * (c[i][3] - a[i][3]);
        if ((angle < 0.01 && off < 0.05) || off > 24 * 24) {
            if (n >= 0)
                eased[n].left = 0;
            return;
        }
        /* a step of its own on the way: the way starts anew from where it is seen */
        for (i = 0; n < 0 && i < EASED; i++)
            if (!eased[i].left)
                n = i;
        if (n < 0)
            return;
        eased[n].axis[0] = r[2][1] - r[1][2];
        eased[n].axis[1] = r[0][2] - r[2][0];
        eased[n].axis[2] = r[1][0] - r[0][1];
        w = sqrt(eased[n].axis[0] * eased[n].axis[0] + eased[n].axis[1] * eased[n].axis[1] + eased[n].axis[2] * eased[n].axis[2]);
        for (i = 0; i < 3; i++) {
            eased[n].axis[i] = w > 1e-6 ? eased[n].axis[i] / w : i == 1;
            eased[n].off[i] = c[i][3] - a[i][3];
        }
        eased[n].site = t->site;
        eased[n].which = t->which;
        eased[n].shape = t->shape;
        eased[n].angle = angle;
        eased[n].left = eased[n].all = 12 + (int)(angle * 8);       /* up to a second and a bit for half a turn */
    }
    eased[n].left--;
    eased[n].seen = 1;
    w = (double)eased[n].left / eased[n].all;
    if (t->site == OBJECT_SITE)
        w = w * w * (3 - 2 * w);
    turn_about(eased[n].axis, eased[n].angle * w, turn);
    times(turn, a, to);
    for (i = 0; i < 3; i++)
        to[i][3] = a[i][3] + eased[n].off[i] * w;
    if (!inverse(t->place, c))
        return;
    times(now->view, to, a);
    times(a, c, t->shown);
    memcpy(t->place, a, sizeof a);
    t->moved = 1;
}

static void find_model(Thing *t, const Matrix camera, const Matrix world, const Matrix world_before)
{
    const Thing *b = same_before(t);
    Matrix a, c;
    double far = 0;
    int i;

    if (b) {
        if (t->kind & FLAT) {
            memcpy(a, t->place, sizeof a);
            memcpy(c, b->place, sizeof c);
        } else {
            times(world, t->place, a);
            times(world_before, b->place, c);
        }
        for (i = 0; i < 3; i++)
            far += (a[i][3] - c[i][3]) * (a[i][3] - c[i][3]);
        /* Something else has its number now, or it jumped. Some start their age again as they stand. Flat ones are in dots of
         * the screen: smoke and lights that the game moves to another place at once */
        if (far > (t->kind & FLAT ? 40.0 * 40.0 : 250.0 * 250.0) || (t->age < b->age && (t->kind & FLAT || far > 30.0 * 30.0)))
            b = 0;
        else if (turned_far(a, c)) {
            for (i = 0; i < 3; i++)         /* only its place moves */
                a[i][0] = i == 0, a[i][1] = i == 1, a[i][2] = i == 2, a[i][3] = b->place[i][3] - t->place[i][3];
            memcpy(t->back, a, sizeof a);
            t->found = 1;
            return;
        }
    }
    if (!b) {
        if (t->kind & FLAT)
            return;
        memcpy(t->back, camera, sizeof t->back);
        t->found = 1;
    } else if (inverse(t->place, a)) {
        times(b->place, a, t->back);
        t->found = 1;
    }
}

static void read_view(void)
{
    int i, j;

    now->in_stage = stage_number >= 0;
    nothing(now->view);
    if (now->in_stage)
        for (i = 0; i < 3; i++)
            for (j = 0; j < 4; j++)
                now->view[i][j] = r32s(stage_place(VIEW_MATRIX) + (u32)(j * 12 + i * 4)) / 65536.0;
}

static float number(u32 a, int bits) { return (float)((s32)(r32u(a) << (32 - bits)) >> (32 - bits) >> 6) / 1024.0f; }
static float whole(u32 a) { return (float)((s32)((u32)r16u(a) << 18) >> 18); }

static void read_turning(Turning *t, u32 a)
{
    static const u8 bits[] = { 29, 29, 29, 19, 19, 19, 19, 20, 20, 20, 20, 20, 20 };
    static const u8 places[] = { 52, 54, 56, 60, 62, 64 };
    int i;

    for (i = 0; i < 13; i++)
        t->at[i] = number(a + (u32)i * 4, bits[i]);
    for (i = 0; i < 6; i++)
        t->at[13 + i] = whole(a + places[i]);
    t->at[19] = number(a + 68, 30);
    t->at[20] = number(a + 72, 30);
    t->at[21] = number(a + 76, 24);
    t->at[22] = number(a + 80, 24);
    t->at[23] = (float)(r32u(a + 84) >> 6) / 1024.0f;          /* the table of distances: where the first line's is, */
    t->at[24] = number(a + 88, 26);                             /* and how far on the next line's and dot's */
    t->at[25] = number(a + 92, 26);
    t->at[26] = t->at[27] = 0;
}

/* The table in video memory */
static u32 tables(void) { return 0x05E00000u + ((((r16u(0x05F800BCu) & 7u) << 16 | r16u(0x05F800BEu)) << 1) & 0x7FF00u); }

/* The game moves the sky by whole dots of a screen of 320, and shows it where it was a frame ago. Where the camera really
 * looks is known: the sky stays with the horizon then */
static float higher;                        /* the stage's own place for it above the horizon */

static void read_sky(void)
{
    const double flat = hypot(now->view[2][0], now->view[2][2]);
    float y;

    if (!now->in_stage)
        return;
    now->sky[0] = (float)r32s(stage_place(SKY_X)) / 65536;
    y = (float)r32s(stage_place(SKY_Y)) / 65536;
    if (settings.smooth_motion && stage_number != 3 && flat > 0.2) {
        const float look = (float)(screen_width / 2 * 1.7320508 * now->view[2][1] / flat), off = y + look - higher;
        if (fabsf(off) > 4)
            higher = y + look;
        else
            higher += off / 16;
        y = higher - look;
    }
    now->sky[1] = y;
    if (!settings.smooth_motion) {
        now->sky[0] = SDL_floorf(now->sky[0]);
        now->sky[1] = SDL_floorf(y);
    }
}

static void view_shown(Matrix to, float part);
static int sky_there;
static float sky_row;                       /* where the horizon was last */

static int sky_shown(Turning *t, float part)
{
    int i;

    sky_there = 0;
    if (t->at[7] != 1 || t->at[8] != 0 || t->at[10] != 0 || t->at[11] != 1 || t->at[19] != -t->at[13] || t->at[20] != -t->at[14])
        return 0;
    for (i = 0; i < 2; i++) {
        float move = cut ? 0 : now->sky[i] - before->sky[i];
        move -= 2048 * roundf(move / 2048);             /* it goes around after so many dots */
        t->at[13 + i] = t->at[16 + i] = 0;
        t->at[19 + i] = move * (1 - part) - now->sky[i];
    }
    sky_there = 1;
    return 1;
}

/* The sky is a picture all around, 2048 dots. Which of its dots is in the middle of the view, and which is at the horizon;
 * 0: there is no such sky */
int sky_seen(const Turning *t, float part, float *middle, float *horizon)
{
    Matrix view;
    double flat;

    if (!now->in_stage || !sky_there)
        return 0;
    view_shown(view, part);
    flat = hypot(view[2][0], view[2][2]);
    if (flat > 0.25)                        /* straight down or up it can't be told: it is where it was */
        sky_row = (float)(screen_height / 2 - screen_width / 2 * 1.7320508 * view[2][1] / flat) + t->at[20];
    *middle = (float)(screen_width / 2) + t->at[19];
    *horizon = sky_row;
    return 1;
}

/* The Saturn shows VDP1's picture a frame late, so the game sends the ground a frame late too. Here nothing is late: this is
 * the table the game would send in the next frame. */
static void read_ground(Turning *t)
{
    enum { FROM = 0x06000000, SIZE = 0x100000 };
    static u8 kept[SIZE];

    memcpy(kept, at(FROM), SIZE);
    library(stage_place(SET_SCREEN), 1, 0);
    slLoadMatrix(stage_place(GROUND_MATRIX));
    library(stage_place(SET_SCREEN_MATRIX), 0);
    read_turning(t, A_RotScrParA);
    memcpy(at(FROM), kept, SIZE);
}

/* A place in the camera's space, and back on the screen */
static void through(const Matrix m, const Thing *t, float *x, float *y, float *w)
{
    const double z = *w, u = (*x - t->middle_x * z) / t->distance, v = (*y - t->middle_y * z) / t->distance;
    const double c = m[2][0] * u + m[2][1] * v + m[2][2] * z + m[2][3];

    *x = (float)((m[0][0] * u + m[0][1] * v + m[0][2] * z + m[0][3]) * t->distance + t->middle_x * c);
    *y = (float)((m[1][0] * u + m[1][1] * v + m[1][2] * z + m[1][3]) * t->distance + t->middle_y * c);
    *w = (float)c;
}

static void move_quad(Quad *q, const Thing *t)
{
    int j;

    for (j = 0; j < 4; j++)
        through(t->shown, t, &q->x[j], &q->y[j], &q->w[j]);
}

static void find_all(void)
{
    Matrix world, world_before, camera;
    double angle, far = 0;
    int i, j;

    read_view();
    for (i = 0; i < 2; i++)
        read_turning(&now->turning[i], tables() + (u32)i * 128);
    if (now->in_stage) {
        read_ground(&now->turning[0]);
        read_sky();
    }
    now->plain_ground = is_plain_ground();
    cut = now->in_stage != before->in_stage || !inverse(now->view, world) || !inverse(before->view, world_before);
    if (!cut) {
        times(before->view, world, camera);
        angle = camera[0][0] + camera[1][1] + camera[2][2];
        for (i = 0; i < 3; i++)
            far += (world[i][3] - world_before[i][3]) * (world[i][3] - world_before[i][3]);
        cut = angle < 1 + 2 * 0.8 || far > 400.0 * 400.0;          /* 37 degrees */
    }
    if (cut) {
        for (i = 0; i < EASED; i++)
            eased[i].left = 0;
        return;
    }
    make_table();
    for (i = 0; i < EASED; i++)
        eased[i].seen = 0;
    for (i = 0; i < now->count; i++)
        if (now->things[i].model && (now->things[i].site == OBJECT_SITE || now->things[i].site == FAR_SITE))
            ease(&now->things[i], world, world_before);
    for (i = 0; i < EASED; i++)
        if (!eased[i].seen)
            eased[i].left = 0;
    for (i = 0; i < now->count; i++)
        if (now->things[i].model)
            find_model(&now->things[i], camera, world, world_before);
    for (i = 0; i < quad_count; i++) {
        Quad *q = &quads[i];
        const Thing *t = q->thing >= 0 ? &now->things[q->thing] : 0, *b;
        double x = 0, y = 0, by = 1;
        if (t && t->moved)
            move_quad(q, t);
        memcpy(q->before_x, q->x, sizeof q->x);
        memcpy(q->before_y, q->y, sizeof q->y);
        memcpy(q->before_w, q->w, sizeof q->w);
        if (!t)
            continue;
        if (t->model) {
            if (!t->found)
                continue;
            for (j = 0; j < 4; j++)
                through(t->back, t, &q->before_x[j], &q->before_y[j], &q->before_w[j]);
            continue;
        }
        b = same_before(t);
        if (t->kind & IN_THE_WORLD) {       /* where it would have been if only the camera moved */
            const double d = screen_width / 2 * 1.7320508, z = t->place[2][3];      /* a stage sees 60 degrees */
            const double u = (t->place[0][3] - screen_width / 2) * z / d, v = (t->place[1][3] - screen_height / 2) * z / d;
            const double c = camera[2][0] * u + camera[2][1] * v + camera[2][2] * z + camera[2][3];
            if (c > 8 && z > 8) {
                x = (camera[0][0] * u + camera[0][1] * v + camera[0][2] * z + camera[0][3]) * d / c + screen_width / 2 - t->place[0][3];
                y = (camera[1][0] * u + camera[1][1] * v + camera[1][2] * z + camera[1][3]) * d / c + screen_height / 2 - t->place[1][3];
            }
            if (x * x + y * y > 400.0 * 400.0)
                x = y = 0;
        }
        if (b) {                            /* near the camera all goes by fast: what it does itself counts */
            const double u = b->place[0][3] - t->place[0][3], v = b->place[1][3] - t->place[1][3];
            const double far = (u - x) * (u - x) + (v - y) * (v - y);
            if (far <= 60.0 * 60.0 && (t->age >= b->age || far <= 12.0 * 12.0)) {
                x = u;
                y = v;
                if (t->kind & IN_THE_WORLD && t->place[0][0] > 0)
                    by = b->place[0][0] / t->place[0][0];
            }
        }
        by = SDL_clamp(by, 0.5, 2.0);       /* its size */
        for (j = 0; j < 4; j++) {
            q->before_x[j] = (float)(t->place[0][3] + x + (q->x[j] - t->place[0][3]) * by);
            q->before_y[j] = (float)(t->place[1][3] + y + (q->y[j] - t->place[1][3]) * by);
        }
    }
}

void motion_find(void)
{
    const Uint64 from = SDL_GetTicksNS();

    find_all();
    perf_add(TIME_MOTION, from);
}

int motion_cut(void) { return cut; }

void motion_forget(void)
{
    int i;

    for (i = 0; i < 2; i++)
        frames[i].count = frames[i].in_stage = frames[i].plain_ground = 0;
    for (i = 0; i < EASED; i++)
        eased[i].left = 0;
    cut = 1;
    note.site = 0;
    tree = tree_calls = 0;
    tree_age = 0;
    memset(calls, 0, sizeof calls);
    motion_commands();
}

/* The table is made anew for each frame */
void motion_state(void)
{
    int i, second = now == &frames[1];

    KEEP(second);
    if (state_loads()) {
        now = &frames[second];
        before = &frames[!second];
    }
    for (i = 0; i < 2; i++) {
        Frame *f = &frames[i];
        KEEP(f->count), KEEP(f->view), KEEP(f->in_stage), KEEP(f->plain_ground), KEEP(f->turning), KEEP(f->sky);
        if (state_loads())
            more_things(f, f->count);
        state_keep(f->things, (size_t)f->count * sizeof *f->things);
    }
    KEEP(cut), KEEP(note), KEEP(calls), KEEP(tree_calls), KEEP(tree), KEEP(tree_age);
    if (state_loads())
        motion_commands();
    KEEP(noted);
    state_keep(command_notes, noted * sizeof *command_notes);
    KEEP(eased), KEEP(higher), KEEP(sky_there), KEEP(sky_row);
}

void motion_next(void)
{
    Frame *f = before;

    before = now;
    now = f;
    now->count = 0;
    memset(calls, 0, sizeof calls);
    note.site = 0;
}

/* ---- the ground and the sky: VDP2's turning screens ---- */

/* The camera as it is shown: part of the way from the frame before to the newest one */
static void view_shown(Matrix to, float part)
{
    int i, j;

    for (i = 0; i < 3; i++)
        for (j = 0; j < 4; j++)
            to[i][j] = cut ? now->view[i][j] : before->view[i][j] + (now->view[i][j] - before->view[i][j]) * part;
}

/* From the screen to the ground's picture: (m[0] * p) / (m[2] * p) and (m[1] * p) / (m[2] * p), with p = x, y, 1.
 * m[2] * p < 0 is above the horizon. The ground is flat, with a dot for every 4 units. */
static int ground_from(const Matrix view, double m[3][3])
{
    const double corner_x = stage_number == 4 || stage_number == 6 ? 0x1000 : 0, corner_z = corner_x != 0 ? 0x3000 : 0x4000;
    Matrix world;
    double way[3][3];               /* the direction of a dot */
    int i;

    if (!inverse(view, world))
        return 0;
    for (i = 0; i < 3; i++) {
        way[i][0] = world[i][0];
        way[i][1] = world[i][1];
        way[i][2] = world[i][2] * screen_width / 2 * 1.7320508 - world[i][0] * screen_width / 2 - world[i][1] * screen_height / 2;
    }
    for (i = 0; i < 3; i++) {
        m[0][i] = ((world[0][3] - corner_x) * way[1][i] - world[1][3] * way[0][i]) / 4;
        m[1][i] = ((corner_z - world[2][3]) * way[1][i] + world[1][3] * way[2][i]) / 4;
        m[2][i] = way[1][i];
    }
    return world[1][3] < 0;
}

/* The same by the game's table, as VDP2 does it; 0: nothing is there, -1: this can't tell */
static int ground_by_table(const Turning *t, int x, int y, double to[2])
{
    const float *a = t->at;
    const u32 how = r16u(0x05F800B4u) & 255u;
    const int words = how >> 1 & 1;
    const u32 table_at = (r16u(0x05F800B6u) & 7u) << (words ? 17 : 18);
    double back[3], size[2], line[3];
    int i;

    if ((how & 13) != 1)
        return -1;
    line[0] = (double)a[23] + (double)a[24] * y + (double)a[25] * x;
    for (i = 0; i < 2; i++) {
        const u32 at = 0x05E00000u + ((table_at + ((u32)floor(line[0]) + (u32)i) * (words ? 2 : 4)) & 0x7FFFFu);
        const u32 n = words ? (u32)r16u(at) << 16 : r32u(at);
        if (n & 0x80000000u)
            return 0;
        size[i] = words ? (n >> 16) / 1024.0 : (n & 0xFFFFFFu) / 65536.0;
    }
    size[0] += (size[1] - size[0]) * (line[0] - floor(line[0]));
    line[0] = a[0] + a[3] * y + a[5] * x - a[13];
    line[1] = a[1] + a[4] * y + a[6] * x - a[14];
    line[2] = a[2] - a[15];
    for (i = 0; i < 3; i++)
        back[i] = a[13 + i] - a[16 + i];
    for (i = 0; i < 2; i++)
        to[i] = size[0] * (a[7 + i * 3] * line[0] + a[8 + i * 3] * line[1] + a[9 + i * 3] * line[2]) +
                a[7 + i * 3] * back[0] + a[8 + i * 3] * back[1] + a[9 + i * 3] * back[2] + a[16 + i] + a[19 + i];
    return 1;
}

/* The game has several tables, for some heights each, and goes from one to another at once. On the way from frame to frame
 * the ground would jump then. So the camera says where it is, if that is where the table has it */
#ifdef RENDERER_GLES                        /* without the table the card has less to do for each dot */
#define GROUND_BY_CAMERA 1
#else
#define GROUND_BY_CAMERA 0
#endif

static int is_plain_ground(void)
{
    double m[3][3], by_table[2];
    int x, y, i, k;

    if ((!settings.smooth_motion && !GROUND_BY_CAMERA) || !now->in_stage || !ground_from(now->view, m))
        return 0;
    for (y = 20; y < screen_height; y += 60)
        for (x = 40; x < screen_width; x += 120) {
            double at[3], across = 0;
            const int there = ground_by_table(&now->turning[0], x, y, by_table);
            for (i = 0; i < 3; i++)
                at[i] = m[i][0] * x + m[i][1] * y + m[i][2];
            if (there < 0)
                return 0;
            if (at[2] < 0.05 * screen_width)                /* too near to the horizon to tell */
                continue;
            for (k = 0; k < 2; k++)                         /* how far it is to the next line */
                across += fabs((at[k] + m[k][1]) / (at[2] + m[2][1]) - at[k] / at[2]);
            if (!there || fabs(at[0] / at[2] - by_table[0]) > across + 0.5 || fabs(at[1] / at[2] - by_table[1]) > across + 0.5)
                return 0;
        }
    return 1;
}

void turning_screens(Turning two[2], float part)
{
    Matrix view;
    double m[3][3];
    int i, n = 2;

    if (!now->in_stage) {
        read_turning(&two[0], tables());
        read_turning(&two[1], tables() + 128);
    } else {
        two[0] = now->turning[0];
        two[1] = now->turning[1];
        n = sky_shown(&two[1], part) ? 1 : 2;
    }
    if (now->plain_ground) {
        view_shown(view, part);
        if (ground_from(view, m)) {
            for (i = 0; i < 9; i++)
                two[0].at[i] = (float)m[i / 3][i % 3];
            two[0].at[26] = 1;
        }
    }
    if (part >= 1 || cut)
        return;
    while (n--) {
        Turning *t = &two[n];
        const Turning *b = &before->turning[n];
        float move[NUMBERS];
        if (t->at[26] != 0)
            continue;
        for (i = 0; i < NUMBERS; i++) {
            move[i] = t->at[i] - b->at[i];
            if (i == 19 || i == 20)                 /* the sky goes around after 2048 dots */
                move[i] -= 2048 * roundf(move[i] / 2048);
        }
        for (i = 7; i < 13; i++)
            if (fabsf(move[i]) > 0.35f)
                break;
        if (i < 13 || fabsf(move[23]) > 1024)       /* turned in another way, or to another table */
            continue;
        for (i = 0; i < NUMBERS; i++)
            t->at[i] -= move[i] * (1 - part);
    }
}

/* ---- */

void direction_of(float x, float y, float z, float to[3])
{
    const Frame *f = before;
    double d[3], far;
    int i;

    to[0] = to[1] = to[2] = 0;
    if (!f->in_stage)
        return;
    for (i = 0; i < 3; i++)
        d[i] = f->view[i][0] * (double)x + f->view[i][1] * (double)y + f->view[i][2] * (double)z + f->view[i][3];
    far = sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + 64 * 64);      /* near: from everywhere */
    to[0] = (float)(d[0] / far);
    to[1] = (float)(-d[1] / far);
    to[2] = (float)(d[2] / far);
}

float distance_of(float x, float y, float z)
{
    const Frame *f = before;
    double far = 0;
    int i;

    if (!f->in_stage)
        return 0;
    for (i = 0; i < 3; i++) {
        const double d = f->view[i][0] * (double)x + f->view[i][1] * (double)y + f->view[i][2] * (double)z + f->view[i][3];
        far += d * d;
    }
    return (float)sqrt(far);
}

/* From the world to the camera's space, and from there to that of the frame before; 0: nothing to go by */
int camera_seen(float to[3][4], float was[3][4], float part)
{
    Matrix view, world, back;
    int i, j;

    if (!now->in_stage || !inverse(now->view, world))
        return 0;
    view_shown(view, part);
    if (cut)
        nothing(back);
    else
        times(before->view, world, back);
    for (i = 0; i < 3; i++)
        for (j = 0; j < 4; j++) {
            to[i][j] = (float)view[i][j];
            was[i][j] = (float)back[i][j];
        }
    return 1;
}

/* The stages with a ground at the height 0 */
int ground_seen(float plane[4], float part)
{
    static const u8 has[7] = { 1, 1, 1, 0, 1, 1, 1 };         /* stage 4 is in space */
    Matrix view;
    int i;

    if (stage_number < 0 || !has[stage_number] || !now->in_stage)
        return 0;
    view_shown(view, part);
    plane[3] = 0;
    for (i = 0; i < 3; i++) {
        plane[i] = (float)view[i][1];
        plane[3] += plane[i] * (float)view[i][3];
    }
    return 1;
}
