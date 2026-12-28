/* Draws the picture with the PICA200. One of its dots is one of the Saturn's: a stage shows 400 x 240 of them, the menus 320 x 224.
 *
 * The Saturn draws VDP1's quads into a picture of its own and lays it between VDP2's screens. Here the quads come first, into
 * the empty picture, with how much each dot hides in its alpha; then what is behind them fills what is left; then what is in front. */
#include <3ds.h>
#include <citro3d.h>
#include <math.h>
#include <stdlib.h>
#include "port.h"
#include "main.h"
#include "plat.h"
#include "motion_n3ds.h"
#include "vdp_n3ds.h"
#include "render_n3ds.h"
#include "main_n3ds.h"
#include "quads_shbin.h"
#ifdef DEVLOOP                              /* these tests: 3D at its most, wherever the slider is */
#define osGet3DSliderState() 1.0f
#endif

enum { WIDE = 400, HIGH = 240, VERTICES = 24000, BATCHES = 1024, LEVELS = 8 };
typedef struct { float x, y, z, w, away, u, v; u8 color[4]; } Vertex;     /* away: how far to the side for an eye, times w */
typedef enum { SOLID, HALF, SHADOW, OVER, UNDER } How;
typedef enum { FROM_ATLAS, FROM_FILM, FROM_LAYER, FROM_PAGE, FROM_PARTS } From;       /* FROM_LAYER, FROM_PAGE: which: its number */
typedef struct { int first, count; u8 how, from, which, level, box, offset, soft; } Batch;
typedef struct { s16 left, top, right, bottom; } Box;

enum { LOWER = 320, RADAR_X = 88, RADAR_Y = 40, RADAR_SIZE = 176, RADAR_FROM_X = 248, RADAR_FROM_Y = 16, RADAR_FROM_SIZE = 64 };   /* the lower screen */
static C3D_RenderTarget *target[2], *lower_target;
static C3D_Tex parts_tex;
static int lower_now;                       /* what is made is for the lower screen */
static float target_wide = WIDE;
static DVLB_s *code;
static shaderProgram_s program;
static int eye_place;
static Vertex *buffers[2], *vertices;
static int buffer_now, vertex_count, batch_count, box_count, lost;
static Batch batches[BATCHES];
static Box boxes[16];
static C3D_Tex atlas_tex, film_tex, layer_tex[LAYERS], page_tex[PAGES];
static float k_across, side_x, side_y;      /* Saturn's dots for one of the screen; where its picture begins */
static u64 cpu_ns, part_ns[7], part_most[8], part_last[7], part_from;   /* for the logs */
static void part(int i) { const u64 now = plat_ns(); part_ns[i] += part_last[i] = now - part_from; part_most[i] = SDL_max(part_most[i], now - part_from); part_from = now; }

void *plat_linear(size_t size) { return linearMemAlign(size, 128); }
void plat_flush(const void *a, size_t size) { GSPGPU_FlushDataCache(a, size); }

/* ---- the PICA ---- */

static int busy;                            /* it draws the last picture */
static int slower;                          /* one was too late: so many more are to come as late, not in turns */
static int seen_early, seen_late, given_over;     /* pictures that weren't seen from the third blank on */
static double given_since, ready_since;     /* ms after its frame began; ready: when it could have been given */
static u64 wait_ns, wait_last, given_at;    /* so long we waited for it; since when it draws */

int render_busy(void) { return busy; }

void render_idle(void)
{
    const u64 from = plat_ns();

    if (!busy)
        return;
    C3D_FrameBegin(0);
    busy = 0;
    if (given_over) {
        const double seen = given_since + (double)C3D_GetDrawingTime();
        seen_early += seen < 2 * 16.7136;
        seen_late += seen > 3 * 16.7136;
        slower = ready_since + (double)C3D_GetDrawingTime() > 3 * 16.7136 ? 12 : slower - (slower > 0);
#ifdef TRACE
        plat_log("SEEN %u %.1f %.1f", (unsigned)picture_now, given_since, (double)C3D_GetDrawingTime());
#endif
    }
    wait_last += plat_ns() - from;
    part_from += plat_ns() - from;
    vdp_work();
}

/* ---- vertices ---- */

static Batch *batch(How how, From from, int which, int level, int box, int offset, int soft)
{
    Batch *b = batch_count ? &batches[batch_count - 1] : NULL;

    if (b && b->how == how && b->from == from && b->which == which && b->level == level && b->box == box && b->offset == offset && b->soft == soft)
        return b;
    if (batch_count == BATCHES)
        return NULL;
    b = &batches[batch_count++];
    b->first = vertex_count;
    b->count = 0;
    b->how = (u8)how, b->from = (u8)from, b->which = (u8)which, b->level = (u8)level, b->box = (u8)box, b->offset = (u8)offset, b->soft = (u8)soft;
    return b;
}

static int box_of(int left, int top, int right, int bottom)
{
    const Box b = { (s16)SDL_clamp(left, 0, WIDE), (s16)SDL_clamp(top, 0, HIGH), (s16)SDL_clamp(right, 0, WIDE), (s16)SDL_clamp(bottom, 0, HIGH) };
    int i;

    for (i = 0; i < box_count; i++)
        if (!memcmp(&boxes[i], &b, sizeof b))
            return i;
    if (box_count == SDL_arraysize(boxes))
        return 0;
    boxes[box_count] = b;
    return box_count++;
}

/* Corners in order around a flat piece. The PICA can't have them far outside of the picture or behind the eye, so such a piece is cut */
enum { CORNERS = 12, EDGE = 2 };
static float beyond(const Vertex *v, int plane)
{
    switch (plane) {
    case 0: return -v->z - v->w * 1e-4f;
    case 1: return v->w * EDGE - v->x;
    case 2: return v->w * EDGE + v->x;
    case 3: return v->w * EDGE - v->y;
    default: return v->w * EDGE + v->y;
    }
}

static void piece(Batch *b, const Vertex *corner, int count)
{
    Vertex room[2][CORNERS];
    int i, plane, now = 0, cut = 0;

    if (!b)
        return;
    for (plane = 0; plane < 5; plane++) {
        int out = 0;
        for (i = 0; i < count; i++)
            out += beyond(&corner[i], plane) < 0;
        if (out == count)
            return;
        cut |= (out != 0) << plane;
    }
    if (cut) {
        memcpy(room[0], corner, (size_t)count * sizeof *corner);
        for (plane = 0; plane < 5; plane++) {
            const Vertex *from = room[now];
            Vertex *to = room[now ^ 1];
            int n = 0;
            if (!(cut >> plane & 1))
                continue;
            for (i = 0; i < count; i++) {
                const Vertex *p = &from[i], *q = &from[(i + 1) % count];
                const float dp = beyond(p, plane), dq = beyond(q, plane);
                if (dp >= 0 && n < CORNERS)
                    to[n++] = *p;
                if ((dp >= 0) != (dq >= 0) && n < CORNERS) {
                    const float t = dp / (dp - dq);
                    int j;
                    for (j = 0; j < 7; j++)
                        (&to[n].x)[j] = (&p->x)[j] + ((&q->x)[j] - (&p->x)[j]) * t;
                    for (j = 0; j < 4; j++)
                        to[n].color[j] = (u8)(p->color[j] + (int)((float)(q->color[j] - p->color[j]) * t));
                    n++;
                }
            }
            count = n;
            now ^= 1;
            if (count < 3)
                return;
        }
        corner = room[now];
    }
    if (vertex_count + (count - 2) * 3 > VERTICES) {
        lost++;
        return;
    }
    for (i = 1; i + 1 < count; i++) {
        vertices[vertex_count++] = corner[0];
        vertices[vertex_count++] = corner[i];
        vertices[vertex_count++] = corner[i + 1];
    }
    b->count += (count - 2) * 3;
}

/* ---- depth for the two eyes: 1 at the horizon, 0 where the screen is ---- */

#define SCREEN_DEPTH 100.0f                 /* in the game's units, as `w`: where the player's robot is */
#define PANELS_AWAY -0.25f
#define NEAREST_AWAY -0.8f                  /* nothing comes out farther */
#define EYE 0.035f                          /* half of the way between the eyes' pictures at the horizon, 1: half of the picture */
static float away_of(float depth) { return depth < 1 ? PANELS_AWAY : fmaxf(1 - SCREEN_DEPTH / depth, NEAREST_AWAY); }

/* ---- VDP1's quads ---- */

/* What VDP2 makes of a dot: 0: nothing is to be seen */
static int sprite_level(u32 dot, float *shows)
{
    static const u8 level_at[8] = { 14, 13, 14, 13, 13, 12, 12, 12 }, levels[8] = { 3, 7, 1, 3, 3, 7, 7, 7 };
    static const u8 ratio_at[8] = { 11, 11, 11, 11, 10, 11, 10, 9 }, ratios[8] = { 7, 3, 7, 3, 7, 1, 3, 7 };
    const u32 control = VREG(0xE0), type = control & 7, least = control >> 8 & 7, how = control >> 12 & 3;
    const int rgb = dot & 0x8000 && control & 32;
    const u32 p = rgb ? 0 : dot >> level_at[type] & levels[type], r = rgb ? 0 : dot >> ratio_at[type] & ratios[type];
    const u32 level = VREG(0xF0 + (p & 6)) >> ((p & 1) * 8) & 7, ratio = VREG(0x100 + (r & 6)) >> ((r & 1) * 8) & 31;

    *shows = 1;
    if (VREG(0xEC) & 64 && (how == 0 ? level <= least : how == 1 ? level == least : how == 2 ? level >= least : 0))
        *shows = 1 - (float)ratio / 32;
    return (int)level;
}

static float volume(const Quad *q, int a, int b, int c)
{
    return q->x[a] * (q->y[b] * q->w[c] - q->w[b] * q->y[c]) - q->y[a] * (q->x[b] * q->w[c] - q->w[b] * q->x[c]) +
           q->w[a] * (q->x[b] * q->y[c] - q->y[b] * q->x[c]);
}

/* How far away a flat picture is. While the player's robot moves, the game draws it a second time as a mesh, before everything
 * (depth 0): that one belongs to the robot's own picture. With the panels' depth each eye would see it beside the robot */
static float away_of_flat(const Quad *q)
{
    const int depth = 0x7FFF - (int)q->depth;
    int i;

    if (depth >= 1 || !q->flat || q->hud || q->radar)
        return away_of((float)depth);
    for (i = 0; i < quad_count; i++) {
        const Quad *o = &quads[i];
        if (o->flat && o->picture == q->picture && 0x7FFF - (int)o->depth >= 1 && o->x[0] == q->x[0] && o->y[0] == q->y[0])
            return away_of((float)(0x7FFF - (int)o->depth));
    }
    return 0;                           /* where the robot is */
}

/* How the picture is spread over the quad: as if it were a square seen from somewhere (src/render.c) */
static void spread(const Quad *q, float by[4])
{
    const float v[4] = { volume(q, 1, 2, 3), volume(q, 0, 2, 3), volume(q, 0, 1, 3), volume(q, 0, 1, 2) };
    float low = v[0], high = v[0];
    int i;

    for (i = 1; i < 4; i++)
        low = fminf(low, v[i]), high = fmaxf(high, v[i]);
    if (high < 0) {
        const float t = -low;
        low = -high;
        high = t;
    }
    for (i = 0; i < 4; i++)
        by[i] = low > 0 && high < low * 64 ? fabsf(v[i]) / high : 1;        /* 1 / that of render.c: for the whole corner */
}

static int window_box[2];
enum { SPOTS = 2048 };
static Spot spots[SPOTS];                   /* where the quads' pictures are */
static int spots_known;

static float larger, radar_aside, radar_below, two_x, two_y;       /* the same for all quads of a picture */

static void quads_begin(void)
{
    const float extra = (float)wide_extra(), more = (float)tall_extra(), out = panels_out();

    larger = lower_now ? (float)RADAR_SIZE / RADAR_FROM_SIZE : 1;
    radar_aside = extra * out, radar_below = more * out;
    two_x = 2 / (target_wide * k_across), two_y = 2 / (HIGH * k_across);
}

static void add_quad(const Quad *q, int kind)
{
    static const float us[4] = { 0, 1, 1, 0 }, vs[4] = { 0, 0, 1, 1 };
    const float aside = lower_now ? RADAR_X - RADAR_FROM_X * larger : side_x + (q->radar ? radar_aside : 0);
    const float below = lower_now ? RADAR_Y - RADAR_FROM_Y * larger : side_y - (q->radar ? radar_below : 0);
    const int drawing = q->mode & 7, textured = kind < 4, format = q->mode >> 3 & 7;
    Vertex four[4];
    Spot spot = { 0, 0, 0 };
    float by[4], shows, flat_away = 0, u0 = 4, v0 = 4, u1 = 4, v1 = 4, size_u = ATLAS, size_v = ATLAS;
    How how = SOLID;
    int i, j, level, base[3] = { 255, 255, 255 };
    u32 dot = q->color;

    if (!(q->w[0] > 0) && !(q->w[1] > 0) && !(q->w[2] > 0) && !(q->w[3] > 0))
        return;
    if (textured) {
        const int w = (q->size >> 8 & 63) * 8, h = q->size & 255;
        if (!w || !h)
            return;
        if (q - quads < spots_known)
            spot = spots[q - quads];
        else if (!vdp1_spot(q->picture, q->size, q->mode, q->color, &spot))
            return;
        u0 = (float)spot.x + 0.02f, v0 = (float)spot.y + 0.02f;
        u1 = (float)(spot.x + w) - 0.02f, v1 = (float)(spot.y + h) - 0.02f;
        if (spot.film)
            size_u = FILM_WIDE, size_v = FILM_HIGH;
        dot = format == 5 ? 0x8000 : format == 0 ? q->color & 0xFFF0u : format == 1 ? r16u(VDP1_AT + ((((u32)q->color << 3) + 2) & 0x7FFFF)) : q->color;
    } else if (dot & 0x8000)
        for (j = 0; j < 3; j++) {
            const int c = dot >> (j * 5) & 31;
            base[j] = c << 3 | c >> 2;
        }
    else {
        const u32 c = color_8888(dot & 0x7FF);
        if (!(dot & 0x7FF))
            return;
        base[0] = c >> 24, base[1] = c >> 16 & 255, base[2] = c >> 8 & 255;
    }
    level = sprite_level(dot, &shows);
    if (!level)
        return;
    if (drawing == 1)
        how = SHADOW;
    else if (q->mode & 256 || drawing == 3 || drawing == 7)
        how = HALF, shows *= 0.5f;
    if (q->flat || !q->model)
        flat_away = away_of_flat(q);
    spread(q, by);
    for (i = 0; i < 4; i++) {
        Vertex *v = &four[i];
        const float w = q->w[i], u = q->control & 16 ? 1 - us[i] : us[i], t = q->control & 32 ? 1 - vs[i] : vs[i];
        v->x = ((q->x[i] * larger + aside * w) * two_x - w) * by[i];
        v->y = (w - (q->y[i] * larger + below * w) * two_y) * by[i];
        v->z = (q->front - w) * 0.5f * by[i];
        v->w = w * by[i];
        if (q->radar || q->hud)
            v->away = PANELS_AWAY * v->w;
        else if (q->flat || !q->model)
            v->away = flat_away * v->w;
        else
            v->away = SDL_max(w - SCREEN_DEPTH, NEAREST_AWAY * w) * by[i];
        v->u = (u0 + (u1 - u0) * u) / size_u;
        v->v = 1 - (v0 + (v1 - v0) * t) / size_v;
        for (j = 0; j < 3; j++) {
            int c = base[j];
            if (q->mode & 4 && !textured)
                c = SDL_clamp(c + ((int)(r16u(VDP1_AT + q->gouraud * 8u + (u32)i * 2) >> (j * 5) & 31) - 16) * 255 / 31, 0, 255);
            if (drawing == 2 || drawing == 6)
                c >>= 1;
            v->color[j] = (u8)((float)c * shows);
        }
        v->color[3] = (u8)(255 * shows);
    }
    if (stage_number < 0)                   /* the menus are flat */
        for (i = 0; i < 4; i++)
            four[i].away = 0;
    piece(batch(how, spot.film ? FROM_FILM : FROM_ATLAS, 0, level, window_box[q->window & 1], 6, k_across > 1), four, 4);
}

/* A line, as a quad one dot wide */
static void add_line(const Quad *q, int a, int b)
{
    Quad line = *q;
    float x0, y0, x1, y1, dx, dy, length;

    if (q->w[a] <= q->front || q->w[b] <= q->front)
        return;
    x0 = q->x[a] / q->w[a] + 0.5f, y0 = q->y[a] / q->w[a] + 0.5f;
    x1 = q->x[b] / q->w[b] + 0.5f, y1 = q->y[b] / q->w[b] + 0.5f;
    dx = x1 - x0, dy = y1 - y0;
    length = sqrtf(dx * dx + dy * dy);
    dx = length > 0 ? dx / length * 0.5f : 0.5f;
    dy = length > 0 ? dy / length * 0.5f : 0;
    line.x[0] = x0 - dx + dy; line.y[0] = y0 - dy - dx;
    line.x[1] = x1 + dx + dy; line.y[1] = y1 + dy - dx;
    line.x[2] = x1 + dx - dy; line.y[2] = y1 + dy + dx;
    line.x[3] = x0 - dx - dy; line.y[3] = y0 - dy + dx;
    line.w[0] = line.w[1] = line.w[2] = line.w[3] = 1;
    line.front = 0;
    if (line.model)
        line.depth = 0x7FFF - (u32)SDL_clamp(q->w[a], 1.0f, 32000.0f);
    line.model = 0;
    add_quad(&line, 4);
}

static int box_of_window(const Window *w)
{
    const int all = w->left <= 0 && w->right >= screen_width - 1, full = w->top <= 0 && w->bottom >= screen_height - 1;
    const int wide = wide_extra() > 0;

    return box_of(all && wide ? 0 : (int)(((float)w->left + side_x) / k_across), full && wide ? 0 : (int)(((float)w->top + side_y) / k_across),
                  all && wide ? WIDE : (int)(((float)(SDL_min(w->right, screen_width - 1) + 1) + side_x) / k_across),
                  full && wide ? HIGH : (int)(((float)(SDL_min(w->bottom, screen_height - 1) + 1) + side_y) / k_across));
}

static void add_quads(void)                 /* for the lower screen: only the radar's, which the upper one then hasn't */
{
    const int apart = panels_below();
    int i, kind;

    k_across = (float)(screen_width >= 640 ? 2 : 1);
    side_x = (WIDE * k_across - (float)screen_width) / 2;
    side_y = (HIGH * k_across - (float)(screen_height > 256 ? screen_height : screen_height * (int)k_across)) / 2;
    for (i = 0; i < 2; i++)
        window_box[i] = lower_now ? box_of(RADAR_X, RADAR_Y, RADAR_X + RADAR_SIZE, RADAR_Y + RADAR_SIZE) : box_of_window(&windows[i]);
    quads_begin();
    for (i = 0; i < quad_count; i++) {
        const Quad *q = &quads[i];
        __builtin_prefetch(q + 1), __builtin_prefetch((const char *)(q + 1) + 32), __builtin_prefetch((const char *)(q + 1) + 64);
        if (apart && q->radar != lower_now)
            continue;
        kind = q->control & 15;
        if (kind == 5 || kind == 7) {
            add_line(q, 0, 1);
            add_line(q, 1, 2);
            add_line(q, 2, 3);
            add_line(q, 3, 0);
        } else if (kind == 6)
            add_line(q, 0, 1);
        else if (kind < 5)
            add_quad(q, kind);
    }
}

/* All pictures have to be there before the first is used: when there is no more room, it starts anew */
static void find_pictures(void)
{
    int i, turn;

    atlas_begin();
    spots_known = 0;
    for (turn = 0; turn < 2; turn++) {
        for (i = 0; i < quad_count; i++) {
            const Quad *q = &quads[i];
            Spot s;
            if ((q->control & 15) < 4 && q->size >> 8 & 63 && q->size & 255 && !vdp1_spot(q->picture, q->size, q->mode, q->color, &s))
                break;
            if (i < SPOTS)
                spots[i] = s;
        }
        if (i == quad_count) {
            spots_known = SDL_min(quad_count, SPOTS);
            return;
        }
        atlas_empty();
    }
}

/* ---- VDP2's screens ---- */

static void flat_piece(Batch *b, float x, float y, float w, float h, float u, float v, float uw, float vh, float away, u32 rgba)
{
    Vertex four[4];
    int i;

    for (i = 0; i < 4; i++) {
        const int right = i == 1 || i == 2, down = i > 1;
        four[i].x = (x + (right ? w : 0)) * (2 / target_wide) - 1;
        four[i].y = 1 - (y + (down ? h : 0)) * (2.0f / HIGH);
        four[i].z = -0.5f;
        four[i].w = 1;
        four[i].away = away;
        four[i].u = u + (right ? uw : 0);
        four[i].v = v + (down ? vh : 0);
        four[i].color[0] = (u8)(rgba >> 24), four[i].color[1] = (u8)(rgba >> 16), four[i].color[2] = (u8)(rgba >> 8), four[i].color[3] = (u8)rgba;
    }
    piece(b, four, 4);
}

/* Where a scroll screen is hidden: only by a window that shows what is in it */
static int layer_box(int n, int all)
{
    const u32 how = VREG(0xD0) >> (n * 8) & 255;
    const int half = VREG(0) & 2 ? 1 : 2;
    const Box *a = &boxes[all];

    if ((how & 0x2A) != 2 || !(how & 1))
        return all;
    return box_of(SDL_max((int)a->left, a->left + (VREG(0xC0) & 1023) / half), SDL_max((int)a->top, a->top + (VREG(0xC2) & 511)),
                  SDL_min((int)a->right, a->left + (VREG(0xC4) & 1023) / half + 1), SDL_min((int)a->bottom, a->top + (VREG(0xC6) & 511) + 1));
}

/* A stage's panels are for 320 dots; at the sides and up and down they move out (vdp2.frag, panel_place) */
static void add_layer(int n, const Layer *l, How how, int all)
{
    static const s16 bands[2][6][4] = {
        { { 0, 40, 0, 248 }, { 40, 88, 88, 248 }, { 88, 112, 0, 320 }, { 112, 176, 88, 248 }, { 176, 192, 100, 248 }, { 192, 224, 100, 232 } },
        { { 0, 40, 88, 248 }, { 40, 88, 88, 248 }, { 88, 112, 88, 248 }, { 112, 176, 88, 248 }, { 176, 192, 100, 248 }, { 192, 224, 100, 232 } } };
    const float k = l->w >= 640 ? 2 : 1, x0 = (WIDE - (float)l->w / k) / 2, y0 = (HIGH - (float)l->h / (l->h > 256 ? 2 : 1)) / 2;
    const float slide = panels_out(), out = floorf((float)wide_extra() * slide + 0.5f), up = floorf((float)tall_extra() * slide + 0.5f);
    const int box = layer_box(n, all);
    Batch *b = batch(how, FROM_LAYER, n, l->priority, box, n, k > 1);
    const float away = stage_number < 0 ? 0 : PANELS_AWAY;
    int i, j;

    if (stage_number < 0 || out + up == 0) {
        flat_piece(b, x0, y0, (float)l->w / k, (float)l->h / (l->h > 256 ? 2 : 1), (float)l->x / LAYER_WIDE, 1 - (float)l->y / LAYER_HIGH,
                   (float)l->w / LAYER_WIDE, -(float)l->h / LAYER_HIGH, away, 0xFFFFFFFF);
        return;
    }
    for (i = 0; i < 6; i++) {
        const s16 *a = bands[n][i];
        const float y = y0 + (float)a[0] + (a[0] < 112 ? -up : up);
        for (j = 0; j < 3; j++) {
            const int from = j == 0 ? 0 : j == 1 ? a[2] : a[3], to = j == 0 ? a[2] : j == 1 ? a[3] : l->w;
            if (to > from)
                flat_piece(b, x0 + (float)from + (j == 0 ? -out : j == 1 ? 0 : out), y, (float)(to - from), (float)(a[1] - a[0]),
                           (float)(l->x + from) / LAYER_WIDE, 1 - (float)(l->y + a[0]) / LAYER_HIGH,
                           (float)(to - from) / LAYER_WIDE, -(float)(a[1] - a[0]) / LAYER_HIGH, away, 0xFFFFFFFF);
        }
    }
}

static int page_number(const Page *p)
{
    const int i = (int)(p - pages);

    if (!page_tex[i].data) {
        C3D_TexInitParams how = { PAGE, PAGE, PAGE_LEVELS - 1, GPU_RGBA5551, GPU_TEX_2D, false };
        memset(&page_tex[i], 0, sizeof page_tex[i]);
        /* the memory is ours (vdp_n3ds.c): only the numbers are wanted */
        page_tex[i].data = p->dots;
        page_tex[i].fmt = how.format;
        page_tex[i].size = PAGE * PAGE * 2;
        page_tex[i].width = page_tex[i].height = PAGE;
        page_tex[i].minLevel = 0;
        page_tex[i].maxLevel = PAGE_LEVELS - 1;
        page_tex[i].param = GPU_TEXTURE_MODE(GPU_TEX_2D);
        C3D_TexSetFilter(&page_tex[i], GPU_NEAREST, GPU_LINEAR);
        C3D_TexSetFilterMipmap(&page_tex[i], GPU_LINEAR);
        C3D_TexSetWrap(&page_tex[i], GPU_REPEAT, GPU_REPEAT);
        C3D_TexSetLodBias(&page_tex[i], -0.6f);
    }
    return i;
}

static void sky_begins(float *to_x, float *to_y)       /* which of its dots is the Saturn's first */
{
    float x, y;

    if (!sky_place(&x, &y)) {               /* the table's own numbers */
        Turning t;
        const float *a = t.at;
        read_turning(&t, turning_table(1));
        x = floorf(a[21] * (a[7] * (a[0] - a[13]) + a[8] * (a[1] - a[14]) + a[9] * (a[2] - a[15])) +
                   a[7] * (a[13] - a[16]) + a[8] * (a[14] - a[17]) + a[9] * (a[15] - a[18]) + a[16] + a[19]);
        y = floorf(a[22] * (a[10] * (a[0] - a[13]) + a[11] * (a[1] - a[14]) + a[12] * (a[2] - a[15])) +
                   a[10] * (a[13] - a[16]) + a[11] * (a[14] - a[17]) + a[12] * (a[15] - a[18]) + a[17] + a[20]);
    }
    *to_x = x, *to_y = y;
}

static void add_sky(How how, int all, int level)
{
    float x, y;
    int px, py;

    sky_begins(&x, &y);
    x -= side_x, y -= side_y;
    for (py = (int)floorf(y / PAGE); py * PAGE < y + HIGH; py++)
        for (px = (int)floorf((x - 32) / PAGE); px * PAGE < x + WIDE + 32; px++) {
            const Page *p = vdp_page(page_base(1, px, py));
            if (p)
                flat_piece(batch(how, FROM_PAGE, page_number(p), level, all, 4, 0), (float)(px * PAGE) - x, (float)(py * PAGE) - y, PAGE, PAGE,
                           0, 1, 1, -1, stage_number < 0 ? 0 : 1, 0xFFFFFFFF);
        }
}

/* A place on the ground, in its dots from the middle of the map's corner, as the picture has it. 4 of the game's units are a dot */
static void ground_corner(Vertex *v, float x, float y, float u, float t)
{
    const float corner_x = stage_number == 4 || stage_number == 6 ? 0x1000 : 0, corner_z = corner_x != 0 ? 0x3000 : 0x4000;
    const float at[3] = { x * 4 + corner_x, 0, corner_z - y * 4 };
    float seen[3];
    int i;

    for (i = 0; i < 3; i++)
        seen[i] = view_now.at[i][0] * at[0] + view_now.at[i][2] * at[2] + view_now.at[i][3];
    v->x = seen[0] * 277.12813f * (2.0f / WIDE);
    v->y = -seen[1] * 277.12813f * (2.0f / HIGH);
    v->w = seen[2];
    v->z = (8 - seen[2]) * 0.5f;
    v->away = SDL_max(seen[2] - SCREEN_DEPTH, seen[2] * NEAREST_AWAY);
    v->u = u;
    v->v = 1 - t;
    v->color[0] = v->color[1] = v->color[2] = v->color[3] = 255;
}

static void ground_piece(const Page *p, How how, int all, int level, float x, float y, float w, float h)
{
    Vertex four[4];

    ground_corner(&four[0], x, y, 0, 0);
    ground_corner(&four[1], x + w, y, w / PAGE, 0);
    ground_corner(&four[2], x + w, y + h, w / PAGE, h / PAGE);
    ground_corner(&four[3], x, y + h, 0, h / PAGE);
    piece(batch(how, FROM_PAGE, page_number(p), level, all, 4, 0), four, 4);
}

static int ground_there;                    /* this picture has the ground */

static void add_ground(How how, int all, int level)
{
    enum { AROUND = 12, ACROSS = AROUND * 2 + 1, FAR = 200, MOST = 400 };         /* pages */
    static Vertex corner[ACROSS + 1][ACROSS + 1];
    static struct { const Page *p; int x, y; } seen[MOST];
    const float corner_x = stage_number == 4 || stage_number == 6 ? 0x1000 : 0, corner_z = corner_x != 0 ? 0x3000 : 0x4000;
    float eye[3];
    int i, j, x, y, mx, my, count = 0;
    const Page *far;

    for (i = 0; i < 3; i++)                 /* where the camera is: its matrix is a turn and a move */
        eye[i] = -(view_now.at[0][i] * view_now.at[0][3] + view_now.at[1][i] * view_now.at[1][3] + view_now.at[2][i] * view_now.at[2][3]);
    mx = (int)floorf((eye[0] - corner_x) / 4 / PAGE) - AROUND, my = (int)floorf((corner_z - eye[2]) / 4 / PAGE) - AROUND;
    for (y = 0; y <= ACROSS; y++)
        for (x = 0; x <= ACROSS; x++)
            ground_corner(&corner[y][x], (float)((mx + x) * PAGE), (float)((my + y) * PAGE), 0, 0);
    for (i = 0; i < 2; i++)                 /* the near ones first: what changes there is seen best */
    for (y = 0; y < ACROSS; y++)
        for (x = 0; x < ACROSS; x++) {
            const Vertex *const four[4] = { &corner[y][x], &corner[y][x + 1], &corner[y + 1][x], &corner[y + 1][x + 1] };
            int out[5] = { 0, 0, 0, 0, 0 }, k;
            if ((abs(x - AROUND) > 2 || abs(y - AROUND) > 2) != i)
                continue;
            for (k = 0; k < 4; k++) {       /* those that aren't seen needn't be made */
                const Vertex *v = four[k];
                out[0] += v->w < 8;
                out[1] += v->x > v->w * 1.1f;
                out[2] += -v->x > v->w * 1.1f;
                out[3] += -v->y > v->w;
                out[4] += v->y > v->w;
            }
            if (out[0] == 4 || out[1] == 4 || out[2] == 4 || out[3] == 4 || out[4] == 4 || count == MOST ||
                !(seen[count].p = vdp_page(page_base(0, mx + x, my + y))))
                continue;
            seen[count].x = mx + x, seen[count++].y = my + y;
        }
    for (i = 0; i < count; i++) {           /* they lie beside each other: all that show the same page at once */
        const Page *const p = seen[i].p;
        for (j = i; p && j < count; j++)
            if (seen[j].p == p) {
                ground_piece(p, how, all, level, (float)(seen[j].x * PAGE), (float)(seen[j].y * PAGE), PAGE, PAGE);
                seen[j].p = NULL;
            }
    }
    ground_there = 1;
    far = vdp_page(page_base(0, 0, 0));     /* so far away it doesn't matter which */
    if (far)
        ground_piece(far, how, all, level, (float)((mx + AROUND - FAR) * PAGE), (float)((my + AROUND - FAR) * PAGE), PAGE * (2 * FAR + 1), PAGE * (2 * FAR + 1));
}

/* ---- the picture ---- */

static int order[BATCHES], order_count;     /* the batches as they are drawn */

static void in_order(int first, int level, int sprites)
{
    int i;

    for (i = first; i < batch_count && order_count < BATCHES; i++)
        if (batches[i].count && (!sprites || batches[i].level == level))
            order[order_count++] = i;
}

static void make_picture(void)
{
    Layer layers[LAYERS];
    int all, i, p, lowest = -1, sprites_end, first;
    const int turning = VREG(0x20) >> 4 & 1 && stage_number >= 0, ground_level = turning ? VREG(0xFC) & 7 : 0, which = VREG(0xB0) & 3;
    const u32 back_at = VDP2_AT + (((VREG(0xAC) & 7u) << 16 | VREG(0xAE)) << 1);
    const u32 back = r16u(back_at);

    vertex_count = batch_count = box_count = order_count = 0;
    find_pictures();
    part(1);
    add_quads();
    part(2);
    sprites_end = batch_count;
    all = wide_extra() ? box_of(0, 0, WIDE, HIGH) : box_of((WIDE - (int)((float)screen_width / k_across)) / 2, (HIGH - 224) / 2,
                                                           (WIDE + (int)((float)screen_width / k_across)) / 2, (HIGH + 224) / 2);
    for (i = 0; i < LAYERS; i++)
        vdp_layer(i, &layers[i]);
    part(3);
    for (i = 0; i < sprites_end; i++)
        if (batches[i].count && (lowest < 0 || batches[i].level < lowest))
            lowest = batches[i].level;
    if (lowest >= 0)
        in_order(0, lowest, 1);
    first = batch_count;
#define NEW_ONES() (in_order(first, 0, 0), first = batch_count)
    for (p = lowest; p > 0; p--) {          /* behind the lowest ones */
        if (ground_level == p) {
            if (which == 0 || which == 2)
                add_ground(UNDER, all, p), NEW_ONES();
            if (which)
                add_sky(UNDER, all, p), NEW_ONES();
        }
        for (i = 0; i < LAYERS; i++)
            if (layers[i].on && layers[i].priority == p)
                add_layer(i, &layers[i], UNDER, all), NEW_ONES();
    }
    {
        const u32 r = back & 31, g = back >> 5 & 31, b = back >> 10 & 31;
        flat_piece(batch(UNDER, FROM_ATLAS, 0, 0, all, 5, 0), 0, 0, WIDE, HIGH, 4.0f / ATLAS, 1 - 4.0f / ATLAS, 0, 0, 0,
                   (r << 3 | r >> 2) << 24 | (g << 3 | g >> 2) << 16 | (b << 3 | b >> 2) << 8 | 255);
        NEW_ONES();
    }
    for (p = SDL_max(lowest, 0) + 1; p < LEVELS; p++) {     /* in front */
        for (i = LAYERS - 1; i >= 0; i--)
            if (layers[i].on && layers[i].priority == p)
                add_layer(i, &layers[i], OVER, all), NEW_ONES();
        if (ground_level == p) {
            if (which)
                add_sky(OVER, all, p), NEW_ONES();
            if (which == 0 || which == 2)
                add_ground(OVER, all, p), NEW_ONES();
        }
        for (i = 0; i < sprites_end; i++)
            if (batches[i].count && batches[i].level == p && order_count < BATCHES) {
                if (batches[i].how == SOLID)
                    batches[i].how = OVER;
                order[order_count++] = i;
            }
    }
}

/* The lower screen: the radar, larger, and the panels, over the sky above the clouds, which turns with the view.
 * 0: what is there stays */
static int make_lower(void)
{
    static const s16 sky_ends[7] = { 752, 816, 688, 256, 512, 432, 512 };      /* how many of its rows, as on the RG DS Plus */
    int i, all, radar, first, sprites;

    if (!panels_below() || !vdp_parts())
        return 0;
    lower_now = 1, target_wide = LOWER;
    all = box_of(0, 0, LOWER, HIGH);
    first = batch_count;
    if ((VREG(0x2A) >> 8 & 0x73) == 1 && (VREG(0x38) & 0xC000) == 0x8000) {
        const float k = (float)HIGH / sky_ends[SDL_clamp(stage_number, 0, 6)], page = PAGE * k;
        float x, y, left;
        int px, py;
        sky_begins(&x, &y);
        left = floorf((x + (float)(screen_width / 2)) * k + 0.5f) - LOWER / 2;
        for (py = 0; (float)py * page < HIGH; py++)
            for (px = (int)floorf(left / page); (float)px * page < left + LOWER; px++) {
                const Page *const p = vdp_page(page_base(1, px, py));
                if (p)
                    flat_piece(batch(OVER, FROM_PAGE, page_number(p), 0, all, 4, 0), (float)px * page - left, (float)py * page, page, page,
                               2.0f / PAGE, 1 - 2.0f / PAGE, 1 - 4.0f / PAGE, 4.0f / PAGE - 1, 0, 0xFFFFFFFF);     /* smoothed, but not with the other side */
            }
    }
    for (i = 0; i < PART_COUNT; i++) {
        const Part *const p = &panel_parts[i];
        if (p->x < 0) {
            if (radar_back)
                flat_piece(batch(OVER, FROM_ATLAS, 0, 0, all, p->screen, 0), RADAR_X, RADAR_Y, RADAR_SIZE, RADAR_SIZE, 4.0f / ATLAS, 1 - 4.0f / ATLAS, 0, 0, 0, radar_back);
        } else
            flat_piece(batch(OVER, FROM_PARTS, 0, 0, all, p->screen, 0), p->x, p->y, p->wide * 8, p->high * 8, (float)p->at_x * 8 / PARTS_WIDE,
                       1 - (float)p->at_y * 8 / PARTS_HIGH, (float)p->wide * 8 / PARTS_WIDE, -(float)p->high * 8 / PARTS_HIGH, 0, 0xFFFFFFFF);
    }
    in_order(first, 0, 0);
    sprites = batch_count;
    batch(OVER, FROM_ATLAS, 0, 99, all, 6, 0);              /* none of the last ones takes the radar's */
    add_quads();
    for (radar = 1; radar < LEVELS; radar++)
        for (i = sprites; i < batch_count; i++)
            if (batches[i].count && batches[i].level == radar && order_count < BATCHES) {
                if (batches[i].how == SOLID)
                    batches[i].how = OVER;
                order[order_count++] = i;
            }
    lower_now = 0, target_wide = WIDE;
    return 1;
}

/* VDP2 can make a screen brighter or darker */
static void set_offset(int bit)
{
    int by[3] = { 0, 0, 0 }, i, up = 0, down = 0;
    u32 more = 0, less = 0;
    C3D_TexEnv *e;

    if (VREG(0x110) >> bit & 1)
        for (i = 0; i < 3; i++) {
            by[i] = (s32)((u32)VREG((VREG(0x112) >> bit & 1 ? 0x11A : 0x114) + (u32)i * 2) << 23) >> 23;
            if (by[i] > 0) more |= (u32)SDL_min(by[i], 255) << (i * 8), up = 1;
            if (by[i] < 0) less |= (u32)SDL_min(-by[i], 255) << (i * 8), down = 1;
        }
    e = C3D_GetTexEnv(1);
    C3D_TexEnvInit(e);
    if (up) {                               /* times the alpha: the color is so already */
        C3D_TexEnvSrc(e, C3D_RGB, GPU_CONSTANT, GPU_PREVIOUS, GPU_PREVIOUS);
        C3D_TexEnvOpRgb(e, GPU_TEVOP_RGB_SRC_COLOR, GPU_TEVOP_RGB_SRC_ALPHA, GPU_TEVOP_RGB_SRC_COLOR);
        C3D_TexEnvFunc(e, C3D_RGB, GPU_MULTIPLY_ADD);
        C3D_TexEnvColor(e, more);
    }
    e = C3D_GetTexEnv(2);
    C3D_TexEnvInit(e);
    C3D_TexEnvBufUpdate(C3D_RGB, down ? GPU_TEV_BUFFER_WRITE_CONFIG(false, true, false, false) : 0);
    if (down) {
        C3D_TexEnvSrc(e, C3D_RGB, GPU_CONSTANT, GPU_PREVIOUS, 0);
        C3D_TexEnvOpRgb(e, GPU_TEVOP_RGB_SRC_COLOR, GPU_TEVOP_RGB_SRC_ALPHA, 0);
        C3D_TexEnvFunc(e, C3D_RGB, GPU_MODULATE);
        C3D_TexEnvColor(e, less);
    }
    e = C3D_GetTexEnv(3);
    C3D_TexEnvInit(e);
    if (down) {
        C3D_TexEnvSrc(e, C3D_RGB, GPU_PREVIOUS_BUFFER, GPU_PREVIOUS, 0);
        C3D_TexEnvFunc(e, C3D_RGB, GPU_SUBTRACT);
    }
}

static void set_from(const Batch *b)
{
    C3D_TexEnv *e = C3D_GetTexEnv(0);

    C3D_TexEnvInit(e);
    if (b->from == FROM_PAGE) {             /* where its alpha is 0, the color that blinks */
        const u32 c = blinking_color(), r = c & 31, g = c >> 5 & 31, bl = c >> 10 & 31;
        C3D_TexBind(0, &page_tex[b->which]);
        C3D_TexEnvSrc(e, C3D_RGB, GPU_TEXTURE0, GPU_CONSTANT, GPU_TEXTURE0);
        C3D_TexEnvOpRgb(e, GPU_TEVOP_RGB_SRC_COLOR, GPU_TEVOP_RGB_SRC_COLOR, GPU_TEVOP_RGB_SRC_ALPHA);
        C3D_TexEnvFunc(e, C3D_RGB, GPU_INTERPOLATE);
        C3D_TexEnvSrc(e, C3D_Alpha, GPU_PRIMARY_COLOR, 0, 0);
        C3D_TexEnvFunc(e, C3D_Alpha, GPU_REPLACE);
        C3D_TexEnvColor(e, (r << 3 | r >> 2) | (g << 3 | g >> 2) << 8 | (bl << 3 | bl >> 2) << 16 | 0xFF000000u);
        return;
    }
    {
        C3D_Tex *t = b->from == FROM_ATLAS ? &atlas_tex : b->from == FROM_FILM ? &film_tex : b->from == FROM_PARTS ? &parts_tex : &layer_tex[b->which];
        C3D_TexSetFilter(t, b->soft ? GPU_LINEAR : GPU_NEAREST, b->soft ? GPU_LINEAR : GPU_NEAREST);
        C3D_TexBind(0, t);
    }
    C3D_TexEnvSrc(e, C3D_Both, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
    C3D_TexEnvFunc(e, C3D_Both, GPU_MODULATE);
}

static void set_how(int how)
{
    C3D_AlphaTest(how == SOLID || how == HALF, GPU_GREATER, 0);
    switch (how) {
    case SOLID: C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_ONE, GPU_ZERO, GPU_ONE, GPU_ZERO); break;
    case HALF:
        C3D_BlendingColor(0x80808080);
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_ONE, GPU_ONE_MINUS_CONSTANT_ALPHA, GPU_ONE, GPU_ONE_MINUS_CONSTANT_ALPHA);
        break;
    case SHADOW:
        C3D_BlendingColor(0x80808080);
        C3D_AlphaTest(true, GPU_GREATER, 0);
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_ZERO, GPU_CONSTANT_ALPHA, GPU_ZERO, GPU_ONE);
        break;
    case OVER: C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_ONE, GPU_ONE_MINUS_SRC_ALPHA, GPU_ONE, GPU_ONE_MINUS_SRC_ALPHA); break;
    default: C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_ONE_MINUS_DST_ALPHA, GPU_ONE, GPU_ONE_MINUS_DST_ALPHA, GPU_ONE);
    }
}

static void draw(C3D_RenderTarget *on, int from, int to, float eye)
{
    const int wide = on == lower_target ? LOWER : WIDE;
    const Batch *was = NULL;
    int i;

    C3D_RenderTargetClear(on, C3D_CLEAR_COLOR, 0, 0);
    C3D_FrameDrawOn(on);
    C3D_FVUnifSet(GPU_VERTEX_SHADER, eye_place, eye, 0, 0, 0);
    for (i = from; i < to; i++) {
        const Batch *b = &batches[order[i]];
        const Box *x = &boxes[b->box];
        if (x->left >= x->right || x->top >= x->bottom)
            continue;
        if (!was || was->box != b->box)
            C3D_SetScissor(GPU_SCISSOR_NORMAL, (u32)(HIGH - x->bottom), (u32)(wide - x->right), (u32)(HIGH - x->top), (u32)(wide - x->left));
        if (!was || was->from != b->from || was->which != b->which || was->soft != b->soft)
            set_from(b);
        if (!was || was->offset != b->offset)
            set_offset(b->offset);
        if (!was || was->how != b->how)
            set_how(b->how);
        C3D_DrawArrays(GPU_TRIANGLES, b->first, b->count);
        was = b;
    }
}

void render_picture(int blanks)
{
    enum { PREPARE = 25000000, FIRST = 90000000 };      /* so long, in ns, a picture may take with it */
    static int shown_was;
    static int stage_was = -1;
    static C3D_BufInfo info;
    const float slider = osGet3DSliderState();
    const int shown = VREG(0) >> 15, overlap = blanks > 1 && stage_number >= 0 && shown && shown_was && !options.fast;      /* a stage: at 60 pictures a second there is time for one after the other */
    int upper_end, lower;
    u64 from;

    wait_last = 0;
    ground_there = 0;
    busy = overlap;
    if (!overlap)
        C3D_FrameBegin(C3D_FRAME_SYNCDRAW); /* the last picture is drawn: its textures may change */
    from = plat_ns();
    if (stage_number != stage_was) {
        if (stage_number >= 0)
            vdp_new_stage();
        stage_was = stage_number;
    }
    part_from = from;
    vdp_look();
    part(0);
    buffer_now ^= 1;
    vertices = buffers[buffer_now];
    if (shown)
        make_picture();
    else
        order_count = vertex_count = batch_count = box_count = 0;
    upper_end = order_count;
    lower = shown && make_lower();
    part(4);
    render_idle();
    if (stage_number >= 0 && picture_now - pages_new_since > 2 && (!shown || !shown_was))       /* what is loaded is there now; the first one seen is nearly black */
        vdp_prepare(from + (shown ? FIRST : PREPARE));
    shown_was = shown;
    if (ground_there)
        vdp_ahead();
    part(6);
    if (!panels_below())
        pad_dark();
    GSPGPU_FlushDataCache(vertices, (u32)vertex_count * sizeof *vertices);
    vdp_flush();
    BufInfo_Init(&info);
    BufInfo_Add(&info, vertices, sizeof(Vertex), 3, 0x210);
    C3D_SetBufInfo(&info);
    draw(target[0], 0, upper_end, slider > 0 ? -slider * EYE : 0);
    if (slider > 0)
        draw(target[1], 0, upper_end, slider * EYE);
    if (lower) {
        pad_picture();
        draw(lower_target, upper_end, order_count, 0);
    }
    gfxSet3D(slider > 0);
    part(5);
    part_most[7] = SDL_max(part_most[7], plat_ns() - from - wait_last);
    cpu_ns += plat_ns() - from - wait_last;
    wait_ns += wait_last;
    ready_since = plat_since_shown(plat_ns());
    plat_hold(blanks, overlap ? (u64)((double)C3D_GetDrawingTime() * 1e6) : 0, slower > 0);
    given_at = plat_ns();
    given_since = plat_since_shown(given_at), given_over = overlap;
    C3D_FrameEnd(GX_CMDLIST_FLUSH);
}

const char *render_says(void)
{
    static char text[400];
    double waited;
    static u64 cpu_was;
    static u32 picture_was;
    const double each = (double)(cpu_ns - cpu_was) / 1e6 / SDL_max(picture_now - picture_was, 1u);

    double parts[7], most[8];
    int i;

    for (i = 0; i < 8; i++)
        most[i] = (double)part_most[i] / 1e6, part_most[i] = 0;
    for (i = 0; i < 7; i++)
        parts[i] = (double)part_ns[i] / 1e6 / SDL_max(picture_now - picture_was, 1u), part_ns[i] = 0;
    waited = (double)wait_ns / 1e6 / SDL_max(picture_now - picture_was, 1u), wait_ns = 0;
    cpu_was = cpu_ns, picture_was = picture_now;
    snprintf(text, sizeof text, "own %.2f most %.1f (atlas %.1f quads %.1f ground %.1f) (look %.2f atlas %.2f quads %.2f cells %.2f ground %.2f draw %.2f work %.2f wait %.2f; seen early %d late %d) vertices %d batches %d/%d atlas %d%% (new %d, %d starts) cells %d tiles %d+%d lost %d gpu %.2f cmd %.0f%%",
             each, most[7], most[1], most[2], most[4], parts[0], parts[1], parts[2], parts[3], parts[4], parts[5], parts[6], waited, seen_early, seen_late, vertex_count, order_count, batch_count, atlas_used * 100 / (ATLAS * ATLAS), atlas_made, atlas_starts, cells_made, tiles_made, tiles_waiting, lost,
             (double)C3D_GetDrawingTime(), (double)C3D_GetCmdBufUsage() * 100);
    seen_early = seen_late = 0;
    return text;
}

/* Where the time of the last picture went, for tests */
const char *render_last(void)
{
    static char text[260];
    int i, n = 0;

    for (i = 0; i < 7; i++)
        n += snprintf(text + n, sizeof text - n, "%s %.1f ", ((const char *[]){ "look", "atlas", "quads", "cells", "ground", "draw", "work" })[i], (double)part_last[i] / 1e6);
    snprintf(text + n, sizeof text - n, "wait %.1f given %.1f pages %d tiles %d new %d shown %d fade %03X gpu %.1f", (double)wait_last / 1e6, plat_since_shown(given_at), pages_made, tiles_made, atlas_made, VREG(0) >> 15, VREG(0x114) & 0x1FF, (double)C3D_GetDrawingTime());
    pages_made = 0;
    return text;
}

/* The last picture is on the screen, and the GPU does nothing more */
void render_rest(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
        C3D_FrameEnd(GX_CMDLIST_FLUSH);
    }
    gspWaitForVBlank();
}

/* The last picture of the upper screen, a dot for 6 x 6 of it. 0xAABBGGRR */
int render_small(u32 *to, int most_wide, int most_high, s32 *wide, s32 *high)
{
    enum { TIMES = 6, W = WIDE / TIMES, H = HIGH / TIMES };
    u8 *const all = linearMemAlign(WIDE * HIGH * 3, 128);
    int x, y, i, k;

    if (!all || W > most_wide || H > most_high) {
        linearFree(all);
        return 0;
    }
    render_rest();
    C3D_SyncDisplayTransfer((u32 *)target[0]->frameBuf.colorBuf, GX_BUFFER_DIM(HIGH, WIDE), (u32 *)(void *)all, GX_BUFFER_DIM(HIGH, WIDE),
                            GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGBA8) | GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB8));
    GSPGPU_InvalidateDataCache(all, WIDE * HIGH * 3);
    for (y = 0; y < H; y++)
        for (x = 0; x < W; x++) {
            u32 sum[3] = { 0, 0, 0 };
            for (i = 0; i < TIMES; i++)
                for (k = 0; k < TIMES; k++) {
                    const u8 *p = all + ((x * TIMES + i) * HIGH + (HIGH - 1 - y * TIMES - k)) * 3;
                    sum[0] += p[2], sum[1] += p[1], sum[2] += p[0];
                }
            to[y * W + x] = 0xFF000000u | sum[2] / (TIMES * TIMES) << 16 | sum[1] / (TIMES * TIMES) << 8 | sum[0] / (TIMES * TIMES);
        }
    linearFree(all);
    *wide = W, *high = H;
    return 1;
}

/* The last picture as files: for tests; b: the lower screen */
void render_save(const char *folder, int number)
{
    static u8 *room;
    int side, x, y;

    if (!room && !(room = linearMemAlign(WIDE * HIGH * 3, 128)))
        return;
    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
    C3D_FrameEnd(GX_CMDLIST_FLUSH);
    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
    C3D_FrameEnd(GX_CMDLIST_FLUSH);
    gspWaitForVBlank();
    for (side = 0; side < 3; side++) {
        const int wide = side == 2 ? LOWER : WIDE;
        C3D_RenderTarget *const from = side == 2 ? lower_target : target[side];
        char path[300];
        FILE *f;
        u8 *line;
        if (side == 2 ? !panels_below() : side && osGet3DSliderState() <= 0)
            continue;
        line = malloc(WIDE * 3);
        C3D_SyncDisplayTransfer((u32 *)from->frameBuf.colorBuf, GX_BUFFER_DIM(HIGH, wide), (u32 *)(void *)room, GX_BUFFER_DIM(HIGH, wide),
                                GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGBA8) | GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB8));
        GSPGPU_InvalidateDataCache(room, WIDE * HIGH * 3);
        snprintf(path, sizeof path, "%s%06d%s.ppm", folder, number, side == 2 ? "b" : side ? "r" : "");
        f = fopen(path, "wb");
        if (f && line) {
            fprintf(f, "P6 %d %d 255\n", wide, HIGH);
            for (y = 0; y < HIGH; y++) {
                for (x = 0; x < wide; x++) {
                    const u8 *p = room + (x * HIGH + (HIGH - 1 - y)) * 3;
                    line[x * 3] = p[2], line[x * 3 + 1] = p[1], line[x * 3 + 2] = p[0];
                }
                fwrite(line, 1, (size_t)wide * 3, f);
            }
        }
        if (f)
            fclose(f);
        free(line);
    }
}

static void own_texture(C3D_Tex *t, void *dots, int w, int h, GPU_TEXCOLOR format, int bytes)
{
    memset(t, 0, sizeof *t);
    t->data = dots;
    t->fmt = format;
    t->size = (u32)(w * h * bytes);
    t->width = (u16)w, t->height = (u16)h;
    t->param = GPU_TEXTURE_MODE(GPU_TEX_2D);
    C3D_TexSetWrap(t, GPU_REPEAT, GPU_REPEAT);
}

void render_start(void)
{
    C3D_AttrInfo *a;
    int i;

    C3D_Init(0x80000);
    for (i = 0; i < 2; i++) {
        target[i] = C3D_RenderTargetCreate(HIGH, WIDE, GPU_RB_RGBA8, -1);
        if (!target[i])
            plat_fail("Not enough video memory");
        C3D_RenderTargetSetOutput(target[i], GFX_TOP, i ? GFX_RIGHT : GFX_LEFT,
                                  GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGBA8) | GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB8));
        buffers[i] = linearMemAlign(VERTICES * sizeof(Vertex), 128);
        if (!buffers[i])
            plat_fail("Not enough memory");
    }
    lower_target = C3D_RenderTargetCreate(HIGH, LOWER, GPU_RB_RGBA8, -1);
    if (!lower_target)
        plat_fail("Not enough video memory");
    C3D_RenderTargetSetOutput(lower_target, GFX_BOTTOM, GFX_LEFT, GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGBA8) | GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB8));
    code = DVLB_ParseFile((u32 *)(uintptr_t)quads_shbin, quads_shbin_size);
    shaderProgramInit(&program);
    shaderProgramSetVsh(&program, &code->DVLE[0]);
    C3D_BindProgram(&program);
    eye_place = shaderInstanceGetUniformLocation(program.vertexShader, "eye");
    a = C3D_GetAttrInfo();
    AttrInfo_Init(a);
    AttrInfo_AddLoader(a, 0, GPU_FLOAT, 4);
    AttrInfo_AddLoader(a, 1, GPU_FLOAT, 3);
    AttrInfo_AddLoader(a, 2, GPU_UNSIGNED_BYTE, 4);
    C3D_DepthTest(false, GPU_ALWAYS, GPU_WRITE_COLOR);
    C3D_CullFace(GPU_CULL_NONE);
    vdp_start();
    own_texture(&atlas_tex, atlas, ATLAS, ATLAS, GPU_RGBA5551, 2);
    own_texture(&parts_tex, parts_texture, PARTS_WIDE, PARTS_HIGH, GPU_RGBA8, 4);
    own_texture(&film_tex, film_texture, FILM_WIDE, FILM_HIGH, GPU_RGBA5551, 2);
    for (i = 0; i < LAYERS; i++)
        own_texture(&layer_tex[i], layer_texture[i], LAYER_WIDE, LAYER_HIGH, GPU_RGBA8, 4);
    plat_log("the pictures' textures are ready, linear memory left %lu KB", linearSpaceFree() / 1024);
}

void render_end(void)
{
    if (!aptShouldClose())                  /* else the GPU isn't ours any more, and this would wait for it for ever */
        C3D_Fini();
}
