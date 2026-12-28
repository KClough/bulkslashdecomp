/* Wide pictures, field of view, view distance, and the panels at the sides. What the game itself decides by what is on the
 * screen stays as it was, for 320 dots. */
#include <math.h>
#include "main.h"
#include "state.h"
#include "../gen/stages.h"

enum { SQUARE = 512, SQUARES = 16, PARTS = 128, REGISTERS = 0x05F80000 };

#ifdef BULKSLASH_N3DS
int as_the_saturn(void);            /* for tests */
#endif
int stage_number = -1;
static int extra, extra_down;       /* dots on each side; above and below */
static float zoom = 1;              /* so many times as much of the world, across and down */
static float slide;                 /* of the panels: 1: at the picture's sides */
static int crossed;                 /* frames until they may go there */
static u32 hidden_object;           /* one that the game must take for out of sight */
static u16 hidden_hit;
int wide_only;

void wide_forget(void)
{
    stage_number = -1;
    hidden_object = 0;
    hidden_hit = 0;
    wide_only = crossed = 0;
}

u32 stage_place(int which)
{
    const u32 *p = &stage_places[stage_number].view_matrix;

    return p[which];
}

int play_state(void)
{
    enum { FORM = 0x8A };

    if (stage_number < 0 || r16s(stage_place(PAUSED)) || r16s(stage_place(TALK_SCENE)))
        return 0;
    return r16u(stage_place(PLAYER) + FORM) ? 2 : 1;
}

int wide_extra(void) { return extra; }
int tall_extra(void) { return extra_down; }
float panels_out(void) { return slide; }
float zoomed_out(void) { return zoom; }
int more_to_see(void) { return extra || extra_down || zoom > 1; }

/* Half of the picture, in the world's dots */
static double half_across(void) { return (screen_width / 2 + extra) * (double)zoom; }
static double half_down(void) { return (screen_height / 2 + extra_down) * (double)zoom; }
int world_extra(void) { return SDL_max((int)ceil(half_across()) - screen_width / 2, 0); }
int world_extra_down(void) { return SDL_max((int)ceil(half_down()) - screen_height / 2, 0); }

/* The view distance and what is added to it, in whole steps of the far fade */
static int farther_by(int times) { return stage_number < 0 ? 0 : (r16s(stage_place(VIEW_DISTANCE)) * times) & ~255; }
int farther(void) { return farther_by(SDL_max(settings.far_view, settings.far_objects)); }

/* ---- the panels ---- */

/* Is there anything in a cell of the two text screens? 0: numbers, 1: pictures. Both are 64 by 64 cells */
static int cell(int screen, int column, int row)
{
    const u32 character = r16u(REGISTERS + 0x28) >> (screen * 8) & 255u, pattern = r16u(REGISTERS + 0x30 + (u32)screen * 2);
    const u32 map = r16u(REGISTERS + 0x40 + (u32)screen * 4) & 63u, high = r16u(REGISTERS + 0x3C) >> (screen * 4) & 7u;
    const u32 bytes = character & 0x70 ? 64 : 32;
    u32 e, name, a, i;

    if (!(pattern & 0x8000) || character & 3)
        return 0;
    e = r16u(0x05E00000u + (((high << 6 | map) * 0x2000 + (u32)(row * 64 + column) * 2) & 0x7FFFF));
    name = pattern & 0x4000 ? (e & 0xFFF) | (pattern >> 2 & 7) << 12 : (e & 0x3FF) | (pattern & 31) << 10;
    a = 0x05E00000u + (name * 32 & 0x7FFFF);
    for (i = 0; i < bytes; i += 4)
        if (r32u(a + i))
            return 1;
    return 0;
}

/* Something goes across the places where the picture of the panels is cut (see vdp2.frag) */
static int crossing(void)
{
    int row, screen, column;

    if (extra_down && !extra) {             /* the upper half goes up, the lower one down */
        for (screen = 0; screen < 2; screen++)
            for (column = 0; column < 40; column++)
                if (cell(screen, column, 13) && cell(screen, column, 14))
                    return 1;
        return 0;
    }
    for (row = 0; row < 28; row++)
        for (screen = 0; screen < 2; screen++) {
            const int right = row < 24 ? 31 : 29, top = row < 5 && !screen;     /* there the bars over all */
            if (!screen && row > 10 && row < 14)        /* there are messages, and no panels */
                continue;
            if ((!top && cell(screen, 10, row) && cell(screen, 11, row)) || (cell(screen, right - 1, row) && cell(screen, right, row)))
                return 1;
        }
    return 0;
}

static void move_panels(void)
{
    if ((!extra && !extra_down) || !settings.panels_out) {
        slide = 0;
        return;
    }
    if (r16s(stage_place(TALK_SCENE)) || r16s(stage_place(CAMERA))) {
        slide = 0;
        crossed = 2;
        return;
    }
    if (crossing())
        crossed = 40;
    else if (crossed)
        crossed--;
    slide += crossed ? -0.125f : 0.125f;
    slide = SDL_clamp(slide, 0.0f, 1.0f);
}

void wide_frame(void)
{
    int stage = -1;

    if (overlay && !SDL_strncmp(overlay->name, "stage", 5) && r16u(REGISTERS + 0x20) & 16)
        stage = overlay->name[5] - '1';
    stage_number = stage;
    extra = extra_down = 0;
    zoom = 1;
    if (stage >= 0 && !(r16u(stage_place(CAMERA)) & 3))         /* not where the game shows something to the player */
        zoom = (float)(tan(settings.fov * 3.14159265 / 360) * 1.7320508);
    if (settings.fov == 60)
        zoom = 1;
#ifdef BULKSLASH_N3DS                   /* the 3DS's 400 x 240 dots, one for each of the Saturn's */
    if (stage >= 0 && !as_the_saturn()) {
        extra = (400 - screen_width) / 2;
        extra_down = (240 - screen_height) / 2;
    }
#else
    if (stage >= 0) {
        const float shape = picture_shape() / (4.0f / 3);
        if (shape > 1)
            extra = (int)ceilf((float)screen_width * (shape - 1) / 2);
        else
            extra_down = (int)ceilf((float)screen_height * (1 / shape - 1) / 2);
    }
#endif
    move_panels();
}

/* ---- what is on the screen ---- */

static void now_hidden(void)
{
    if (hidden_object)
        w16u(hidden_object + 2, (hidden_hit | 0x100u) & ~1u);
    hidden_object = 0;
    wide_only = 0;
}

/* slCheckOnScreen, for a screen with so many more dots on each side, above and below: how far behind the nearest place a ball is, or less than 0.
 * place is its middle, size twice its radius */
static s32 ball_on_screen(u32 place, u32 size, int more, int down)
{
    const u32 m = r32u(SGL + 28), distance = r32u(SGL + 104), near = distance >> r8u(SGL + 172);
    s32 at[3], middle[2], radius;
    u32 k;
    int i;

    for (i = 0; i < 3; i++) {
        const u32 r = m + (u32)i * 16;
        at[i] = (s32)((u32)(((s64)r32s(r) * r32s(place) + (s64)r32s(r + 4) * r32s(place + 4) +
                             (s64)r32s(r + 8) * r32s(place + 8)) >> 16) + r32u(r + 12));
    }
    if (at[2] < (s32)near)
        return -1;
    if ((u32)at[2] - near > (r32u(SGL + 112) & 0xFFFF0000u))
        return -2;
    k = slDivFX((u32)at[2], distance);
    radius = (s32)slMulFX((u32)((s32)size >> 1), k);
    for (i = 0; i < 2; i++)
        middle[i] = (s32)slMulFX((u32)at[i], k);
    if (middle[0] + radius < (r16s(SGL + 120) - more) * 65536 || middle[0] - radius > (r16s(SGL + 124) + more) * 65536 ||
        middle[1] + radius < (r16s(SGL + 122) - down) * 65536 || middle[1] - radius >= (r16s(SGL + 126) + down) * 65536)
        return -2;
    return at[2] - (s32)near;
}

/* The same for the wide picture, by its real edges and also for what is beside the camera. With some room, for the pictures
 * between two frames */
s32 ball_seen(u32 place, int radius)
{
    enum { ROOM = 40 };
    const u32 m = r32u(SGL + 28);
    const double from = screen_width / 2 * 1.7320508, side = half_across() + ROOM, up = half_down() + ROOM;
    const double near = (double)(r32u(SGL + 104) >> r8u(SGL + 172)) / 65536, far = r16u(SGL + 112);
    double at[3];
    int i;

    for (i = 0; i < 3; i++) {
        const u32 r = m + (u32)i * 16;
        at[i] = ((double)r32s(r) * r32s(place) + (double)r32s(r + 4) * r32s(place + 4) + (double)r32s(r + 8) * r32s(place + 8)) / 4294967296.0 +
                r32s(r + 12) / 65536.0;
    }
    if (at[2] + radius < near || at[2] - near > far)
        return -1;
    if (fabs(at[0]) * from - at[2] * side > radius * hypot(from, side) || fabs(at[1]) * from - at[2] * up > radius * hypot(from, up))
        return -1;
    return at[2] > near + 1 ? (s32)((at[2] - near) * 65536) : 65536;
}

int sight(int depth)
{
    return (int)(depth * hypot(1, half_across() / (screen_width / 2 * 1.7320508)));
}

/* How far an object's model reaches: some are much larger than what can be hit of them */
static int reach_of(u32 object)
{
    enum { FLAGS = 0, OFFSET = 44, SCALE = 68, MODEL = 102, FRAME = 104, MODELS = 0x06094000 };
    const u32 model = r8u(object + FLAGS + 1) & 0x80 ? 0 :
                      r32u(MODELS + (u32)(r16s(object + MODEL) + r16s(object + FRAME)) * 4u);
    double most = 0, by[3], off[3];
    u32 i, k, points, count;

    if (model < 0x00200000u || !(points = r32u(model) & ~3u))
        return 0;
    count = SDL_min(r32u(model + 4), 4096u);
    for (k = 0; k < 3; k++) {
        by[k] = r32s(object + SCALE + k * 4) / 65536.0;
        off[k] = r32s(object + OFFSET + k * 4) / 65536.0;
    }
    for (i = 0; i < count; i++) {
        double far = 0;
        for (k = 0; k < 3; k++) {
            const double d = r32s(points + i * 12 + k * 4) / 65536.0 * by[k] + off[k];
            far += d * d;
        }
        most = SDL_max(most, far);
    }
    return (int)SDL_min(sqrt(most), 4000.0);
}

u32 on_screen(u32 routine, int object, u32 place, u32 size)
{
    const s32 first = ball_on_screen(place, size, 0, 0);
    s32 wide;

    (void)routine;
#if defined(PILOT) && !defined(BULKSLASH_N3DS)       /* slow */
    if ((u32)first != library(routine, 2, place, size))
        printf("slCheckOnScreen: %08X is not %08X\n", (unsigned)first, (unsigned)library(routine, 2, place, size));
#endif
    now_hidden();
    if (first >= 0 || !more_to_see())
        return (u32)first;
    /* the size is that of what can be hit: there is more to see */
    wide = ball_seen(place, object ? SDL_max((int)(size >> 16), reach_of(place - 164)) + 32 : (int)(size >> 16) * 4);
    wide_only = wide >= 0;
    if (wide >= 0 && object) {              /* place is its matrix's, 164 bytes into it */
        hidden_object = place - 164;
        hidden_hit = r16u(hidden_object + 2);
    }
    return (u32)wide;
}

void objects_drawn(void) { now_hidden(); }

/* ---- the map ---- */

enum { MAP_SITE = DRAW_SITES };

static int ours;

void wide_state(void)
{
    KEEP(stage_number), KEEP(extra), KEEP(extra_down), KEEP(zoom), KEEP(slide), KEEP(crossed);
    KEEP(hidden_object), KEEP(hidden_hit), KEEP(wide_only), KEEP(ours);
}

void before_map(void) { ours = stage_number >= 0 && (more_to_see() || farther()); }
int map_is_ours(void) { return ours; }

/* The stage's draw_map looks at 9 by 9 squares, this at all that are near enough. The stage's own still runs, unseen: the
 * game reads some variables it never set, and gets what other routines left on the stack. */
u32 draw_wide_map(void)
{
    const u32 view = stage_number >= 0 ? stage_place(VIEW_MATRIX) : 0;
    const int more = farther_by(settings.far_view);
    u32 parts, sizes, place;
    s32 eye[3];
    int camera, distance, column, row, x, z, reach, i, k;

    if (!ours)
        return 0;
    ours = 0;
    parts = r32u(stage_place(MAP_PARTS));
    sizes = stage_place(BUILDING_SIZES);
    camera = r16u(stage_place(CAMERA));
    for (i = 0; i < 3; i++)
        eye[i] = r32s(stage_place(CAMERAS) + (u32)camera * 28 + (u32)i * 4);
    distance = (r16s(stage_place(SECOND_BATTLE)) ? 0x580 : r16s(stage_place(VIEW_DISTANCE))) + more;
    column = ((eye[0] >> 16) - 0x1000) >> 9;
    row = ((eye[2] >> 16) - 0x1000) >> 9;
    reach = sight(distance) / SQUARE + 2;
    place = guest_sp -= 16;
    slPushMatrix();
    slLoadMatrix(view);
    wide_only = 1;
    for (z = SDL_max(row - reach, 0); z <= SDL_min(row + reach, SQUARES - 1); z++)
        for (x = SDL_max(column - reach, 0); x <= SDL_min(column + reach, SQUARES - 1); x++) {
            const int number = (SQUARES - 1 - z) * SQUARES + x;
            const u32 part = parts + (u32)number * PARTS;
            const int hidden = r8u(stage_place(BUILDING_HIDDEN) + (u32)(u16)r16s(part + 2));
            if (hidden && stage_number != 0 && stage_number != 1 && stage_number != 5)
                continue;
            for (k = 0; k < r16u(part); k++) {
                const u32 building = part + 8 + (u32)k * 8;
                const u32 kind = r16u(building + 6), model = r32u(0x0023D000u + (kind & 255) * 4), s = sizes + (kind & 255) * 6;
                const s32 at_x = (s32)((u32)(r16s(part + 4) + r16s(building)) << 16), at_y = (s32)((u32)r16s(building + 2) << 16);
                const s32 at_z = (s32)((u32)(r16s(part + 6) + r16s(building + 4)) << 16);
                const int width = r16s(s), height = r16s(s + 2), depth = r16s(s + 4), size = SDL_max(width, depth);
                s32 on;
                if ((s32)model <= 0)
                    continue;
                w32s(place, (u32)at_x);
                w32s(place + 4, (u32)at_y + ((u32)height << 16));
                w32s(place + 8, (u32)at_z);
                on = ball_seen(place, (int)sqrt((double)width * width + (double)height * height + (double)depth * depth));
                if (!camera && SDL_abs((at_x >> 16) - (eye[0] >> 16)) < width && SDL_abs((at_z >> 16) - (eye[2] >> 16)) < depth)
                    on = 0x1000000;                         /* one is in it */
                if (on <= 0 || on >= (size + distance) << 16)
                    continue;
                slTranslate((u32)at_x, (u32)at_y, (u32)at_z);
                slRotY((u32)(s32)(s16)(kind & 0xFF00));
                drawn_by(MAP_SITE, 0, number * 64 + k, 0);
                slPutPolygonS(model);
                slLoadMatrix(view);
            }
        }
    slPopMatrix();
    guest_sp += 16;
    draw_far_objects();
    wide_only = 0;
    return 0;
}
