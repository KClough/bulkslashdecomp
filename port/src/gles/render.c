/* The picture with OpenGL ES 3, for cards that are too slow for ../render.c: the same shapes and layers, but each dot of the
 * screen only costs what is there. VDP1's shapes go into a picture of their own, with the priority of each dot beside its
 * color. VDP2's screens are then drawn one over the other, from the back to the front, with those shapes between them.
 *
 * The four scroll screens are made here, at the Saturn's size, and only sent when they changed. The turning screen is worked
 * out by the card. There are none of ../render.c's effects. */
#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include <GLES3/gl3.h>
#include "../main.h"
#include "../state.h"
#include "bottom.h"
#include "shaders.h"

enum { VRAM = 0x80000, REGISTERS = 0x05F80000, COLORS = 0x05F00000, SHAPES = 0x05C00000, SCREENS = 0x05E00000 };
enum { PLAIN, SHADOW, HALF };                   /* how a shape is drawn over others */

typedef struct {
    float place[4], texture[3];
    Uint8 shade[4];
    Uint32 command[3];
} Vertex;

typedef struct { int first, count, window, how, kind; } Batch;

static SDL_Window *window;
static SDL_GLContext context;
static int alone_width, alone_height;           /* without a window */
static int width, height;                       /* the picture's */
static SDL_Rect place;                          /* where it is in the window */
static float part = 1;
static int fresh = 1, same;

static Vertex *vertices;
static Batch *batches;
static int vertex_count, vertex_room, batch_count, batch_room, quads_indexed;
static GLuint vertex_buffer, index_buffer, shapes_array, nothing_array, blocks_buffer, blocks_array, tiles_buffer, tiles_array;

static GLuint shapes_frame, shapes_texture, shapes_depth, output_frame, output_texture;
static GLuint shape_words, screen_words, map_texture, color_texture, film_texture, menu_texture, mask_texture;
static int film_wide, film_high, film_there;

static u16 regs[0x90];                          /* VDP2's registers */
static u16 *shadow_words[2];                    /* what the card has of the video memory */
static Uint8 sky_uses[VRAM / 1024];             /* the rows of the video memory that the sky comes from */
static int sky_changed = 1;
static Uint8 sky_colors[2048];                  /* the numbers of its colors */
static int changed_map = 3;                     /* the turning screens' characters are to be read again: a bit for each */
static u8 *kept_raw[2];                         /* the same as the Saturn has it */
static Uint32 colors[2048];
#define REG(at) regs[(at) >> 1]

static void *check(void *made, const char *what)
{
    if (!made)
        fail("%s: %s", what, SDL_GetError());
    return made;
}

static u16 vdp2_16(u32 a) { return r16u(SCREENS + (a & (VRAM - 1))); }
static u8 vdp2_8(u32 a) { return r8u(SCREENS + (a & (VRAM - 1))); }
static u32 vdp2_32(u32 a) { return (u32)vdp2_16(a) << 16 | vdp2_16(a + 2); }

/* What this renderer leaves out is said once, so that a test finds it */
static void left_out(int which, const char *what)
{
    static u32 said;

    if (said >> which & 1)
        return;
    said |= 1u << which;
    log_line("frame %d: %s isn't drawn as the Saturn does", frame_number(), what);
#ifdef PILOT
    printf("not drawn: %s\n", what);
#endif
}

#ifdef PILOT
/* BULKSLASH_TIMES=1: how long each step takes, by itself: the card is waited for after each */
enum { T_VERTICES, T_WORDS, T_PANELS, T_SHAPES, T_BACK, T_SPRITES, T_PANEL, T_GROUND, T_REST, T_COUNT };
static int timing = -1;
static double times[T_COUNT];
static void time_step(int what)
{
    static Uint64 last;
    static int pictures;
    Uint64 now;
    int i;

    if (timing < 0)
        timing = SDL_getenv("BULKSLASH_TIMES") != NULL;
    if (!timing)
        return;
    glFinish();
    now = SDL_GetTicksNS();
    if (what >= 0 && stage_number >= 0)
        times[what] += (double)(now - last) / 1e6;
    last = now;
    if (what != T_REST || stage_number < 0 || ++pictures < 100)
        return;
    printf("times: vertices %.2f words %.2f panels %.2f; shapes %.2f back %.2f sprites %.2f panel %.2f ground %.2f rest %.2f\n", times[0] / pictures,
           times[1] / pictures, times[2] / pictures, times[3] / pictures, times[4] / pictures, times[5] / pictures, times[6] / pictures, times[7] / pictures, times[8] / pictures);
    for (i = 0; i < T_COUNT; i++)
        times[i] = 0;
    pictures = 0;
}
#else
#define time_step(what) ((void)0)
#endif

/* ---- shaders ---- */

static GLuint shader(GLenum kind, const char *defines, const char *text)
{
    const char *all[4] = { "#version 300 es\n", defines, head, text };
    const GLuint s = glCreateShader(kind);
    GLint ok = 0;

    glShaderSource(s, 4, all, NULL);
    glCompileShader(s);
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char why[2048];
        glGetShaderInfoLog(s, sizeof why, NULL, why);
        fail("A shader can't be made: %s", why);
    }
    return s;
}

static GLuint program(const char *defines, const char *vertex, const char *fragment)
{
    const GLuint p = glCreateProgram(), v = shader(GL_VERTEX_SHADER, defines, vertex), f = shader(GL_FRAGMENT_SHADER, defines, fragment);
    static const char *const units[] = { "words", "colors", "film", "mask", "dots", "drawn", "picture", "map", "sky" };
    static const int unit[] = { 0, 1, 2, 3, 2, 2, 2, 4, 1 };
    GLint ok = 0;
    int i;

    glAttachShader(p, v);
    glAttachShader(p, f);
    glLinkProgram(p);
    glGetProgramiv(p, GL_LINK_STATUS, &ok);
    if (!ok) {
        char why[2048];
        glGetProgramInfoLog(p, sizeof why, NULL, why);
        fail("A shader can't be made: %s", why);
    }
    glDeleteShader(v);
    glDeleteShader(f);
    glUseProgram(p);
    for (i = 0; i < (int)SDL_arraysize(units); i++) {
        const GLint at = glGetUniformLocation(p, units[i]);
        GLenum kind = 0;
        GLint size;
        GLuint number;
        if (at < 0)
            continue;
        glGetUniformIndices(p, 1, &units[i], &number);
        glGetActiveUniform(p, number, 0, NULL, &size, &kind, (char[1]){ 0 });
        if (kind == GL_SAMPLER_2D || kind == GL_UNSIGNED_INT_SAMPLER_2D)
            glUniform1i(at, unit[i]);
    }
    return p;
}

static int can_fetch;                           /* a shader can read what is there already */
typedef struct { int key; GLuint p; GLint colors_from, table, dots; } Shape;
static Shape shapes[64];
static int shape_count;
static struct { GLuint p; GLint kinds, added, which; } sprites_with;
static struct { GLuint p; GLint look, lines; } look_with;
static struct { GLuint p; GLint added, which; } over_with;
static GLuint panel_with, blocks_with;
static struct { GLuint p; GLint where, turned, added; } lower_with;
static struct { GLuint p; GLint where, from; } sky_with;
static struct { GLuint p; GLint where, kinds, added, which; } radar_with;
typedef struct {
    int key;
    GLuint p;
    GLint screen, middle, lines, how, base, whole, most, numbers, mixed, choice, added, table, scale, kinds, drawn_added, which;
} Ground;
static Ground grounds[24];
static int ground_count;

/* The bits of a dot that VDP2 looks at, by the sprites' type: as split() in quad.frag */
static const struct { Uint8 at, bits, ratio, ratio_bits; Uint16 number, shadow; } types[16] = {
    { 14, 3, 11, 7, 0x7FF, 0 }, { 13, 7, 11, 3, 0x7FF, 0 }, { 14, 1, 11, 7, 0x7FF, 0x8000 }, { 13, 3, 11, 3, 0x7FF, 0x8000 },
    { 13, 3, 10, 7, 0x3FF, 0x8000 }, { 12, 7, 11, 1, 0x7FF, 0x8000 }, { 12, 7, 10, 3, 0x3FF, 0x8000 }, { 12, 7, 9, 7, 0x1FF, 0x8000 },
    { 7, 1, 0, 0, 0x7F, 0 }, { 7, 1, 6, 1, 0x3F, 0 }, { 6, 3, 0, 0, 0x3F, 0 }, { 0, 0, 6, 3, 0x3F, 0 },
    { 7, 1, 0, 0, 0xFF, 0 }, { 7, 1, 6, 1, 0xFF, 0 }, { 6, 3, 0, 0, 0xFF, 0 }, { 0, 0, 6, 3, 0xFF, 0 }
};

/* What the shader of a shape is made for: its format, 6: one color, 7: a film's picture; 8: a shadow, 16: shaded, 32: a mesh,
 * 64: half of it over what is there */
static int kind_of(int textured, int film, int mode, int soft)
{
    const int drawing = mode & 7;

    return (!textured ? 6 : film ? 7 : SDL_min(mode >> 3 & 7, 5)) | (drawing == 1) << 3 | (drawing >= 4) << 4 | (mode & 256 && !soft && drawing != 1) << 5 |
           (can_fetch && drawing != 1 && (soft || drawing == 3 || drawing == 7)) << 6;
}

/* The shapes' shader for a kind and a type of sprites (and 16: they can be RGB): made when it is first needed */
static const Shape *shape_with(int kind, int type)
{
    const int key = kind | type << 7, t = type & 15;
    char defines[400];
    Shape *s;
    int i;

    for (i = 0; i < shape_count; i++)
        if (shapes[i].key == key)
            return &shapes[i];
    if (shape_count == SDL_arraysize(shapes)) {
        glDeleteProgram(shapes[0].p);
        shapes[0] = shapes[--shape_count];
    }
    s = &shapes[shape_count++];
    SDL_snprintf(defines, sizeof defines, "%s#define OVER %d\n#define FORMAT %d\n#define SHADE %d\n#define MESH %d\n#define AT %du\n#define BITS %du\n#define RATIO %du\n"
                 "#define RATIO_BITS %du\n#define NUMBER %du\n#define SHADOW %du\n#define RGB %du\n",
                 kind & 64 ? "#extension GL_EXT_shader_framebuffer_fetch : require\n" : "", kind >> 6, kind & 7, kind & 8 ? 1 : kind & 16 ? 2 : 0, kind >> 5 & 1,
                 types[t].at, types[t].bits, types[t].ratio, types[t].ratio_bits, types[t].number, types[t].shadow, type & 16 ? 0x8000 : 0);
    s->key = key;
    s->p = program(defines, quad_vert, quad_frag);
    s->colors_from = glGetUniformLocation(s->p, "colors_from");
    s->table = glGetUniformLocation(s->p, "table");
    s->dots = glGetUniformLocation(s->p, "dots");
#ifdef PILOT
    printf("a shader for shapes: %d of type %d\n", kind, type);
#endif
    return s;
}

/* The turning screen's shader for a kind of screen: made when it is first needed */
enum { TWO = 16, BITMAP = 32, TABLE = 64, MASKED = 128, DIVIDED = 256, OVER = 512, OVER_IT = 1024, SPLIT = 2048 };  /* 4096 on: RPMD */
static const Ground *ground_with(int key)
{
    char defines[400];
    Ground *g;
    int i;

    for (i = 0; i < ground_count; i++)
        if (grounds[i].key == key)
            return &grounds[i];
    if (ground_count == SDL_arraysize(grounds)) {
        glDeleteProgram(grounds[0].p);
        grounds[0] = grounds[--ground_count];
    }
    g = &grounds[ground_count++];
#define HAS(bit) ((key & (bit)) != 0)
    SDL_snprintf(defines, sizeof defines, "#define FORMAT %d\n#define TWO %d\n#define FLAT %d\n#define MASKED %d\n#define DIVIDED %d\n"
                 "#define OVER %d\n#define OVER_IT %d\n#define SPLIT %d\n#define PARAMETERS %d\n%s", key & 7, HAS(TWO), HAS(BITMAP),
                 HAS(MASKED), HAS(DIVIDED), HAS(OVER), HAS(OVER_IT), HAS(SPLIT), key >> 12, key & TABLE ? "#define TABLE\n" : "");
#ifdef PILOT
    printf("a shader for the ground: %d\n", key);
#endif
    g->key = key;
    g->p = program(defines, ground_vert, ground_frag);
#define AT(name) g->name = glGetUniformLocation(g->p, #name)
    AT(screen); AT(middle); AT(lines); AT(how); AT(base); AT(whole); AT(most); AT(numbers); AT(mixed); AT(choice); AT(added); AT(table); AT(scale); AT(kinds); AT(drawn_added); AT(which);
#undef AT
    return g;
}

/* ---- textures ---- */

static GLuint texture(GLenum format, int w, int h, GLint filter)
{
    GLuint t;

    glGenTextures(1, &t);
    glActiveTexture(GL_TEXTURE7);
    glBindTexture(GL_TEXTURE_2D, t);
    glTexStorage2D(GL_TEXTURE_2D, 1, format, w, h);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    return t;
}

static void use(int unit, GLuint t)
{
    glActiveTexture(GL_TEXTURE0 + (GLenum)unit);
    glBindTexture(GL_TEXTURE_2D, t);
}

static void send(GLuint to, int y, int w, int h, GLenum format, GLenum type, const void *from)
{
    use(7, to);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, y, w, h, format, type, from);
}

/* The video memory's rows of 1024 bytes that aren't what they were */
static void send_words(int which, u32 from, GLuint to)
{
    enum { ACROSS = 512, ROWS = VRAM / 1024 };
    u16 *kept = shadow_words[which];
    int y, first = -1;

    for (y = 0; y <= ROWS; y++) {
        const u8 *row = at(from + (u32)y * 1024);
        int changed = 0, x;
        if (y < ROWS && memcmp(row, kept_raw[which] + y * 1024, 1024)) {
            changed = 1;
            if (which && sky_uses[y])
                sky_changed = 1;
            memcpy(kept_raw[which] + y * 1024, row, 1024);
            memcpy(kept + y * ACROSS, row, 1024);
            for (x = 0; x < ACROSS; x++)
                kept[y * ACROSS + x] = SWAP16(kept[y * ACROSS + x]);
        }
        if (changed && first < 0)
            first = y;
        else if (!changed && first >= 0) {
            send(to, first, ACROSS, y - first, GL_RED_INTEGER, GL_UNSIGNED_SHORT, kept + first * ACROSS);
            if (which)
                changed_map = 3;
            first = -1;
        }
    }
}

/* As fill_rest() in ../render.c */
static void find_colors(void)
{
    const int mode = r16u(REGISTERS + 0x0E) >> 12 & 3;
    Uint32 now[2048];
    u32 i;

    for (i = 0; i < 0x90; i++)
        regs[i] = r16u(REGISTERS + i * 2);
    for (i = 0; i < 2048; i++) {
        u32 c;
        if (mode >= 2) {
            c = r32u(COLORS + (i & 1023) * 4);
            now[i] = (c & 0xFFFFFF) | (c >> 31) * 0xFF000000u;
        } else {
            c = r16u(COLORS + (mode ? i : i & 1023) * 2);
            now[i] = (c & 31) * 255 / 31 | (c >> 5 & 31) * 255 / 31 << 8 | (c >> 10 & 31) * 255 / 31 << 16 | (c >> 15) * 0xFF000000u;
        }
    }
    if (memcmp(now, colors, sizeof now)) {
        memcpy(colors, now, sizeof now);
        send(color_texture, 0, 2048, 1, GL_RGBA, GL_UNSIGNED_BYTE, colors);
    }
}

/* ---- VDP1's shapes: as in ../render.c ---- */

static float across(void) { return (float)(screen_width + 2 * wide_extra()); }
static float down(void) { return (float)(screen_height + 2 * tall_extra()); }

static Vertex *new_vertices(int window_number, int how, int kind)
{
    Batch *b = batch_count ? &batches[batch_count - 1] : 0;

    if (vertex_count + 4 > vertex_room) {
        vertex_room = vertex_room * 2 + 4096;
        vertices = check(realloc(vertices, (size_t)vertex_room * sizeof *vertices), "Not enough memory");
    }
    if (!b || b->window != window_number || b->how != how || b->kind != kind) {
        if (batch_count == batch_room) {
            batch_room = batch_room * 2 + 64;
            batches = check(realloc(batches, (size_t)batch_room * sizeof *batches), "Not enough memory");
        }
        b = &batches[batch_count++];
        b->first = vertex_count / 4;
        b->count = 0;
        b->window = window_number;
        b->how = how;
        b->kind = kind;
    }
    b->count++;
    vertex_count += 4;
    return &vertices[vertex_count - 4];
}

static double volume(const Quad *q, int a, int b, int c)
{
    return q->x[a] * ((double)q->y[b] * q->w[c] - (double)q->w[b] * q->y[c]) -
           q->y[a] * ((double)q->x[b] * q->w[c] - (double)q->w[b] * q->x[c]) +
           q->w[a] * ((double)q->x[b] * q->y[c] - (double)q->y[b] * q->x[c]);
}

/* How the picture is spread over the quad: as if it were a square seen from somewhere. Where that can't be (three
 * corners, or a twisted one), each half is spread for itself. */
static void spread(const Quad *q, float by[4])
{
    double v[4], low, high;
    int i;

    v[0] = volume(q, 1, 2, 3);
    v[1] = volume(q, 0, 2, 3);
    v[2] = volume(q, 0, 1, 3);
    v[3] = volume(q, 0, 1, 2);
    low = high = v[0];
    for (i = 1; i < 4; i++) {
        low = v[i] < low ? v[i] : low;
        high = v[i] > high ? v[i] : high;
    }
    if (high < 0) {
        const double t = -low;
        low = -high;
        high = t;
    }
    for (i = 0; i < 4; i++)
        by[i] = low > 0 && high < low * 64 ? (float)(high / fabs(v[i])) : 1;
}

static void add_quad(const Quad *q, int kind)
{
    static const float us[4] = { 0, 1, 1, 0 }, vs[4] = { 0, 0, 1, 1 };
    Vertex *to;
    float by[4];
    const float aside = (float)wide_extra() * (q->radar ? 1 + panels_out() : 1);
    const float below = (float)tall_extra() * (q->radar ? 1 - panels_out() : 1);
    const float size = q->hud || q->radar ? 1 : 1 / zoomed_out();
    const float middle_x = (float)screen_width / 2 * (1 - size) + aside, middle_y = (float)screen_height / 2 * (1 - size) + below;
    const int drawing = q->mode & 7, textured = kind < 4, soft = q->mode & 256 && settings.smooth_mesh && drawing != 1;
    Uint32 flags = (Uint32)textured;
    int i, j;

    if (!(q->w[0] > 0) && !(q->w[1] > 0) && !(q->w[2] > 0) && !(q->w[3] > 0))
        return;
    if (textured) {
        const int w = (q->size >> 8 & 63) * 8, h = q->size & 255;
        if (!w || !h)
            return;
        if (film_there && w == film_wide && h == film_high && (q->mode >> 3 & 7) == 5 && !drawing)
            flags |= 2;
        spread(q, by);
    } else
        by[0] = by[1] = by[2] = by[3] = 1;
    if (soft)
        flags |= 4 | 8;
    to = new_vertices(q->window, drawing == 1 ? SHADOW : (drawing == 3 || drawing == 7 || soft) && !can_fetch ? HALF : PLAIN, kind_of(textured, flags >> 1 & 1, q->mode, soft));
    for (i = 0; i < 4; i++) {
        Vertex *v = &to[i];
        const u16 shade = q->mode & 4 ? r16u(SHAPES + q->gouraud * 8u + (u32)i * 2) : 0x4210;
        v->place[0] = (q->x[i] * size + middle_x * q->w[i]) * 2 / across() - q->w[i];
        v->place[1] = q->w[i] - (q->y[i] * size + middle_y * q->w[i]) * 2 / down();
        v->place[2] = 2 * (q->w[i] - q->front) - q->w[i];
        v->place[3] = q->w[i];
        v->texture[0] = (q->control & 16 ? 1 - us[i] : us[i]) * by[i];
        v->texture[1] = (q->control & 32 ? 1 - vs[i] : vs[i]) * by[i];
        v->texture[2] = by[i];
        for (j = 0; j < 3; j++)
            v->shade[j] = (Uint8)(shade >> (j * 5) & 31);
        v->shade[3] = 0;
        v->command[0] = (Uint32)q->picture << 16 | q->size;
        v->command[1] = (Uint32)q->mode << 16 | q->color;
        v->command[2] = flags;
    }
}

/* A line, as a quad one dot wide */
static void add_line(const Quad *q, int a, int b)
{
    Quad line = *q;
    const float half = q->hud || q->radar ? 0.5f : 0.5f * zoomed_out();
    float x0, y0, x1, y1, dx, dy, length;

    if (q->w[a] <= q->front || q->w[b] <= q->front)
        return;
    x0 = q->x[a] / q->w[a] + 0.5f;
    y0 = q->y[a] / q->w[a] + 0.5f;
    x1 = q->x[b] / q->w[b] + 0.5f;
    y1 = q->y[b] / q->w[b] + 0.5f;
    dx = x1 - x0;
    dy = y1 - y0;
    length = sqrtf(dx * dx + dy * dy);
    dx = length > 0 ? dx / length * half : half;
    dy = length > 0 ? dy / length * half : 0;
    line.x[0] = x0 - dx + dy; line.y[0] = y0 - dy - dx;
    line.x[1] = x1 + dx + dy; line.y[1] = y1 + dy - dx;
    line.x[2] = x1 + dx - dy; line.y[2] = y1 + dy + dx;
    line.x[3] = x0 - dx - dy; line.y[3] = y0 - dy + dx;
    line.w[0] = line.w[1] = line.w[2] = line.w[3] = 1;
    line.front = 0;
    add_quad(&line, 4);
}

static int panels_below(void);

/* below: only those of the radar, for the second screen; else all, but not those if they are there */
static void make_vertices(int below)
{
    const int apart = panels_below();
    int i;

    vertex_count = batch_count = 0;
    for (i = 0; i < quad_count; i++) {
        Quad half;
        const Quad *q = &quads[i];
        const int kind = q->control & 15;
        if (apart && q->radar != below)
            continue;
        if (part < 1 && q->thing >= 0) {
            int j;
            half = *q;
            for (j = 0; j < 4; j++) {
                half.x[j] = q->before_x[j] + (q->x[j] - q->before_x[j]) * part;
                half.y[j] = q->before_y[j] + (q->y[j] - q->before_y[j]) * part;
                half.w[j] = q->before_w[j] + (q->w[j] - q->before_w[j]) * part;
            }
            q = &half;
        }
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

/* The numbers of the corners for so many quads; an array that uses them is bound */
static void need_quads(int count)
{
    static const Uint32 order[6] = { 0, 1, 2, 0, 2, 3 };
    Uint32 *all;
    int i;

    if (count <= quads_indexed)
        return;
    quads_indexed = count * 2 + 1024;
    all = check(malloc((size_t)quads_indexed * sizeof order), "Not enough memory");
    for (i = 0; i < quads_indexed * 6; i++)
        all[i] = (Uint32)(i / 6 * 4) + order[i % 6];
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr)((size_t)quads_indexed * sizeof order), all, GL_STATIC_DRAW);
    free(all);
}

static void send_vertices(void)
{
    if (!vertex_count)
        return;
    glBindVertexArray(shapes_array);
    glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer);
    glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)((size_t)vertex_count * sizeof(Vertex)), vertices, GL_STREAM_DRAW);
    need_quads(vertex_count / 4);
}

static SDL_Rect scissor_of(const Window *w)
{
    SDL_Rect r;
    const float x = (float)width / across(), y = (float)height / down(), aside = (float)wide_extra(), above = (float)tall_extra();
    const int all = w->left <= 0 && w->right >= screen_width - 1;           /* then the sides belong to it too */
    const float left = all ? 0 : (float)w->left + aside, right = all ? across() : (float)(w->right + 1) + aside;
    const int full = w->top <= 0 && w->bottom >= screen_height - 1;
    const float top = full ? 0 : (float)w->top + above, bottom = full ? down() : (float)(w->bottom + 1) + above;

    r.x = SDL_clamp((int)lroundf(left * x), 0, width);
    r.y = SDL_clamp((int)lroundf(top * y), 0, height);
    r.w = SDL_clamp((int)lroundf(right * x), r.x, width) - r.x;
    r.h = SDL_clamp((int)lroundf(bottom * y), r.y, height) - r.y;
    return r;
}

static int sprite_levels;                       /* a bit for each priority that a sprite can have */

/* A bit for each priority register that a dot of a shape can use */
static int priorities_of(const Uint32 *c, int type, int rgb)
{
    const Uint32 format = c[1] >> 19 & 7, bank = c[1] & 0xFFFF;
    int used = 0, k;
#define USES(dot) (used |= 1 << (rgb && (dot) & 0x8000 ? 0 : ((dot) >> types[type].at & types[type].bits)))

    if ((c[1] >> 16 & 7) == 1)
        return 0;
    if (c[2] & 1 && format >= 5)
        return rgb ? 1 : 255;
    if (c[2] & 1 && format == 1)
        for (k = 0; k < 16; k++)
            USES(r16u(SHAPES + (((bank << 3) + (u32)k * 2) & (VRAM - 1))));
    else if (type >= 8 && c[2] & 1)
        return 255;                             /* the dot itself says it */
    else
        USES(bank);
#undef USES
    return used;
}

enum { TILES_X = 32, TILES_Y = 24 };
static Uint8 tiles[TILES_Y][TILES_X];           /* a bit for each priority that a shape can have there */

static void find_tiles(int type, int rgb, Uint32 levels)
{
    int i, k, x, y;

    memset(tiles, 0, sizeof tiles);
    sprite_levels = 0;
    for (i = 0; i < vertex_count; i += 4) {
        const Vertex *v = &vertices[i];
        const int used = priorities_of(v->command, type, rgb);
        float low[2] = { 1, 1 }, high[2] = { -1, -1 };
        int here = 0, from[2], to[2];
        for (k = 0; k < 8; k++)
            if (used >> k & 1)
                here |= 1 << (levels >> (k * 4) & 7);
        here &= ~1;
        if (!here)
            continue;
        sprite_levels |= here;
        for (k = 0; k < 4; k++) {
            const float w = v[k].place[3];
            int axis;
            for (axis = 0; axis < 2; axis++) {
                const float at_x = w > 1e-3f ? v[k].place[axis] / w : 0;
                low[axis] = w > 1e-3f ? SDL_min(low[axis], at_x) : -1;
                high[axis] = w > 1e-3f ? SDL_max(high[axis], at_x) : 1;
                if (!(w > 1e-3f) || low[axis] < -1)
                    low[axis] = -1;
                if (!(w > 1e-3f) || high[axis] > 1)
                    high[axis] = 1;
            }
            if (!(w > 1e-3f)) {                 /* it is cut: anywhere */
                low[0] = low[1] = -1;
                high[0] = high[1] = 1;
                break;
            }
        }
        if (low[0] > high[0] || low[1] > high[1])
            continue;
        from[0] = (int)floorf((low[0] + 1) / 2 * TILES_X - 0.02f);
        to[0] = (int)floorf((high[0] + 1) / 2 * TILES_X + 0.02f);
        from[1] = (int)floorf((1 - high[1]) / 2 * TILES_Y - 0.02f);
        to[1] = (int)floorf((1 - low[1]) / 2 * TILES_Y + 0.02f);
        for (y = SDL_max(from[1], 0); y <= SDL_min(to[1], TILES_Y - 1); y++)
            for (x = SDL_max(from[0], 0); x <= SDL_min(to[0], TILES_X - 1); x++)
                tiles[y][x] |= (Uint8)here;
    }
}

/* The batches, into the bound picture. all: nothing is cut off, and there is no stencil */
static void draw_batches(Uint32 levels, Uint32 mix, int all)
{
    const int control = REG(0xE0), type = control & 15, by_color = REG(0xEC) & 64 && (control >> 12 & 3) == 3;
    int i, now = -1, kind = -1;

    use(0, shape_words);
    use(1, color_texture);
    use(2, film_texture);
    glBindVertexArray(shapes_array);
    if (!all) {
        glEnable(GL_SCISSOR_TEST);
        glEnable(GL_STENCIL_TEST);
    }
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
    glBlendColor(0.5f, 0.5f, 0.5f, 0.5f);
    for (i = 0; i < batch_count; i++) {
        const Batch *b = &batches[i];
        const SDL_Rect r = scissor_of(&windows[b->window]);
        if (!r.w || !r.h)
            continue;
        glScissor(r.x, height - r.y - r.h, r.w, r.h);
        if (b->kind != kind) {
            const Shape *with = shape_with(kind = b->kind, type | (control & 32) >> 1);
            glUseProgram(with->p);
            if (now < 0 || with->table >= 0) {
                glUniform1ui(with->colors_from, (REG(0xE4) >> 4 & 7u) << 8);
                glUniform4ui(with->table, levels, mix, (Uint32)by_color, by_color && colors[0] >> 31);
                glUniform3f(with->dots, across() / (float)width, down() / (float)height, (float)height);
            }
        }
        if (now != b->how) {
            now = b->how;
            if (now == PLAIN) {
                glDisable(GL_BLEND);
                glStencilFunc(GL_ALWAYS, 1, 255);
            } else if (now == SHADOW) {         /* only over what is there */
                glEnable(GL_BLEND);
                glBlendFuncSeparate(GL_ZERO, GL_CONSTANT_COLOR, GL_ZERO, GL_ONE);
                glStencilFunc(GL_EQUAL, 1, 255);
            } else
                glBlendFuncSeparate(GL_CONSTANT_COLOR, GL_CONSTANT_COLOR, GL_ONE, GL_ZERO);
        }
        if (now == HALF) {                      /* each for itself: half of it over what is there, all of it where nothing is */
            int k;
            for (k = b->first; k < b->first + b->count; k++) {
                const void *from = (const void *)((size_t)k * 6 * sizeof(Uint32));
                glEnable(GL_BLEND);
                glStencilFunc(GL_EQUAL, 1, 255);
                if (vertices[k * 4].command[2] & 8)     /* a mesh: the shape there still hides what is behind it */
                    glColorMask(1, 1, 1, 0);
                glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, from);
                glColorMask(1, 1, 1, 1);
                glDisable(GL_BLEND);
                glStencilFunc(GL_NOTEQUAL, 1, 255);
                glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, from);
            }
        } else
            glDrawElements(GL_TRIANGLES, b->count * 6, GL_UNSIGNED_INT, (const void *)((size_t)b->first * 6 * sizeof(Uint32)));
    }
    glDisable(GL_STENCIL_TEST);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_BLEND);
}

/* The priority of each of the sprites' registers, 4 bits for each, and a bit for each that mixes */
static Uint32 find_levels(Uint32 *mix)
{
    const int control = REG(0xE0), how = control >> 12 & 3, least = control >> 8 & 7;
    Uint32 levels = 0;
    int i;

    *mix = 0;
    for (i = 0; i < 8; i++) {
        const Uint32 level = REG(0xF0 + (i & 6)) >> ((i & 1) * 8) & 7u;
        levels |= level << (i * 4);
        if (REG(0xEC) & 64 && (how == 0 ? i <= least : how == 1 ? i == least : how == 2 && i >= least))
            *mix |= 1u << i;
    }
    return levels;
}

static void draw_shapes(void)
{
    static const GLenum depth = GL_DEPTH_STENCIL_ATTACHMENT;
    Uint32 mix;
    const Uint32 levels = find_levels(&mix);

    find_tiles(REG(0xE0) & 15, REG(0xE0) & 32, levels);
    glBindFramebuffer(GL_FRAMEBUFFER, shapes_frame);
    glViewport(0, 0, width, height);
    glDisable(GL_SCISSOR_TEST);
    glClearColor(0, 0, 0, 0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    if (batch_count)
        draw_batches(levels, mix, 0);
    glInvalidateFramebuffer(GL_FRAMEBUFFER, 1, &depth);
}

/* ---- VDP2 ---- */

/* How many dots it shows */
static void vdp2_size(int *w, int *h)
{
    static const int wide[4] = { 320, 352, 640, 704 }, high[4] = { 224, 240, 256, 256 };
    const int tvmd = REG(0);

    *w = wide[tvmd & 3];
    *h = high[tvmd >> 4 & 3] * ((tvmd >> 6 & 3) == 3 ? 2 : 1);
}

static int in_window(u32 number, int x, int y)
{
    const u32 a = 0xC0 + number * 8, table = REG(0xD8 + number * 4);
    int from = REG(a) & 1023, to = REG(a + 4) & 1023;

    if (table & 0x8000) {
        const u32 t = (((table & 7) << 16 | REG(0xDA + number * 4)) << 1) + (u32)y * 4;
        from = vdp2_16(t) & 1023;
        to = vdp2_16(t + 2) & 1023;
    }
    if (!(REG(0) & 2)) {
        from /= 2;
        to /= 2;
    }
    return x >= from && x <= to && y >= (int)(REG(a + 2) & 511) && y <= (int)(REG(a + 6) & 511);
}

/* Is a screen hidden here? how: its byte of WCTLA to WCTLD */
static int hidden(u32 how, int x, int y)
{
    const int all = (how & 128) != 0;

    if (!(how & 0x2A))
        return 0;
    if (how & 2) {
        const int w = in_window(0, x, y) != (int)(how & 1);
        if (how & 8) {
            const int v = in_window(1, x, y) != (int)(how >> 2 & 1);
            return all ? w && v : w || v;
        }
        return w;
    }
    if (how & 8)
        return in_window(1, x, y) != (int)(how >> 2 & 1);
    return all;
}

/* What is added to a screen's color */
static void offset_of(u32 bit, int by[3])
{
    const u32 a = REG(0x112) >> bit & 1 ? 0x11A : 0x114;
    int i;

    for (i = 0; i < 3; i++)
        by[i] = REG(0x110) >> bit & 1 ? (int)((REG(a + (u32)i * 2) & 511u) ^ 256u) - 256 : 0;
}

/* A color as it goes over what is behind it: that shows through by its alpha */
static Uint32 ready(Uint32 c, const int by[3], int mixes, int ratio)
{
    const int left = !mixes || REG(0xEC) & 0x100 ? 32 : 32 - ratio;
    Uint32 to = 0;
    int i;

    for (i = 0; i < 3; i++) {
        const int v = SDL_clamp((int)(c >> (i * 8) & 255) + by[i], 0, 255);
        to |= (Uint32)((v * left + 16) / 32) << (i * 8);
    }
    return to | (Uint32)(!mixes ? 255 : REG(0xEC) & 0x100 ? 0 : (left * 255 + 16) / 32) << 24;
}

static Uint32 rgb555(u32 c) { return (c & 31) * 255 / 31 | (c >> 5 & 31) * 255 / 31 << 8 | (c >> 10 & 31) * 255 / 31 << 16; }

typedef struct {                                /* a scroll screen, or its dots of one priority */
    Uint32 *dots, *sent;
    int w, h, sent_w, sent_h, any, now;
    int first_block, block_count;               /* what is drawn of it */
    Uint64 used[32];                            /* a bit for each block of 16 by 16 dots where something is */
    GLuint texture[3];                          /* the card may still read the last ones */
} Panel;
static Panel panels[8];

typedef struct {                                /* a character on a screen */
    int x, y;
    u32 cell, palette;
    int flip_x, flip_y, front, special, below;
} Cell;

/* The parts of the panels that go to the second screen, with the names of their characters: messages can fly over the same places,
 * and stay. Where a part is there, in the Saturn's dots */
typedef struct { u32 screen; int column, row, wide, high; u32 first, last; int x, y; } Part;
static const Part parts[] = {
    { 0,  2, 16,  7,  1, 0x001, 0x0FF,  16,   8 },          /* the weapon's name */
    { 0,  1, 17,  9,  2, 0x1CC, 0x1E8,   8,  16 },          /* its energy, the charge */
    { 1,  1, 20,  9,  7, 0x402, 0x47E,   8,  40 },          /* the player's energy */
    { 0, 13, 24, 14,  3, 0x100, 0x153, 104,   8 },          /* the points */
    { 1, 29, 24, 10,  3, 0x500, 0x500, 232,   8 },          /* the time: behind it, TIME, the time */
    { 0, 29, 24,  4,  1, 0x154, 0x157, 232,   8 },
    { 0, 29, 25,  8,  2, 0x134, 0x14E, 232,  16 },
    { 1, 34, 15,  5, 10, 0x480, 0x4E2, 272,  49 },          /* the speed: the bar, SPEED (as high as the energy's triangle), the number */
    { 0, 34, 14,  5,  1, 0x158, 0x15C, 272,  41 },
    { 0, 34, 21,  2,  2, 0x165, 0x17E, 272,  97 },
    { 1, 31,  2,  8,  8, 0x500, 0x500,  -1,  -1 }           /* behind the radar: drawn larger */
};
enum { LOWER_WIDE = 320, LOWER_HIGH = 224 };
static const SDL_Rect radar_from = { 248, 16, 64, 64 }, radar_to = { 88, 40, 176, 176 };

static int panels_below(void) { return bottom_there() && stage_number >= 0; }

static int is_part(const Part *p, u32 n, int column, int row, u32 name)
{
    return n == p->screen && column >= p->column && column < p->column + p->wide && row >= p->row && row < p->row + p->high && name >= p->first && name <= p->last;
}

static int goes_below(u32 n, int column, int row, u32 name)
{
    int i;

    for (i = 0; i < (int)SDL_arraysize(parts); i++)
        if (is_part(&parts[i], n, column, row, name))
            return 1;
    return 0;
}

/* Where the dot at a place of a screen made of cells comes from: as cells() in vdp2.frag */
static void find_cell(int x, int y, u32 n, u32 format, int two, Cell *c)
{
    const u32 pattern = REG(0x30 + n * 2), plane_size = REG(0x3A) >> (n * 2) & 3, map_high = REG(0x3C) >> (n * 4) & 7;
    const int one_word = pattern >> 15 & 1, side = two ? 32 : 64, shift = two ? 4 : 3;
    const int pages_x = plane_size & 1 ? 2 : 1, pages_y = plane_size & 2 ? 2 : 1;
    int plane_x, plane_y, page_x, page_y;
    u32 map, base, entry, page_bytes = (u32)(side * side * (one_word ? 2 : 4)), name;

    x &= pages_x * 1024 - 1;
    y &= pages_y * 1024 - 1;
    plane_x = x / (pages_x * 512);
    plane_y = y / (pages_y * 512);
    x -= plane_x * pages_x * 512;
    y -= plane_y * pages_y * 512;
    map = REG(0x40 + n * 4 + (u32)plane_y * 2) >> (plane_x * 8) & 63;
    page_x = x / 512;
    page_y = y / 512;
    x &= 511;
    y &= 511;
    base = ((map_high << 6 | map) & ~(u32)(pages_x * pages_y - 1)) * page_bytes + (u32)(page_y * pages_x + page_x) * page_bytes;
    entry = base + (u32)((y >> shift) * side + (x >> shift)) * (one_word ? 2 : 4);
    if (one_word) {
        const u32 e = vdp2_16(entry), extra = pattern & 31;
        c->front = pattern >> 9 & 1;
        c->special = pattern >> 8 & 1;
        c->palette = format == 0 ? e >> 12 | (pattern >> 5 & 7) << 4 : (e >> 12 & 7) << 4;
        c->flip_x = c->flip_y = 0;
        if (!(pattern & 0x4000)) {
            c->flip_y = e >> 11 & 1;
            c->flip_x = e >> 10 & 1;
            name = two ? (e & 0x3FF) << 2 | (extra & 3) | (extra >> 2 & 7) << 12 : (e & 0x3FF) | extra << 10;
        } else
            name = two ? (e & 0xFFF) << 2 | (extra & 3) | (extra >> 4 & 1) << 14 : (e & 0xFFF) | (extra >> 2 & 7) << 12;
    } else {
        const u32 e = vdp2_16(entry);
        name = vdp2_16(entry + 2) & 0x7FFF;
        c->palette = e & 127;
        c->flip_y = e >> 15 & 1;
        c->flip_x = e >> 14 & 1;
        c->front = e >> 13 & 1;
        c->special = e >> 12 & 1;
    }
    c->cell = name * 32;
}

static s32 fixed(u32 high, u32 low) { return ((s32)((high & 0x7FF) << 21) >> 21) * 256 + (s32)(low >> 8); }

/* The dots of a scroll screen, those with front in a panel of their own if that changes their priority */
static void make_panel(u32 n, int w, int h, int split)
{
    const u32 bitmap_size_bits[4] = { 512, 512, 1024, 1024 };
    const u32 character = n < 2 ? REG(0x28) >> (n * 8) & 255u : REG(0x2A) >> ((n - 2) * 4) & 15u;
    const u32 format = n < 2 ? character >> 4 & (n == 0 ? 7u : 3u) : character >> 1 & 1;
    const int flat = n < 2 && character & 2, two = character & 1, see_through = !(REG(0x20) >> (8 + n) & 1);
    const u32 how = REG(0xD0 + (n & 2)) >> ((n & 1) * 8) & 255u, lines = n < 2 ? REG(0x9A) >> (n * 8) & 255u : 0;
    const u32 a = n < 2 ? 0x70 + n * 16 : 0x90 + (n - 2) * 4, offset = (REG(0xE4) >> (n * 4) & 7u) << 8;
    const int choice = REG(0xEC) >> n & 1 ? REG(0xEE) >> (n * 2) & 3 : -1;
    const int ratio = REG(0x108 + (n & 2)) >> ((n & 1) * 8) & 31, mosaic = REG(0x22) >> n & 1;
    const int mosaic_x = mosaic ? (REG(0x22) >> 8 & 15) + 1 : 1, mosaic_y = mosaic ? (REG(0x22) >> 12) + 1 : 1;
    const s32 scroll_x = n < 2 ? fixed(REG(a), REG(a + 2)) : (REG(a) & 0x7FF) * 256, scroll_y = n < 2 ? fixed(REG(a + 4), REG(a + 6)) : (REG(a + 2) & 0x7FF) * 256;
    const s32 step_x = n < 2 ? (REG(a + 8) & 7) * 256 + (REG(a + 10) >> 8) : 256, step_y = n < 2 ? (REG(a + 12) & 7) * 256 + (REG(a + 14) >> 8) : 256;
    const u32 columns = ((REG(0x9C) & 7u) << 16 | REG(0x9E)) << 1;
    const int both = (REG(0x9A) & 0x101) == 0x101;
    const u32 cell_bytes = format == 0 ? 32 : format == 1 ? 64 : format < 4 ? 128 : 256;
    const u32 flat_from = (REG(0x3C) >> (n * 4) & 7u) << 17, flat_palette = REG(0x2C) >> (n * 8) & 255u;
    const int flat_wide = (int)bitmap_size_bits[character >> 2 & 3], flat_high = character >> 2 & 1 ? 512 : 256;
    static Uint32 table[2][2048];
    static Cell kept[64];                       /* the last row of characters */
    static const u8 nothing[32];
    const int skips = see_through && !mosaic && step_x == 256 && !(lines & 9), lower = n < 2 && !two && format < 2 && panels_below();
    int by[3], x, y, i;

    for (i = 0; i < 64; i++)
        kept[i].x = -1;

    for (i = 0; i <= split; i++) {
        Panel *p = &panels[n * 2 + (u32)i];
        if (p->w * p->h != w * h)
            p->dots = check(realloc(p->dots, (size_t)(w * h) * 4), "Not enough memory");
        p->w = w;
        p->h = h;
        p->any = 0;
        memset(p->used, 0, sizeof p->used);
        memset(p->dots, 0, (size_t)(w * h) * 4);
    }
    offset_of(n, by);
    if (format < 3)
        for (i = 0; i < 2048; i++) {            /* special or not */
            const int msb = colors[i] >> 31 && choice >= 2;
            table[0][i] = ready(colors[i], by, choice == 0 || msb, ratio);
            table[1][i] = ready(colors[i], by, choice == 0 || choice == 1 || msb, ratio);
        }
    for (y = 0; y < h; y++) {
        const int line = mosaic ? y / mosaic_y * mosaic_y : y;
        s32 qx = scroll_x, qy = line * step_y + scroll_y, by_x = step_x;
        int cell_x = -(1 << 30), cell_y = 0, any = 0;
        Cell c = { 0 };
        const u8 *dots = NULL;                  /* the cell's line */
        u32 number = 0;
        Uint32 *to[2];
        const Uint32 *of = table[0];

        for (i = 0; i <= split; i++)
            to[i] = panels[n * 2 + (u32)i].dots + y * w;
        if (split == 0)
            to[1] = to[0];
        if (lines & 14) {                       /* for each line its own scroll, height and width */
            const u32 every = 1u << (lines >> 4 & 3), words = (lines >> 1 & 1) + (lines >> 2 & 1) + (lines >> 3 & 1);
            u32 t = (((REG(0xA0 + n * 4) & 7u) << 16 | REG(0xA2 + n * 4)) << 1) + (u32)line / every * words * 4;
            if (lines & 2) {
                qx += fixed(vdp2_16(t), vdp2_16(t + 2));
                t += 4;
            }
            if (lines & 4) {
                qy = scroll_y + fixed(vdp2_16(t), vdp2_16(t + 2)) + (s32)((u32)line % every) * step_y;
                t += 4;
            }
            if (lines & 8)
                by_x = (vdp2_16(t) & 7) * 256 + (vdp2_16(t + 2) >> 8);
        }
        for (x = 0; x < w; x++) {
            const int col = mosaic ? x / mosaic_x * mosaic_x : x;
            int px = (qx + col * by_x) >> 8, py = qy;
            Uint32 color;
            u32 d;
            if (lines & 1) {                    /* for each column of cells its own height */
                const u32 t = columns + ((u32)col >> 3) * (both ? 8 : 4) + (both ? n * 4 : 0);
                py += fixed(vdp2_16(t), vdp2_16(t + 2));
            }
            py >>= 8;
            if (how & 0x2A && hidden(how, x, y))
                continue;
            if (flat) {
                const u32 index = (u32)((py & (flat_high - 1)) * flat_wide + (px & (flat_wide - 1)));
                of = table[flat_palette >> 4 & 1];
                c.special = (int)(flat_palette >> 4 & 1);
                if (format == 0) {
                    d = vdp2_8(flat_from + (index >> 1)) >> (index & 1 ? 0 : 4) & 15u;
                    number = ((flat_palette & 7) << 8) + offset;
                } else if (format == 1) {
                    d = vdp2_8(flat_from + index);
                    number = ((flat_palette & 7) << 8) + offset;
                } else if (format == 2) {
                    d = vdp2_16(flat_from + index * 2) & 0x7FF;
                    number = offset;
                } else if (format == 3)
                    d = vdp2_16(flat_from + index * 2);
                else
                    d = vdp2_32(flat_from + index * 4);
            } else {
                int in;
                if (px >> 3 != cell_x || py != cell_y || !dots) {
                    int in_x, in_y;
                    Cell *k = &kept[px >> 3 & 63];
                    cell_x = px >> 3;
                    cell_y = py;
                    if (k->x != cell_x || k->y != py >> 3) {
                        find_cell(px, py, n, format, two, k);
                        k->x = cell_x;
                        k->y = py >> 3;
                        k->below = lower && goes_below(n, cell_x & 63, py >> 3 & 63, k->cell / 32 & 0xFFF);
                    }
                    c = *k;
                    in_x = px >> 3 & 1;
                    in_y = two ? py & 15 : py & 7;
                    if (c.flip_y)
                        in_y = (two ? 15 : 7) - in_y;
                    if (two)
                        c.cell += (u32)((in_y >> 3) * 2 + (in_x ^ c.flip_x)) * cell_bytes;
                    dots = c.below ? nothing : at(SCREENS + ((c.cell + (u32)(in_y & 7) * cell_bytes / 8) & (VRAM - 1)));
                    of = table[c.special];
                    number = (format == 0 ? c.palette << 4 : format == 1 ? (c.palette & 0x70) << 4 : 0) + offset;
                }
                in = c.flip_x ? 7 - (px & 7) : px & 7;
                if (skips && format < 2) {      /* nothing in the rest of its line */
                    static const u8 none[8];
                    if (!memcmp(dots, none, format ? 8 : 4)) {
                        x += 7 - (px & 7);
                        continue;
                    }
                }
                switch (format) {
                case 0: d = dots[in >> 1] >> (in & 1 ? 0 : 4) & 15u; break;
                case 1: d = dots[in]; break;
                case 2: d = (u32)(dots[in * 2] << 8 | dots[in * 2 + 1]) & 0x7FF; break;
                case 3: d = (u32)(dots[in * 2] << 8 | dots[in * 2 + 1]); break;
                default: d = (u32)dots[in * 4] << 24 | (u32)dots[in * 4 + 1] << 16 | (u32)dots[in * 4 + 2] << 8 | dots[in * 4 + 3];
                }
            }
            if (format < 3) {
                if (!d && see_through)
                    continue;
                color = of[(number + d) & 2047];
            } else {
                if (see_through && !(d & (format == 3 ? 0x8000u : 0x80000000u)))
                    continue;
                color = ready(format == 3 ? rgb555(d) : d & 0xFFFFFF, by, choice == 0 || (choice == 1 && c.special) || choice >= 2, ratio);
            }
            i = split && c.front && !flat;
            to[i][x] = color;
            any |= 1 << i;
            panels[n * 2 + (u32)i].used[y >> 4] |= 1ull << (x >> 4);
        }
        panels[n * 2].any |= any & 1;
        if (split)
            panels[n * 2 + 1].any |= any >> 1;
    }
    for (i = 0; i <= split; i++) {
        Panel *p = &panels[n * 2 + (u32)i];
        const size_t size = (size_t)(w * h) * 4;
        if (!p->any || (p->sent_w == w && p->sent_h == h && !memcmp(p->sent, p->dots, size)))
            continue;
        if (p->sent_w != w || p->sent_h != h) {
            int k;
            if (p->sent_w)
                glDeleteTextures(3, p->texture);
            for (k = 0; k < 3; k++)
                p->texture[k] = texture(GL_RGBA8, w, h, GL_NEAREST);
            p->sent = check(realloc(p->sent, size), "Not enough memory");
            p->sent_w = w;
            p->sent_h = h;
        }
        memcpy(p->sent, p->dots, size);
        p->now = (p->now + 1) % 3;
        send(p->texture[p->now], 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, p->dots);
    }
}

static int priority_of(u32 n)                   /* 4: the turning screen */
{
    return n == 4 ? REG(0xFC) & 7 : REG(0xF8 + (n & 2)) >> ((n & 1) * 8) & 7;
}

/* The blocks of all panels where something is: rows of them side by side are one */
static void send_blocks(void)
{
    enum { MOST = 8 * 32 * 22 };
    static float all[MOST][4][2];
    int count = 0, i, y;

    for (i = 0; i < 8; i++) {
        Panel *p = &panels[i];
        p->first_block = count;
        for (y = 0; p->any && y * 16 < p->h; y++) {
            int x = 0;
            while (p->used[y] >> x) {
                float (*to)[2] = all[count];
                int end;
                while (!(p->used[y] >> x & 1))
                    x++;
                for (end = x; end < 63 && p->used[y] >> end & 1; end++)
                    ;
                to[0][0] = to[3][0] = (float)(x * 16) / (float)p->w;
                to[1][0] = to[2][0] = (float)SDL_min(end * 16, p->w) / (float)p->w;
                to[0][1] = to[1][1] = (float)(y * 16) / (float)p->h;
                to[2][1] = to[3][1] = (float)SDL_min(y * 16 + 16, p->h) / (float)p->h;
                count++;
                x = end;
            }
        }
        p->block_count = count - p->first_block;
    }
    glBindVertexArray(blocks_array);
    glBindBuffer(GL_ARRAY_BUFFER, blocks_buffer);
    glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)((size_t)count * sizeof all[0]), all, GL_STREAM_DRAW);
    need_quads(count);
}

static void make_panels(void)
{
    int w, h;
    u32 n;

    vdp2_size(&w, &h);
    for (n = 0; n < 4; n++)
        if (REG(0x20) >> n & 1 && (priority_of(n) || REG(0xEA) >> (n * 2) & 3))
            make_panel(n, w, h, (REG(0xEA) >> (n * 2) & 3) != 0);
        else
            panels[n * 2].any = panels[n * 2 + 1].any = 0;
    send_blocks();
    if (REG(0xEC) & 0x200)
        left_out(0, "a ratio by the second screen");
    if (REG(0xEC) & 0x400)
        left_out(1, "a color of three screens");
    if (REG(0x20) & 16 && REG(0x22) & 16)
        left_out(2, "the turning screen's mosaic");
}

static int need_mask(void)
{
    return ((REG(0xD4) >> 8 & 0x2A) != 0) | ((REG(0xD4) & 0x2A) != 0) << 1 | ((REG(0xB0) & 3) == 3) << 2;
}

/* Where windows hide VDP1's picture (1) or the turning screen (2), or choose its parameters (4) */
static void send_mask(int needed)
{
    static Uint8 dots[704 * 512];
    static int had_w, had_h;
    int w, h, x, y;

    vdp2_size(&w, &h);
    for (y = 0; y < h; y++)
        for (x = 0; x < w; x++) {
            int m = 0;
            if (needed & 1 && hidden(REG(0xD4) >> 8, x, y))
                m |= 1;
            if (needed & 2 && hidden(REG(0xD4) & 255, x, y))
                m |= 2;
            if (needed & 4) {
                const int b = REG(0xD6) >> 1 & 1;
                if (in_window(0, x, y) != (REG(0xD6) & 1) ? 0 : b)
                    m |= 4;
            }
            dots[y * w + x] = (Uint8)m;
        }
    if (had_w != w || had_h != h) {
        if (mask_texture)
            glDeleteTextures(1, &mask_texture);
        mask_texture = texture(GL_R8, w, h, GL_NEAREST);
        had_w = w;
        had_h = h;
    }
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    send(mask_texture, 0, w, h, GL_RED, GL_UNSIGNED_BYTE, dots);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
}

static void wide_triangle(void) { glDrawArrays(GL_TRIANGLES, 0, 3); }

static void added_by(GLint at, u32 bit)
{
    int by[3];

    offset_of(bit, by);
    glUniform3f(at, (float)by[0] / 255, (float)by[1] / 255, (float)by[2] / 255);
}

/* What a dot of VDP1's is multiplied with, and how much of what is behind it hides, for each code */
static void send_kinds(GLint at_kinds, GLint at_added)
{
    float kinds[11][4] = { { 0 } };
    const int sum = REG(0xEC) & 0x100;
    int i;

    for (i = 0; i < 8; i++) {
        const float left = 1 - (float)(REG(0x100 + (i & 6)) >> ((i & 1) * 8) & 31) / 32;
        kinds[i][0] = sum ? 1 : left;
        kinds[i][3] = sum ? 0 : left;
    }
    kinds[8][0] = kinds[8][3] = 1;
    kinds[9][0] = 0;
    kinds[9][3] = 0.5f;
    kinds[10][0] = kinds[10][3] = 0.5f;
    glUniform4fv(at_kinds, 11, kinds[0]);
    added_by(at_added, 6);
}

static void draw_sprites(int from, int to, int masked)
{
    glUseProgram(sprites_with.p);
    send_kinds(sprites_with.kinds, sprites_with.added);
    glUniform3i(sprites_with.which, from, to, masked);
    use(2, shapes_texture);
    {                                           /* only where some can be */
        static float all[TILES_X * TILES_Y][4][2];
        int count = 0, level, x, y, end, those = 0;
        for (level = from; level <= to; level++)
            those |= 1 << level;
        for (y = 0; y < TILES_Y; y++)
            for (x = 0; x < TILES_X; x = end) {
                float (*at_corner)[2] = all[count];
                end = x + 1;
                if (!(tiles[y][x] & those))
                    continue;
                while (end < TILES_X && tiles[y][end] & those)
                    end++;
                at_corner[0][0] = at_corner[3][0] = (float)x / TILES_X;
                at_corner[1][0] = at_corner[2][0] = (float)end / TILES_X;
                at_corner[0][1] = at_corner[1][1] = (float)y / TILES_Y;
                at_corner[2][1] = at_corner[3][1] = (float)(y + 1) / TILES_Y;
                count++;
            }
        glBindVertexArray(tiles_array);
        glBindBuffer(GL_ARRAY_BUFFER, tiles_buffer);
        glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)((size_t)count * sizeof all[0]), all, GL_STREAM_DRAW);
        need_quads(count);
        glDrawElements(GL_TRIANGLES, count * 6, GL_UNSIGNED_INT, NULL);
        glBindVertexArray(nothing_array);
    }
}

/* The places of the turning screen for a place p on the screen are lines * (p, 1): as turned() in vdp2.frag */
static int lines_of(const float t[NUMBERS], int number, float lines[9], float scale[4], Uint32 table[4])
{
    const u32 k = REG(0xB4) >> (number * 8) & 255u;
    const int uses = k & 1;
    const float a = t[7], b = t[8], c = t[9], d = t[10], e = t[11], f = t[12];
    const float x = t[0] - t[13], y = t[1] - t[14], z = t[2] - t[15];
    const float back_x = t[13] - t[16], back_y = t[14] - t[17], back_z = t[15] - t[18];
    int i;

    if (t[26] != 0) {
        for (i = 0; i < 9; i++)                 /* rows here, columns there */
            lines[i % 3 * 3 + i / 3] = t[i];
        return 0;
    }
    lines[0] = a * t[5] + b * t[6];
    lines[3] = a * t[3] + b * t[4];
    lines[6] = a * x + b * y + c * z;
    lines[1] = d * t[5] + e * t[6];
    lines[4] = d * t[3] + e * t[4];
    lines[7] = d * x + e * y + f * z;
    lines[2] = t[25];
    lines[5] = t[24];
    lines[8] = t[23];
    scale[0] = t[21];
    scale[1] = t[22];
    scale[2] = a * back_x + b * back_y + c * back_z + t[16] + t[19];
    scale[3] = d * back_x + e * back_y + f * back_z + t[17] + t[20];
    table[0] = (Uint32)uses;
    table[1] = k >> 1 & 1;
    table[2] = (REG(0xB6) >> (number * 8) & 7u) * (table[1] ? 0x20000u : 0x40000u);
    table[3] = k >> 2 & 3;
    if (REG(0x0E) & 0x8000 && uses)
        left_out(3, "a table of coefficients among the colors");
    return uses;
}

/* The characters of a turning screen, each as one word for the shader: its name, from bit 15 the palette, from 22 the flips, whether it is
 * in front, its special bit. It returns the first row they have in the map's texture: as cells() in vdp2.frag */
static int find_map(int n)
{
    enum { WIDE = 1024 };                       /* two pages of cells in four planes */
    static Uint32 *maps[2], *sent[2];
    static u16 was[2][12];
    const u32 character = REG(0x2A) >> 8, pattern = REG(0x38), planes = REG(0x3A) >> (8 + n * 4), map_high = REG(0x3E) >> (n * 4) & 7u;
    const int two = character & 1, side = two ? 32 : 64, one_word = pattern >> 15 & 1, format = character >> 4 & 7;
    const int pages_x = planes & 1 ? 2 : 1, pages_y = planes & 2 ? 2 : 1, wide = pages_x * 4 * side, high = pages_y * 4 * side;
    const u32 page_bytes = (u32)(side * side * (one_word ? 2 : 4)), extra = pattern & 31;
    u16 now[12];
    int x, y, first = -1, i;

    for (i = 0; i < 8; i++)
        now[i] = REG(0x50 + n * 16 + i * 2);
    now[8] = (u16)character;
    now[9] = (u16)pattern;
    now[10] = REG(0x3A);
    now[11] = REG(0x3E);
    if (maps[n] && !(changed_map >> n & 1) && !memcmp(now, was[n], sizeof now))
        return n * WIDE;
    changed_map &= ~(1 << n);
    memcpy(was[n], now, sizeof now);
    if (!maps[n]) {
        maps[n] = check(calloc(WIDE * WIDE, 4), "Not enough memory");
        sent[n] = check(calloc(WIDE * WIDE, 4), "Not enough memory");
    }
    for (y = 0; y <= high; y++) {
        Uint32 *to = maps[n] + y * WIDE;
        int differs = 0;
        for (x = 0; y < high && x < wide; x += side) {
            const int page_x = x / side, page_y = y / side, plane = page_y / pages_y * 4 + page_x / pages_x;
            const u32 map = REG(0x50 + n * 16 + (plane & ~1)) >> ((plane & 1) * 8) & 63u;
            const u32 base = ((map_high << 6 | map) & ~(u32)(pages_x * pages_y - 1)) * page_bytes +
                             (u32)((page_y % pages_y) * pages_x + page_x % pages_x) * page_bytes + (u32)(y % side * side) * (one_word ? 2 : 4);
            for (i = 0; i < side; i++) {
                u32 name, palette, flips = 0, front, special;
                if (one_word) {
                    const u32 e = vdp2_16(base + (u32)i * 2);
                    front = pattern >> 9 & 1;
                    special = pattern >> 8 & 1;
                    palette = format == 0 ? e >> 12 | (pattern >> 5 & 7) << 4 : (e >> 12 & 7) << 4;
                    if (!(pattern & 0x4000)) {
                        flips = e >> 10 & 3;
                        name = two ? (e & 0x3FF) << 2 | (extra & 3) | (extra >> 2 & 7) << 12 : (e & 0x3FF) | extra << 10;
                    } else
                        name = two ? (e & 0xFFF) << 2 | (extra & 3) | (extra >> 4 & 1) << 14 : (e & 0xFFF) | (extra >> 2 & 7) << 12;
                } else {
                    const u32 e = vdp2_16(base + (u32)i * 4);
                    name = vdp2_16(base + (u32)i * 4 + 2) & 0x7FFF;
                    palette = e & 127;
                    flips = e >> 14 & 3;
                    front = e >> 13 & 1;
                    special = e >> 12 & 1;
                }
                to[x + i] = name | palette << 15 | flips << 22 | front << 24 | special << 25;
            }
        }
        if (y < high && memcmp(to, sent[n] + y * WIDE, (size_t)wide * 4)) {
            memcpy(sent[n] + y * WIDE, to, (size_t)wide * 4);
            differs = 1;
        }
        if (differs && first < 0)
            first = y;
        else if (!differs && first >= 0) {
            glPixelStorei(GL_UNPACK_ROW_LENGTH, WIDE);
            if (!map_texture)
                map_texture = texture(GL_R32UI, WIDE, WIDE * 2, GL_NEAREST);
            send(map_texture, n * WIDE + first, wide, y - first, GL_RED_INTEGER, GL_UNSIGNED_INT, sent[n] + first * WIDE);
            glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
            first = -1;
        }
    }
    return n * WIDE;
}

/* which: 1: the dots without the pattern's bit, 2: those with, 3: all. With VDP1's dots from and to a priority over it */
static void draw_ground(int which, int masked, int from, int to)
{
    Turning two[2];
    float lines[2][9], scale[2][4] = { { 0 } }, middle[2] = { (float)screen_width / 2, (float)screen_height / 2 };
    Uint32 table[2][4] = { { 0 } };
    const u32 character = REG(0x2A) >> 8;
    const int choice = REG(0xEC) & 16 ? REG(0xEE) >> 8 & 3 : -1, ratio = REG(0x10C) & 31, sum = REG(0xEC) & 0x100;
    const int flat = character >> 1 & 1, two_cells = character & 1, parameters = REG(0xB0) & 3;
    const int format = SDL_min((int)(character >> 4 & 7), 4);
    int uses, w, h, i, n, whole[2][4], most[2][2];
    Uint32 base[2] = { 0 };
    const Ground *g;

    turning_screens(two, part);
    uses = lines_of(two[0].at, 0, lines[0], scale[0], table[0]) && parameters != 1;
    if (parameters)
        uses |= lines_of(two[1].at, 1, lines[1], scale[1], table[1]);
    else
        memset(lines[1], 0, sizeof lines[1]);
    uses |= parameters == 3;
    if (!uses)                                  /* all of it is settled here then */
        for (n = 0; n < 2; n++)
            if (two[n].at[26] == 0)
                for (i = 0; i < 3; i++) {
                    lines[n][i * 3] = lines[n][i * 3] * scale[n][0] + (i == 2 ? scale[n][2] : 0);
                    lines[n][i * 3 + 1] = lines[n][i * 3 + 1] * scale[n][1] + (i == 2 ? scale[n][3] : 0);
                }
    for (n = 0; n < 2; n++) {
        const u32 planes = REG(0x3A) >> (8 + n * 4), over = planes >> 2 & 3, map_high = REG(0x3E) >> (n * 4) & 7u;
        const int pages_x = planes & 1 ? 2 : 1, pages_y = planes & 2 ? 2 : 1;
        if (flat) {
            whole[n][0] = 511;
            whole[n][1] = character & 4 ? 511 : 255;
            base[n] = (Uint32)map_high << 17;
        } else {
            whole[n][0] = pages_x * 2048 - 1;
            whole[n][1] = pages_y * 2048 - 1;
        }
        whole[n][2] = over >= (flat ? 1u : 2u);
        whole[n][3] = flat ? 0 : find_map(n);
        most[n][0] = !flat && over == 3 ? 512 : whole[n][0] + 1;
        most[n][1] = !flat && over == 3 ? 512 : whole[n][1] + 1;
    }
    g = ground_with(format | (flat ? BITMAP : (two_cells ? TWO : 0)) | (uses ? TABLE : 0) | (masked ? MASKED : 0) |
                    (two[0].at[26] != 0 ? DIVIDED : 0) | (whole[0][2] || whole[1][2] ? OVER : 0) | (to ? OVER_IT : 0) | (which != 3 ? SPLIT : 0) | parameters << 12);
    glUseProgram(g->p);
    vdp2_size(&w, &h);
    glUniform4f(g->screen, (float)w, (float)h, zoomed_out(), 0);
    glUniform2fv(g->middle, 1, middle);
    glUniformMatrix3fv(g->lines, 2, GL_FALSE, lines[0]);
    glUniform4i(g->how, parameters, (two[0].at[26] != 0) | (masked ? 2 : 0), !(REG(0x20) & 0x1000), 0);
    glUniform1uiv(g->base, 2, base);
    glUniform4iv(g->whole, 2, whole[0]);
    glUniform2iv(g->most, 2, most[0]);
    glUniform3ui(g->numbers, flat ? (REG(0x2E) & 7u) << 4 | (REG(0x2E) & 16u) << 4 : 0, (REG(0xE6) & 7u) << 8, (Uint32)which);
    glUniform4f(g->mixed, sum ? 1 : 1 - (float)ratio / 32, 0, 0, sum ? 0 : 1 - (float)ratio / 32);
    glUniform1i(g->choice, choice < 0 ? 0 : choice == 0 ? 1 : choice == 1 ? 2 : 3);
    added_by(g->added, 4);
    if (uses) {
        glUniform4uiv(g->table, 2, table[0]);
        glUniform4fv(g->scale, 2, scale[0]);
    }
    glUniform2i(g->which, from, to);
    if (to)
        send_kinds(g->kinds, g->drawn_added);
    use(2, shapes_texture);
    use(4, map_texture);
    use(0, screen_words);
    use(1, color_texture);
    wide_triangle();
}

/* Behind all of it: a color for the screen or for each line */
static void draw_back(void)
{
    u32 t = ((REG(0xAC) & 7u) << 16 | REG(0xAE)) << 1;
    int by[3], w, h, y;

    offset_of(5, by);
    vdp2_size(&w, &h);
    if (REG(0xAC) & 0x8000)
        glEnable(GL_SCISSOR_TEST);
    for (y = 0; y < (REG(0xAC) & 0x8000 ? h : 1); y++) {
        const Uint32 c = ready(rgb555(vdp2_16(t + (u32)y * 2)), by, 0, 0);
        if (REG(0xAC) & 0x8000) {
            static Uint32 last;
            static int from;
            if (!y)
                last = c, from = 0;
            if (c == last && y < h - 1)
                continue;
            glClearColor((float)(last & 255) / 255, (float)(last >> 8 & 255) / 255, (float)(last >> 16 & 255) / 255, 1);
            glScissor(place.x, place.y + height - y * height / h - (c == last ? height / h + 1 : 0), width, (y - from) * height / h + height / h + 1);
            glClear(GL_COLOR_BUFFER_BIT);
            if (c != last && y == h - 1) {
                glClearColor((float)(c & 255) / 255, (float)(c >> 8 & 255) / 255, (float)(c >> 16 & 255) / 255, 1);
                glScissor(place.x, place.y, width, height / h + 1);
                glClear(GL_COLOR_BUFFER_BIT);
            }
            last = c;
            from = y;
        } else {
            glClearColor((float)(c & 255) / 255, (float)(c >> 8 & 255) / 255, (float)(c >> 16 & 255) / 255, 1);
            glClear(GL_COLOR_BUFFER_BIT);
        }
    }
    glDisable(GL_SCISSOR_TEST);
}

static void draw_blocks(const Panel *p)
{
    use(2, p->texture[p->now]);
    glBindVertexArray(blocks_array);
    glDrawElements(GL_TRIANGLES, p->block_count * 6, GL_UNSIGNED_INT, (const void *)((size_t)p->first_block * 6 * sizeof(Uint32)));
    glBindVertexArray(nothing_array);
}

static void draw_screens(void)
{
    enum { SPRITES = 5 };
    static const signed char order[5] = { 3, 2, 1, 0, 4 };      /* of the same priority, from the back */
    struct { int what, which, from, to; } steps[24];
    const int needed = need_mask();
    int level, i, count = 0;

    if (!(REG(0) & 0x8000)) {
        glClearColor(0, 0, 0, 1);
        glClear(GL_COLOR_BUFFER_BIT);
        return;
    }
    for (level = 1; level < 8; level++) {
        for (i = 0; i < 5; i++) {
            const u32 n = (u32)order[i];
            const int own = priority_of(n), split = (REG(0xEA) >> (n * 2) & 3) != 0;
            const int which = !split ? (own == level) * 3 : (own & 6) == (level & 6) ? 1 << (level & 1) : 0;
            if (!(REG(0x20) >> n & 1) || !which || (n < 4 && !panels[n * 2 + (which == 2)].any))
                continue;
            steps[count].what = (int)n;
            steps[count].which = which;
            steps[count].from = steps[count].to = 0;
            count++;
        }
        if (sprite_levels >> level & 1 && vertex_count) {
            if (count && steps[count - 1].what == SPRITES)
                steps[count - 1].to = level;
            else if (count && steps[count - 1].what == 4 && !needed) {      /* the ground's shader draws them as well */
                steps[count - 1].from = steps[count - 1].from ? steps[count - 1].from : level;
                steps[count - 1].to = level;
            } else {
                steps[count].what = SPRITES;
                steps[count].from = steps[count].to = level;
                count++;
            }
        }
    }
    draw_back();
    time_step(T_BACK);
    if (needed)
        send_mask(needed);
    glBindVertexArray(nothing_array);
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    for (i = 0; i < count; i++) {
        const int n = steps[i].what;
        if (needed)
            use(3, mask_texture);
        if (n == SPRITES) {
            draw_sprites(steps[i].from, steps[i].to, needed & 1);
            time_step(T_SPRITES);
        } else if (n == 4) {
            draw_ground(steps[i].which, needed & 2, steps[i].from, steps[i].to);
            time_step(T_GROUND);
        } else {
            const Panel *p = &panels[n * 2 + (steps[i].which == 2)];
            if (i && steps[i - 1].to && !needed && REG(0xEC) >> n & 1 && !(REG(0xEC) & 0x100)) {
                glUseProgram(over_with.p);
                added_by(over_with.added, 6);
                glUniform2i(over_with.which, steps[i - 1].from, steps[i - 1].to);
                use(3, shapes_texture);
            } else
                glUseProgram(blocks_with);
            draw_blocks(p);
            time_step(T_PANEL);
        }
    }
    glDisable(GL_BLEND);
}

static void frame_for(GLuint *frame, GLuint *t, GLuint *depth);
/* ---- the second screen ---- */

/* A part of the panels, from the characters themselves: also while the screens show something else */
static void put_part(const Part *p, Uint32 *to)
{
    const u32 n = p->screen, format = REG(0x28) >> (n * 8 + 4) & (n ? 3u : 7u), offset = (REG(0xE4) >> (n * 4) & 7u) << 8;
    const int choice = REG(0xEC) >> n & 1 ? REG(0xEE) >> (n * 2) & 3 : -1, ratio = REG(0x108) >> (n * 8) & 31;
    int by[3], column, row, x, y;

    offset_of(n, by);
    for (row = 0; row < p->high; row++)
        for (column = 0; column < p->wide; column++) {
            Cell c;
            u32 number;
            const u8 *dots;
            find_cell((p->column + column) * 8, (p->row + row) * 8, n, format, 0, &c);
            if (!is_part(p, n, p->column + column, p->row + row, c.cell / 32 & 0xFFF))
                continue;
            dots = at(SCREENS + (c.cell & (VRAM - 1)));
            number = (format ? (c.palette & 0x70) << 4 : c.palette << 4) + offset;
            for (y = 0; y < 8; y++)
                for (x = 0; x < 8; x++) {
                    const int in = (c.flip_y ? 7 - y : y) * 8 + (c.flip_x ? 7 - x : x);
                    const u32 d = format ? dots[in] : dots[in >> 1] >> (in & 1 ? 0 : 4) & 15u;
                    Uint32 color, *dot = &to[(p->y + row * 8 + y) * LOWER_WIDE + p->x + column * 8 + x];
                    if (!d)
                        continue;
                    color = colors[(number + d) & 2047];        /* as make_panel() has it */
                    color = ready(color, by, choice == 0 || (choice == 1 && c.special) || (choice >= 2 && color >> 31), ratio);
                    if (color >> 24 == 255 || !*dot)            /* the time lies on something see-through, but nothing see-through on another */
                        *dot = color;
                }
        }
}

/* The color behind the radar: 0: it isn't there */
static Uint32 radar_color(void)
{
    const Part *p = &parts[SDL_arraysize(parts) - 1];
    static Uint32 dots[8 * LOWER_WIDE];
    Part one = *p;

    one.wide = one.high = 1;
    one.x = one.y = 0;
    dots[0] = 0;
    put_part(&one, dots);
    return dots[0];
}

/* The part of the sky that is shown below: what is above the clouds, down to these rows. In space: down to the middle of the galaxy */
static const int sky_ends[7] = { 752, 816, 688, 256, 512, 432, 512 };

/* The numbers of the colors of the sky's upper rows: the second turning screen's, whose planes are all the same. 0: it can't be told, 2: they are new */
static int find_sky(GLuint *to, int rows)
{
    static u16 numbers[1024][1024];
    static int had_rows;
    const u32 character = REG(0x2A) >> 8, pattern = REG(0x38), planes = REG(0x3A) >> 12 & 3, map_high = REG(0x3E) >> 4 & 7u, extra = pattern & 31;
    const int pages_x = planes & 1 ? 2 : 1, pages_y = planes & 2 ? 2 : 1;
    const u32 page = 2048, base = ((map_high << 6 | (REG(0x60) & 63u)) & ~(u32)(pages_x * pages_y - 1)) * page, wide = character & 0x10;
    int x, y;

    if ((character & 0x63) != 0x01 || (pattern & 0xC000) != 0x8000)     /* characters of two by two cells, 16 or 256 colors, one word */
        return 0;
    if (!sky_changed && rows == had_rows)
        return 1;
    sky_changed = 0;
    memset(sky_uses, 0, sizeof sky_uses);
    memset(sky_colors, 0, sizeof sky_colors);
    for (y = 0; y < rows; y++) {
        const int line = y & (pages_y * 512 - 1);
        for (x = 0; x < 1024; x += 16) {
            const u32 place = base + (u32)(line / 512 * pages_x + x / 512 % pages_x) * page + (u32)((line & 511) / 16 * 32 + (x & 511) / 16) * 2;
            const u32 e = vdp2_16(place), name = ((e & 0x3FF) << 2 | (extra & 3) | (extra >> 2 & 7) << 12) * 32;
            const u32 color = (wide ? (e >> 12 & 7) << 8 : (e >> 12 | (pattern >> 5 & 7) << 4) << 4) + ((REG(0xE6) & 7u) << 8);
            const int in_y = e & 0x800 ? 15 - (line & 15) : line & 15;
            int i;
            sky_uses[(place & (VRAM - 1)) / 1024] = 1;
            sky_uses[(name & (VRAM - 1)) / 1024] = 1;
            sky_uses[((name + (wide ? 255 : 127)) & (VRAM - 1)) / 1024] = 1;
            for (i = 0; i < 16; i++) {
                const int in_x = e & 0x400 ? 15 - i : i;
                const u32 cell = (u32)((in_y >> 3) * 2 + (in_x >> 3)), dot = (u32)((in_y & 7) * 8 + (in_x & 7));
                numbers[y][x + i] = (u16)(color + (wide ? vdp2_8(name + cell * 64 + dot) : vdp2_8(name + cell * 32 + dot / 2) >> (dot & 1 ? 0 : 4) & 15u));
                sky_colors[numbers[y][x + i] & 2047] = 1;
            }
        }
    }
    if (!*to)
        *to = texture(GL_R16UI, 1024, 1024, GL_NEAREST);
    send(*to, 0, 1024, rows, GL_RED_INTEGER, GL_UNSIGNED_SHORT, numbers);
    had_rows = rows;
    return 2;
}

/* The sky's column in the middle of the top screen */
static float sky_column(void)
{
    Turning two[2];
    float lines[9], scale[4] = { 0 };
    Uint32 table[4];

    turning_screens(two, 1);
    if (two[1].at[26] != 0)
        return 0;
    lines_of(two[1].at, 1, lines, scale, table);
    return (lines[0] * (float)(screen_width / 2) + lines[3] * (float)(screen_height / 2) + lines[6]) * scale[0] + scale[2];
}

/* The sky as large as it is shown, drawn when it or its colors are new: so many of the second screen's columns all around */
static int draw_sky(int w, int h, GLuint *to)
{
    static GLuint words, frame;
    static int had_wide;
    static Uint32 had[2048];
    const int rows = sky_ends[SDL_clamp(stage_number, 0, 6)], state = find_sky(&words, rows);
    const int wide = (int)(1024.0f * (float)(w * LOWER_HIGH) / (float)(LOWER_WIDE * rows) + 0.5f);     /* it keeps its shape */
    int i, changed = state == 2 || wide != had_wide;

    if (!state)
        return 0;
    for (i = 0; i < 2048; i++)
        if (sky_colors[i] && had[i] != colors[i]) {
            had[i] = colors[i];
            changed = 1;
        }
    if (!changed)
        return wide;
    if (wide != had_wide) {
        const int had_width = width, had_height = height;
        if (frame) {
            glDeleteFramebuffers(1, &frame);
            glDeleteTextures(1, to);
            frame = *to = 0;
        }
        width = wide;
        height = h;
        frame_for(&frame, to, NULL);
        width = had_width;
        height = had_height;
        had_wide = wide;
    }
#ifdef PILOT
    SDL_Log("the sky below: made in frame %d, %d wide", frame_number(), wide);
#endif
    glBindFramebuffer(GL_FRAMEBUFFER, frame);
    glViewport(0, 0, wide, h);
    glClear(GL_COLOR_BUFFER_BIT);
    glUseProgram(sky_with.p);
    glUniform4f(sky_with.where, 0, 0, 1, 1);
    glUniform2f(sky_with.from, 1024, (float)rows);
    use(0, words);
    use(1, color_texture);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, NULL);
    return wide;
}

static Uint32 lower_dots[LOWER_WIDE * LOWER_HIGH];      /* the panels */
static struct {                                 /* the radar's own shapes */
    Vertex *vertices;
    Batch *batches;
    int vertex_count, vertex_room, batch_count, batch_room;
} lower_shapes;
static float lower_column;                      /* where the sky is */
static int lower_dark = 1;                      /* there are none, and the second screen is black */
static int lower_again;                         /* a save state was loaded: what is shown is of another moment. 1: lower_dots are right, 2: black is */

static void darken_below(void)
{
    int w, h;

    if (!lower_dark) {
        glBindFramebuffer(GL_FRAMEBUFFER, bottom_frame(&w, &h));
        glClearColor(0, 0, 0, 1);
        glClear(GL_COLOR_BUFFER_BIT);
        bottom_done();
    }
    lower_dark = 1;
    lower_again = 0;
}

/* The game's panels, once for each of its frames; between them, the picture stays */
static void draw_below(void)
{
    Uint32 *const dots = lower_dots;
    static GLuint texture_of[3], radar_frame, radar_texture, sky_texture;
    static int now, radar_wide, radar_high;
    const int characters = REG(0x28) & 0x303, words = (REG(0x30) & REG(0x32)) & 0xC000;
    const int talks = characters || words != 0xC000 || REG(0x74) & 0x700;      /* someone does: their places hold other things */
    int w, h, i, x, y, radar, sky, first;
    GLuint frame;

    if (!panels_below() || (talks && lower_again == 2)) {
        darken_below();
        return;
    }
#ifdef PILOT
    {
        static int talked;
        if (talks != talked)
            SDL_Log("the second screen %s from frame %d on", talks ? "stays as it is" : "goes on", frame_number());
        talked = talks;
    }
#endif
    if (talks && !lower_again)
        return;                                 /* what was there stays */
    lower_again = 0;
    if (!talks) {
        Uint32 back;
        memset(lower_dots, 0, sizeof lower_dots);
        for (i = 0; i < (int)SDL_arraysize(parts); i++)
            if (parts[i].x >= 0)
                put_part(&parts[i], dots);
        back = radar_color();
        if (back)
            for (y = 0; y < radar_to.h; y++)
                for (x = 0; x < radar_to.w; x++)
                    dots[(radar_to.y + y) * LOWER_WIDE + radar_to.x + x] = back;
    }
    if (!texture_of[0])
        for (i = 0; i < 3; i++)
            texture_of[i] = texture(GL_RGBA8, LOWER_WIDE, LOWER_HIGH, GL_NEAREST);
    now = (now + 1) % 3;                        /* the card may still read the last ones */
    send(texture_of[now], 0, LOWER_WIDE, LOWER_HIGH, GL_RGBA, GL_UNSIGNED_BYTE, dots);

    frame = bottom_frame(&w, &h);
    {                                           /* the radar's own shapes, as large as they are shown */
        Vertex *const had_vertices = vertices;
        Batch *const had_batches = batches;
        const int had[] = { vertex_count, vertex_room, batch_count, batch_room }, had_width = width, had_height = height;
        const float had_part = part;
        vertices = lower_shapes.vertices;
        batches = lower_shapes.batches;
        vertex_count = lower_shapes.vertex_count;
        vertex_room = lower_shapes.vertex_room;
        batch_count = lower_shapes.batch_count;
        batch_room = lower_shapes.batch_room;
        part = 1;
        if (!talks)
            make_vertices(1);
        radar = vertex_count;
        if (radar) {
            Uint32 mix;
            const Uint32 levels = find_levels(&mix);
            if (!radar_frame) {
                radar_wide = radar_to.w * w / LOWER_WIDE;
                radar_high = (radar_to.h * h + LOWER_HIGH / 2) / LOWER_HIGH;
                width = radar_wide;
                height = radar_high;
                frame_for(&radar_frame, &radar_texture, NULL);
            }
            width = screen_width * radar_wide / radar_from.w;
            height = screen_height * radar_high / radar_from.h;
            send_vertices();
            glBindFramebuffer(GL_FRAMEBUFFER, radar_frame);
            glClearColor(0, 0, 0, 0);
            glClear(GL_COLOR_BUFFER_BIT);
            glViewport(-radar_from.x * radar_wide / radar_from.w, -(screen_height - radar_from.y - radar_from.h) * radar_high / radar_from.h, width, height);
            draw_batches(levels, mix, 1);
            width = had_width;
            height = had_height;
        }
        lower_shapes.vertices = vertices;
        lower_shapes.batches = batches;
        lower_shapes.vertex_count = vertex_count;
        lower_shapes.vertex_room = vertex_room;
        lower_shapes.batch_count = batch_count;
        lower_shapes.batch_room = batch_room;
        vertices = had_vertices;
        batches = had_batches;
        vertex_count = had[0];
        vertex_room = had[1];
        batch_count = had[2];
        batch_room = had[3];
        part = had_part;
    }

    {
        static const float whole[4][2] = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 1 } };
        glBindVertexArray(tiles_array);
        glBindBuffer(GL_ARRAY_BUFFER, tiles_buffer);
        glBufferData(GL_ARRAY_BUFFER, sizeof whole, whole, GL_STREAM_DRAW);
        need_quads(1);
    }
    glClearColor(0, 0, 0, 1);
    sky = draw_sky(w, h, &sky_texture);
    glBindFramebuffer(GL_FRAMEBUFFER, frame);
    glViewport(0, 0, w, h);
    glClear(GL_COLOR_BUFFER_BIT);
    glUseProgram(lower_with.p);
    glUniform4f(lower_with.where, 0, 0, 1, 1);
    if (sky && !talks)
        lower_column = sky_column();
    first = sky ? (int)SDL_floorf(lower_column * (float)sky / 1024 + 0.5f) - w / 2 : 0;       /* it turns with the view */
    glUniform2i(lower_with.turned, sky ? (first % sky + sky) % sky : 0, sky);
    added_by(lower_with.added, 4);
    use(1, sky_texture);
    use(2, texture_of[now]);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, NULL);
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    if (radar) {
        glUseProgram(radar_with.p);
        send_kinds(radar_with.kinds, radar_with.added);
        glUniform3i(radar_with.which, 1, 7, 0);
        glUniform4f(radar_with.where, (float)radar_to.x / LOWER_WIDE, (float)radar_to.y / LOWER_HIGH, (float)radar_wide / (float)w, (float)radar_high / (float)h);
        use(2, radar_texture);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, NULL);
    }
    glDisable(GL_BLEND);
    glBindVertexArray(nothing_array);
    lower_dark = 0;
    bottom_done();
}

/* ---- the menu and the number of pictures ---- */

static void send_menu(SDL_Surface *s)
{
    if (!menu_texture)
        menu_texture = texture(GL_RGBA8, s->w, s->h, GL_NEAREST);
    glPixelStorei(GL_UNPACK_ROW_LENGTH, s->pitch / 4);
    send(menu_texture, 0, s->w, s->h, GL_RGBA, GL_UNSIGNED_BYTE, s->pixels);
    glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
}

static void draw_menu(void)
{
    const int w = SDL_min(width, height * 4 / 3), h = w * 3 / 4;
    const int x = place.x + (width - w) / (menu_shown() ? 2 : 1), y = place.y + (menu_shown() ? (height - h) / 2 : 0);

    menu_place((float)x, (float)y, (float)w / 320);
    glViewport(x, 2 * place.y + height - y - h, w, h);
    glBindVertexArray(nothing_array);
    glEnable(GL_BLEND);
    glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ZERO, GL_ONE);
    glUseProgram(panel_with);
    use(2, menu_texture);
    wide_triangle();
    glDisable(GL_BLEND);
}

static void count_picture(void)
{
    static Uint64 since;
    static int count, fps;
    const Uint64 now = SDL_GetTicks();

    count++;
    if (now - since >= 500) {
        fps = (int)(((Uint64)count * 1000 + (now - since) / 2) / (now - since));
        if (now - since > 2000)         /* it was off, or the game stood still */
            fps = 0;
        since = now;
        count = 0;
        send_menu(menu_fps(fps));
    } else if (!menu_texture)
        send_menu(menu_fps(fps));
}

/* ---- the picture ---- */

static void frame_for(GLuint *frame, GLuint *t, GLuint *depth)
{
    if (*t) {
        glDeleteTextures(1, t);
        glDeleteFramebuffers(1, frame);
    }
    *t = texture(GL_RGBA8, width, height, GL_NEAREST);
    glGenFramebuffers(1, frame);
    glBindFramebuffer(GL_FRAMEBUFFER, *frame);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, *t, 0);
    if (depth) {
        if (*depth)
            glDeleteRenderbuffers(1, depth);
        glGenRenderbuffers(1, depth);
        glBindRenderbuffer(GL_RENDERBUFFER, *depth);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width, height);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, *depth);
    }
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        fail("The graphics card can't draw a picture of %d x %d", width, height);
}

static void set_size(int w, int h)
{
    if (w == width && h == height)
        return;
    width = w;
    height = h;
    frame_for(&shapes_frame, &shapes_texture, &shapes_depth);
    if (output_texture || !window)
        frame_for(&output_frame, &output_texture, NULL);
}

float picture_shape(void) { return 4.0f / 3; }
float render_least(void) { return 1; }
int render_waits(void) { return 1; }
void render_stay(void) { }                      /* what is on the screen stays there */
void render_again(int on) { same = on; }
int render_start(void) { return 1; }

int render_init(SDL_Window *w, int without_x, int without_y)
{
    static const int usual_shapes[] = { 0, 4, 5, 6, 32, 36, 38, 64, 68, 70 };
    static const int usual_grounds[] = { 1, 4112, 5392, 8272, 9296, 9488 };
    int i;

    window = w;
    alone_width = without_x;
    alone_height = without_y;
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
    if (!w)
        w = SDL_CreateWindow("Bulk Slash", 64, 64, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    context = w ? SDL_GL_CreateContext(w) : NULL;
    if (!context)
        return 0;
    SDL_GL_SetSwapInterval(window ? 1 : 0);
    log_line("card: %s, %s", (const char *)glGetString(GL_RENDERER), (const char *)glGetString(GL_VERSION));
#ifdef PILOT
    printf("%s\nEXT %s\n", (const char *)glGetString(GL_RENDERER), (const char *)glGetString(GL_EXTENSIONS));
#endif
#define AT(of, name) of.name = glGetUniformLocation(of.p, #name)
    sprites_with.p = program("", blocks_vert, sprites_frag);
    AT(sprites_with, kinds); AT(sprites_with, added); AT(sprites_with, which);
    over_with.p = program("", blocks_vert, over_frag);
    blocks_with = program("", blocks_vert, panel_frag);
    AT(over_with, added); AT(over_with, which);
    look_with.p = program("", wide_vert, look_frag);
    AT(look_with, look); AT(look_with, lines);
    lower_with.p = program("", bottom_vert, lower_frag);
    AT(lower_with, where); AT(lower_with, turned); AT(lower_with, added);
    sky_with.p = program("", bottom_vert, sky_frag);
    AT(sky_with, where); AT(sky_with, from);
    radar_with.p = program("", bottom_vert, sprites_frag);
    AT(radar_with, where); AT(radar_with, kinds); AT(radar_with, added); AT(radar_with, which);
#undef AT
    panel_with = program("", wide_vert, panel_frag);
    can_fetch = SDL_GL_ExtensionSupported("GL_EXT_shader_framebuffer_fetch");
    /* Those that the game uses, so that it doesn't stop when it first needs one. The driver keeps them for the next time */
    for (i = 0; i < (int)SDL_arraysize(usual_shapes); i++)
        if (can_fetch || usual_shapes[i] < 64)
            shape_with(usual_shapes[i], 2 | 16);
    for (i = 0; i < (int)SDL_arraysize(usual_grounds); i++)
        ground_with(usual_grounds[i]);
    for (i = 0; i < 2; i++) {
        shadow_words[i] = check(calloc(1, VRAM), "Not enough memory");
        kept_raw[i] = check(calloc(1, VRAM), "Not enough memory");
    }
    shape_words = texture(GL_R16UI, 512, VRAM / 1024, GL_NEAREST);
    send(shape_words, 0, 512, VRAM / 1024, GL_RED_INTEGER, GL_UNSIGNED_SHORT, shadow_words[0]);
    screen_words = texture(GL_R16UI, 512, VRAM / 1024, GL_NEAREST);
    send(screen_words, 0, 512, VRAM / 1024, GL_RED_INTEGER, GL_UNSIGNED_SHORT, shadow_words[1]);
    color_texture = texture(GL_RGBA8, 2048, 1, GL_NEAREST);
    send(color_texture, 0, 2048, 1, GL_RGBA, GL_UNSIGNED_BYTE, colors);
    glGenVertexArrays(1, &nothing_array);
    glGenVertexArrays(1, &shapes_array);
    glGenBuffers(1, &vertex_buffer);
    glGenBuffers(1, &index_buffer);
    glBindVertexArray(shapes_array);
    glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, index_buffer);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)offsetof(Vertex, place));
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)offsetof(Vertex, texture));
    glVertexAttribPointer(2, 4, GL_UNSIGNED_BYTE, GL_FALSE, sizeof(Vertex), (void *)offsetof(Vertex, shade));
    glVertexAttribIPointer(3, 3, GL_UNSIGNED_INT, sizeof(Vertex), (void *)offsetof(Vertex, command));
    for (i = 0; i < 4; i++)
        glEnableVertexAttribArray((GLuint)i);
    glGenVertexArrays(1, &blocks_array);
    glGenBuffers(1, &blocks_buffer);
    glBindVertexArray(blocks_array);
    glBindBuffer(GL_ARRAY_BUFFER, blocks_buffer);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, index_buffer);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 8, NULL);
    glEnableVertexAttribArray(0);
    glGenVertexArrays(1, &tiles_array);
    glGenBuffers(1, &tiles_buffer);
    glBindVertexArray(tiles_array);
    glBindBuffer(GL_ARRAY_BUFFER, tiles_buffer);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, index_buffer);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 8, NULL);
    glEnableVertexAttribArray(0);
    bottom_begin(window);
    return 1;
}

static SDL_Rect picture_in(int w, int h);

void render_loading(float done)
{
    int w, h, size;

    SDL_GetWindowSizeInPixels(window, &w, &h);
    size = SDL_min(w / 4, h / 3);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glClearColor(8 / 255.0f, 16 / 255.0f, 48 / 255.0f, 1);
    glClear(GL_COLOR_BUFFER_BIT);
    send_menu(menu_loading(done));
    glViewport((w - size * 4) / 2, (h - size * 3) / 2, size * 4, size * 3);
    glBindVertexArray(nothing_array);
    glUseProgram(panel_with);
    use(2, menu_texture);
    wide_triangle();
    SDL_GL_SwapWindow(window);
}

/* One dot with each shader, as it is used: with and without mixing, in the frames where it draws */
void render_prepare(void)
{
    const GLuint others[] = { sprites_with.p, over_with.p, blocks_with, panel_with }, below[] = { lower_with.p, sky_with.p, radar_with.p, panel_with };
    const float nothing[8] = { 0 };
    const Vertex none[4] = { 0 };
    int i, k, w, h;

    SDL_GetWindowSizeInPixels(window, &w, &h);
    set_size(picture_in(w, h).w, picture_in(w, h).h);
    glBindVertexArray(shapes_array);
    glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof none, none, GL_STREAM_DRAW);
    need_quads(1);
    glBindVertexArray(blocks_array);
    glBindBuffer(GL_ARRAY_BUFFER, blocks_buffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof nothing, nothing, GL_STREAM_DRAW);
    glEnable(GL_SCISSOR_TEST);
    glScissor(0, 0, 1, 1);
    use(0, shape_words);
    use(1, color_texture);
    use(2, shapes_texture);
    use(3, shapes_texture);
    glBindFramebuffer(GL_FRAMEBUFFER, shapes_frame);
    glViewport(0, 0, width, height);
    glBindVertexArray(shapes_array);
    glEnable(GL_STENCIL_TEST);
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
    glBlendColor(0.5f, 0.5f, 0.5f, 0.5f);
    use(2, menu_texture);
    for (i = 0; i < shape_count; i++) {
        glUseProgram(shapes[i].p);
        for (k = 0; k < 3; k++) {               /* PLAIN, SHADOW, HALF: as in draw_batches() */
            k ? glEnable(GL_BLEND) : glDisable(GL_BLEND);
            if (k == 1)
                glBlendFuncSeparate(GL_ZERO, GL_CONSTANT_COLOR, GL_ZERO, GL_ONE);
            else
                glBlendFuncSeparate(GL_CONSTANT_COLOR, GL_CONSTANT_COLOR, GL_ONE, GL_ZERO);
            glStencilFunc(k ? GL_EQUAL : GL_ALWAYS, 1, 255);
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, NULL);
        }
    }
    glDisable(GL_STENCIL_TEST);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    glBindVertexArray(nothing_array);
    for (i = 0; i < ground_count; i++) {
        glUseProgram(grounds[i].p);
        wide_triangle();
    }
    glBindVertexArray(blocks_array);
    for (i = 0; i < (int)SDL_arraysize(others); i++) {
        glUseProgram(others[i]);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, NULL);
    }
    if (bottom_there()) {
        glBindFramebuffer(GL_FRAMEBUFFER, bottom_frame(&w, &h));
        for (k = 0; k < 2; k++) {
            k ? glEnable(GL_BLEND) : glDisable(GL_BLEND);
            for (i = 0; i < (int)SDL_arraysize(below); i++) {
                glUseProgram(below[i]);
                glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, NULL);
            }
        }
    }
    glDisable(GL_BLEND);
    glDisable(GL_SCISSOR_TEST);
    glFinish();
}

static void send_film(void)
{
    int w = 0, h = 0, changed = 0;
    const u32 *film = movie_picture(&w, &h, &changed);

    film_there = film != NULL;
    if (!film)
        return;
    if (w != film_wide || h != film_high || !film_texture) {
        if (film_texture)
            glDeleteTextures(1, &film_texture);
        film_texture = texture(GL_RGBA8, w, h, settings.smooth_films ? GL_LINEAR : GL_NEAREST);
        film_wide = w;
        film_high = h;
        changed = 1;
    }
    if (changed)
        send(film_texture, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, film);
}

/* The largest picture of 4:3 in w by h */
static SDL_Rect picture_in(int w, int h)
{
    SDL_Rect r;

    r.w = SDL_min(w, (h * 4 + 1) / 3);
    r.h = SDL_min(h, (w * 3 + 2) / 4);
    if (w - r.w < 6)
        r.w = w;
    if (h - r.h < 6)
        r.h = h;
    r.x = (w - r.w) / 2;
    r.y = (h - r.h) / 2;
    return r;
}

static int wants_output;                        /* the picture is to be in output_frame too */

void render_frame(float to_now)
{
    static const float dark[4] = { 0, 0.25f, 0.5f, 0.8f };
    const int looks = settings.gamma || settings.contrast || settings.brightness || settings.saturation || settings.tv_colors || settings.scan_lines || wants_output;
    static int below_due;
    Uint64 from = SDL_GetTicksNS();
    int w = alone_width, h = alone_height, below_now = 1;
    SDL_Rect r;

    if (window)
        SDL_GetWindowSizeInPixels(window, &w, &h);
    r = picture_in(w, h);
    if (r.w < 1 || r.h < 1)
        return;
    set_size(r.w, r.h);
    place = r;
    time_step(-1);
    send_film();
    if (!same) {
        part = motion_cut() ? 1 : to_now;
        make_vertices(0);
    }
    time_step(T_VERTICES);
    if (fresh) {
        send_words(0, SHAPES, shape_words);
        send_words(1, SCREENS, screen_words);
        find_colors();
        time_step(T_WORDS);
        make_panels();
        below_now = below_due || to_now >= 1;   /* with two pictures for a frame, the second one has more time for it */
        below_due = bottom_there();
        time_step(T_PANELS);
    }
    fresh = 0;
    if (menu_shown())
        send_menu(menu_picture());
    else if (settings.show_fps)
        count_picture();
    send_vertices();
    draw_shapes();
    time_step(T_SHAPES);
    if ((looks || !window) && !output_texture)
        frame_for(&output_frame, &output_texture, NULL);
    if (looks || !window) {
        place.x = place.y = 0;
        glBindFramebuffer(GL_FRAMEBUFFER, output_frame);
        glViewport(0, 0, width, height);
    } else {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glViewport(r.x, h - r.y - r.h, r.w, r.h);
    }
    draw_screens();
    place = r;
    if (looks && window) {
        const float lines = down() / (float)height;
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glClearColor(0, 0, 0, 1);
        glClear(GL_COLOR_BUFFER_BIT);
        glViewport(r.x, h - r.y - r.h, r.w, r.h);
        glBindVertexArray(nothing_array);
        glUseProgram(look_with.p);
        glUniform4f(look_with.look, powf(0.9f, (float)settings.gamma) * (settings.tv_colors ? 2.5f / 2.2f : 1), 1 + (float)settings.contrast * 0.08f,
                    (float)settings.brightness * 0.04f, 1 + (float)settings.saturation * 0.2f);
        glUniform3f(look_with.lines, lines, lines < 0.5f ? dark[settings.scan_lines] : 0, (float)height);
        use(2, output_texture);
        wide_triangle();
    }
    if (menu_shown() || settings.show_fps)
        draw_menu();
    time_step(T_REST);
    perf_add(TIME_PICTURE, from);
#ifdef PILOT
    {
        const GLenum wrong = glGetError();
        if (wrong)
            fail("OpenGL: error %x in frame %d", wrong, frame_number());
    }
#endif
    from = SDL_GetTicksNS();
    if (window) {
        SDL_GL_SwapWindow(window);
        perf_add(TIME_WAIT, from);
    }
    from = SDL_GetTicksNS();
    if (below_due && below_now) {               /* the top one comes first */
        draw_below();
        below_due = 0;
    }
    glFlush();
    if (window)
        bottom_show();
    if (bottom_there())
        perf_add(TIME_HAND, from);
    if (!menu_shown())
        perf_picture(width, height);
}

#ifdef PILOT
/* BULKSLASH_PARTS=folder: the scroll screens' dots and the flat shapes, with each picture that is saved */
static void save_parts(void)
{
    const char *to = SDL_getenv("BULKSLASH_PARTS");
    char path[1024];
    int i, k;

    if (!to)
        return;
    for (i = 0; i < 8; i++) {
        SDL_Surface *s;
        if (!panels[i].any)
            continue;
        s = SDL_CreateSurfaceFrom(panels[i].w, panels[i].h, SDL_PIXELFORMAT_ABGR8888, panels[i].dots, panels[i].w * 4);
        SDL_snprintf(path, sizeof path, "%s/s%d-%06d-%d.bmp", to, stage_number + 1, frame_number(), i);
        SDL_SaveBMP(s, path);
        SDL_DestroySurface(s);
    }
    for (i = 0; i < quad_count; i++)
        if (quads[i].hud || quads[i].radar) {
            printf("part %d hud %d radar %d thing %d kind %d color %04X mode %04X picture %04X size %04X:", frame_number(), quads[i].hud, quads[i].radar,
                   quads[i].thing, quads[i].control, quads[i].color, quads[i].mode, quads[i].picture, quads[i].size);
            for (k = 0; k < 4; k++)
                printf(" %.1f,%.1f", quads[i].x[k] / quads[i].w[k], quads[i].y[k] / quads[i].w[k]);
            printf("\n");
        }
    if (stage_number >= 0) {                    /* the two scroll screens' characters, and the memory they are in */
        SDL_snprintf(path, sizeof path, "%s/s%d-%06d.vram", to, stage_number + 1, frame_number());
        SDL_SaveFile(path, at(SCREENS), VRAM);
        SDL_snprintf(path, sizeof path, "%s/s%d-%06d.colors", to, stage_number + 1, frame_number());
        SDL_SaveFile(path, colors, sizeof colors);
        SDL_snprintf(path, sizeof path, "%s/s%d-%06d.shapes", to, stage_number + 1, frame_number());
        SDL_SaveFile(path, at(SHAPES), VRAM);
    }
    printf("regs");
    for (i = 0; i < 0x90; i++)
        printf(" %04X", regs[i]);
    printf("\n");
}
#endif

#ifdef PILOT
/* The second screen's, beside it: NAME-below.bmp */
static void save_below(const char *path)
{
    char name[1024];
    SDL_Surface *s;
    int w, h;

    if (!bottom_there())
        return;
    SDL_strlcpy(name, path, sizeof name);
    if (SDL_strrchr(name, '.'))
        *SDL_strrchr(name, '.') = 0;
    SDL_strlcat(name, "-below.bmp", sizeof name);
    glBindFramebuffer(GL_FRAMEBUFFER, bottom_frame(&w, &h));
    s = SDL_CreateSurface(w, h, SDL_PIXELFORMAT_XBGR8888);
    glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, s->pixels);
    SDL_SaveBMP(s, name);
    SDL_DestroySurface(s);
}
#endif

/* The last picture as a .bmp. NULL: only waits until the card is done */
int render_save(const char *path)
{
    SDL_Surface *s, *turned;
    int ok = 0;

    if (!path) {
        glFinish();
        return 1;
    }
    if (!output_texture)
        return 0;
#ifdef PILOT
    save_parts();
    save_below(path);
#endif
    s = SDL_CreateSurface(width, height, SDL_PIXELFORMAT_XBGR8888);
    if (!s)
        return 0;
    glBindFramebuffer(GL_FRAMEBUFFER, output_frame);
    glPixelStorei(GL_PACK_ROW_LENGTH, s->pitch / 4);
    glReadPixels(0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, s->pixels);
    glPixelStorei(GL_PACK_ROW_LENGTH, 0);
    turned = SDL_FlipSurface(s, SDL_FLIP_VERTICAL) ? s : NULL;
    ok = turned && SDL_SaveBMP(turned, path);
    SDL_DestroySurface(s);
    return ok;
}

/* The last picture made small, for a save state: each dot is the middle of all that it stands for */
int render_picture(u32 *to, int most_wide, int most_high, int *wide, int *high)
{
    Uint8 *all;
    int x, y, i, k, c;

    if (window) {
        wants_output = 1;                       /* what was shown can't be read any more */
        render_frame(1);
        wants_output = 0;
    }
    all = output_texture ? malloc((size_t)width * height * 4) : NULL;
    if (!all)
        return 0;
    glBindFramebuffer(GL_FRAMEBUFFER, output_frame);
    glReadPixels(0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, all);
    *wide = most_wide;
    *high = SDL_max(height * most_wide / width, 1);
    if (*high > most_high) {
        *high = most_high;
        *wide = SDL_max(width * most_high / height, 1);
    }
    for (y = 0; y < *high; y++)
        for (x = 0; x < *wide; x++) {
            const int left = x * width / *wide, right = SDL_max((x + 1) * width / *wide, left + 1);
            const int top = y * height / *high, end = SDL_max((y + 1) * height / *high, top + 1);
            Uint32 sum[3] = { 0 }, count = 0;
            for (i = top; i < end; i += 2)
                for (k = left; k < right; k += 2, count++)
                    for (c = 0; c < 3; c++)
                        sum[c] += all[((height - 1 - i) * width + k) * 4 + c];     /* its first row is the lowest */
            to[y * *wide + x] = 0xFF000000u | sum[2] / count << 16 | sum[1] / count << 8 | sum[0] / count;
        }
    free(all);
    return 1;
}

/* What the card has is compared with the game's memory in each frame. Only the second screen can show what isn't there any more */
void render_state(void)
{
    int there = !lower_dark;

    KEEP(there);
    if (there) {
        KEEP(lower_dots), KEEP(lower_column);
        KEEP(lower_shapes.vertex_count), KEEP(lower_shapes.batch_count);
        if (state_loads()) {
            lower_shapes.vertex_room = SDL_max(lower_shapes.vertex_room, lower_shapes.vertex_count);
            lower_shapes.batch_room = SDL_max(lower_shapes.batch_room, lower_shapes.batch_count);
            lower_shapes.vertices = check(realloc(lower_shapes.vertices, (size_t)(lower_shapes.vertex_room + 1) * sizeof(Vertex)), "Not enough memory");
            lower_shapes.batches = check(realloc(lower_shapes.batches, (size_t)(lower_shapes.batch_room + 1) * sizeof(Batch)), "Not enough memory");
        }
        state_keep(lower_shapes.vertices, (size_t)lower_shapes.vertex_count * sizeof(Vertex));
        state_keep(lower_shapes.batches, (size_t)lower_shapes.batch_count * sizeof(Batch));
    }
    if (!state_loads())
        return;
    lower_again = there ? 1 : 2;
    changed_map = 3;
    sky_changed = fresh = 1;
}

void render_end(void)
{
    bottom_end();
    if (context)
        SDL_GL_DestroyContext(context);
    context = NULL;
}

void render_new(void) { fresh = 1; }
