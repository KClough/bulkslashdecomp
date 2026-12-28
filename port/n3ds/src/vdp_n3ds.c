/* The Saturn's video memory as textures for the 3DS. A texture is made again when what it shows has changed: copies into
 * video memory say so (video_written), what the game writes for itself is found by comparing. */
#include <stdlib.h>
#include "state.h"
#include "vdp_n3ds.h"
#include "render_n3ds.h"
#include "port.h"
#include "main.h"
#include "plat.h"
#include "main_n3ds.h"

enum { BLOCK1 = 12, BLOCK2 = 8, HOT = 0x6E000, VRAM = 0x80000, PICTURES = 0x77000 };   /* HOT: the panels' cells and maps */

u32 picture_now = 1;
static u32 vdp1_stamp[VRAM >> BLOCK1], vdp2_stamp[VRAM >> BLOCK2], bank_stamp[128], bank256_stamp[8], color_stamp[2048];
static u32 *vdp2_was, *pictures_was;
static u16 colors_was[2048], as_5551[2048];
static u32 as_8888[2048];
static int all_changed = 1;
static u8 spread8[8];                       /* a row's dot in the PICA's order inside of 8 x 8 */
#define ORDER(x, y) (spread8[x] | spread8[y] << 1)

u32 color_8888(u32 number) { return as_8888[number & 2047]; }

static u16 to_5551(u32 c) { return (u16)((c & 31) << 11 | (c >> 5 & 31) << 6 | (c >> 10 & 31) << 1 | 1); }
static u32 to_8888(u32 c)
{
    const u32 r = c & 31, g = c >> 5 & 31, b = c >> 10 & 31;
    return (r << 3 | r >> 2) << 24 | (g << 3 | g >> 2) << 16 | (b << 3 | b >> 2) << 8 | 255;
}

/* ---- what changed ---- */

static u32 vdp2_newest;                     /* the newest of vdp2_stamp */

void video_written(u32 a, u32 size)
{
    u32 from, to;

    a &= 0x07FFFFFF;
    if (a >= VDP1_AT && a < VDP1_AT + VRAM) {
        from = a - VDP1_AT, to = SDL_min(from + size, (u32)VRAM);
        for (from >>= BLOCK1; from << BLOCK1 < to; from++)
            vdp1_stamp[from] = picture_now + 1;
    } else if (a >= VDP2_AT && a < VDP2_AT + VRAM) {
        from = a - VDP2_AT, to = SDL_min(from + size, (u32)VRAM);
        for (from >>= BLOCK2; from << BLOCK2 < to; from++)
            vdp2_stamp[from] = vdp2_newest = picture_now + 1;
    }
}

static int block_differs(u32 *was, const u32 *is, int words)
{
    int i;

    for (i = 0; i < words; i += 8)
        if ((was[i] ^ is[i]) | (was[i + 1] ^ is[i + 1]) | (was[i + 2] ^ is[i + 2]) | (was[i + 3] ^ is[i + 3]) |
            (was[i + 4] ^ is[i + 4]) | (was[i + 5] ^ is[i + 5]) | (was[i + 6] ^ is[i + 6]) | (was[i + 7] ^ is[i + 7])) {
            memcpy(was, is, (size_t)words * 4);
            return 1;
        }
    return 0;
}

static void compare2(u32 from, u32 to)
{
    for (; from < to; from += 1 << BLOCK2)
        if (block_differs(vdp2_was + from / 4, (const u32 *)(const void *)at(VDP2_AT + from), 1 << (BLOCK2 - 2)))
            vdp2_stamp[from >> BLOCK2] = vdp2_newest = picture_now;
}

static u16 ground_changes[16];              /* which colors of 0x700 to 0x7FF changed since the last picture */

static void colors_look(void)
{
    int bank, i;

    memset(ground_changes, 0, sizeof ground_changes);
    for (bank = 0; bank < 128; bank++) {
        const u16 *const is = (const u16 *)(const void *)at(COLORS_AT + (u32)bank * 32);
        u16 *const was = colors_was + bank * 16;
        if (!memcmp(was, is, 32) && !all_changed)
            continue;
        for (i = 0; i < 16; i++)
            if (was[i] != is[i] || all_changed) {
                const u32 c = SWAP16(is[i]);
                was[i] = is[i];
                as_5551[bank * 16 + i] = to_5551(c);
                as_8888[bank * 16 + i] = to_8888(c);
                color_stamp[bank * 16 + i] = picture_now;
                if (bank >= 0x70)
                    ground_changes[bank - 0x70] |= (u16)(1 << i);
            }
        bank_stamp[bank] = bank256_stamp[bank >> 4] = picture_now;
    }
}

static void ground_look(void);

void vdp_look(void)
{
    static u32 turn;
    static int shown_was;
    const int shown = VREG(0) >> 15;
    enum { PARTS = 16, PART = HOT / PARTS };
    u32 i;

    picture_now++;
    turn = (turn + 1) % PARTS;
    if (all_changed || (shown && !shown_was) || !shown || stage_number < 0)       /* outside of stages there is time for all of it */
        compare2(0, HOT);
    else
        compare2(turn * PART, (turn + 1) * PART);
    compare2(HOT, VRAM);
    for (i = 0; i < (VRAM - PICTURES) >> BLOCK1; i++)       /* the game writes the player's pictures there for itself */
        if (block_differs(pictures_was + (i << (BLOCK1 - 2)), (const u32 *)(const void *)at(VDP1_AT + PICTURES + (i << BLOCK1)), 1 << (BLOCK1 - 2)))
            vdp1_stamp[(PICTURES >> BLOCK1) + i] = picture_now;
    colors_look();
    ground_look();
    shown_was = shown;
    all_changed = 0;
}

/* ---- what has to leave the cache: ranges, joined when they are near each other ---- */

enum { RANGES = 24, NEAR = 32768 };       /* each is a call to the system; lines that aren't in the cache cost little */
static struct { uintptr_t from, to; } ranges[RANGES];
static int range_count;
static int fresh;                           /* what is written now was never used */

static void made_at(const void *p, size_t size)
{
    const uintptr_t from = (uintptr_t)p, to = from + size;
    int i;

#ifdef PILOT
    if (render_busy() && !fresh)
        plat_fail("A texture changes while it is in use");
#endif
    for (i = range_count - 1; i >= 0; i--)
        if (from <= ranges[i].to + NEAR && to + NEAR >= ranges[i].from) {
            ranges[i].from = SDL_min(ranges[i].from, from);
            ranges[i].to = SDL_max(ranges[i].to, to);
            return;
        }
    if (range_count == RANGES)
        vdp_flush();
    ranges[range_count].from = from;
    ranges[range_count++].to = to;
}

void vdp_flush(void)
{
    int i;

    for (i = 0; i < range_count; i++)
        plat_flush((const void *)ranges[i].from, ranges[i].to - ranges[i].from);
    range_count = 0;
}

/* ---- VDP1's pictures ---- */

enum { ENTRIES = 4096, SHELVES = 128, TILES = ATLAS / 8 };
typedef struct { u32 picture_size, mode_color, made; s16 x, y; u32 uses; } Entry;      /* uses: a bit for a color, or for 16 of 256 */
u16 *atlas, *film_texture;
int atlas_used, atlas_starts, atlas_made;
static Entry entries[ENTRIES];
static int entry_count;
static struct { u8 y, h, x; } shelves[SHELVES];
static int shelf_count, shelf_top;

/* While the PICA draws the last picture, the next one is thought out. What changes in a texture that one may use waits here */
typedef struct { Entry *e; u32 picture, mode, color, format; int width, height; } Decoding;
typedef struct { u32 *to, cell_at, bank, choice, ratio; u8 flip, format, see_through, mixes, there; } Celling;
enum { DECODINGS = 512, CELLINGS = 512 };
static Decoding decodings[DECODINGS];
static Celling cellings[CELLINGS];
static int decoding_count, celling_count, page_work_count;

void atlas_empty(void)
{
    decoding_count = 0;                     /* they begin again */
    render_idle();
    memset(entries, 0, sizeof entries);
    entry_count = shelf_count = shelf_top = 0;
    atlas_used = 64;
    atlas_starts++;
    shelves[0].y = 0, shelves[0].h = 1, shelves[0].x = 1;       /* white, for what has no picture */
    shelf_count = shelf_top = 1;
    for (int i = 0; i < 64; i++)
        atlas[i] = 0xFFFF;
    made_at(atlas, 128);
}

void atlas_begin(void) { atlas_made = 0; }

static int room_for(int w, int h, int *x, int *y)        /* in 8 x 8 dots */
{
    int i, best = -1;

    for (i = 0; i < shelf_count; i++)
        if (shelves[i].h >= h && shelves[i].x + w <= TILES && (best < 0 || shelves[i].h < shelves[best].h))
            best = i;
    if ((best < 0 || shelves[best].h > h + (h + 2) / 3) && shelf_top + h <= TILES && shelf_count < SHELVES) {
        best = shelf_count++;
        shelves[best].y = (u8)shelf_top;
        shelves[best].h = (u8)h;
        shelves[best].x = 0;
        shelf_top += h;
    }
    if (best < 0)
        return 0;
    *x = shelves[best].x, *y = shelves[best].y;
    shelves[best].x = (u8)(shelves[best].x + w);
    return 1;
}

/* A row of a picture as colors; 0: nothing is there */
static void read_row(u16 *to, u32 picture, int width, int y, u32 mode, u32 color)
{
    const u32 format = mode >> 3 & 7;
    const int see_through = !(mode & 64), ends = !(mode & 128);
    const u8 *from = at(VDP1_AT + ((picture + (u32)(y * width) * (format == 5 ? 2 : 1) / (format < 2 ? 2 : 1)) & (VRAM - 1)));
    int x;

    if (format < 2) {
        u16 sixteen[16];
        for (x = 0; x < 16; x++) {
            u32 dot = format == 0 ? (color & 0xFFF0) | (u32)x : r16u(VDP1_AT + (((color << 3) + (u32)x * 2) & (VRAM - 1)));
            sixteen[x] = dot & 0x8000 && VREG(0xE0) & 32 ? to_5551(dot) : dot & 0x7FF ? as_5551[dot & 0x7FF] : 0;
        }
        if (see_through) sixteen[0] = 0;
        if (ends) sixteen[15] = 0;
        for (x = 0; x < width; x += 2, from++) {
            const u32 one = *from >> 4, two = *from & 15;
            to[x] = sixteen[one], to[x + 1] = sixteen[two];
        }
    } else if (format < 5) {
        const u32 mask = format == 2 ? 63 : format == 3 ? 127 : 255;
        const u16 *const c = as_5551 + (color & 0x7FF & ~mask);
        for (x = 0; x < width; x++) {
            const u32 n = from[x];
            to[x] = (n == 0 && see_through) || (n == 255 && ends) || !((color & 0x7FF & ~mask) | (n & mask)) ? 0 : c[n & mask];
        }
    } else
        for (x = 0; x < width; x++) {
            const u32 dot = (u32)(from[x * 2] << 8 | from[x * 2 + 1]);
            to[x] = (dot == 0x7FFF && ends) || (!(dot & 0x8000) && see_through) ? 0 : to_5551(dot);
        }
}

/* Pictures by numbers, the most: two dots beside each other are beside each other in the PICA's order too, and one write */
static void decode_numbers(u16 *texture, int across, int x0, int y0, u32 picture, int width, int height, u32 mode, u32 color)
{
    static const u8 lines[8] = { 0, 1, 4, 5, 16, 17, 20, 21 };         /* pairs of dots from one line to the next */
    const u32 format = mode >> 3 & 7, mask = format == 2 ? 63 : format == 3 ? 127 : 255;
    u16 c[256];
    const u8 *from = at(VDP1_AT + picture);
    u32 *to;
    int x, y, i;

    if (format == 0) {
        for (i = 0; i < 16; i++)
            c[i] = color & 0x7F0 || i ? as_5551[(color & 0x7F0) | (u32)i] : 0;
        if (!(mode & 64)) c[0] = 0;
        if (!(mode & 128)) c[15] = 0;
    } else {
        const u32 bank = color & 0x7FF & ~mask;
        for (i = 0; i < 256; i++)
            c[i] = bank | ((u32)i & mask) ? as_5551[bank | ((u32)i & mask)] : 0;
        if (!(mode & 64)) c[0] = 0;
        if (!(mode & 128)) c[255] = 0;
    }
    for (y = 0; y < height; y++) {
        to = (u32 *)(void *)(texture + ((y0 + y) >> 3) * across * 8 + x0 * 8) + lines[y & 7];
        if (format == 0)
            for (x = 0; x < width; x += 8, to += 32, from += 4) {
                to[0] = c[from[0] >> 4] | (u32)c[from[0] & 15] << 16;
                to[2] = c[from[1] >> 4] | (u32)c[from[1] & 15] << 16;
                to[8] = c[from[2] >> 4] | (u32)c[from[2] & 15] << 16;
                to[10] = c[from[3] >> 4] | (u32)c[from[3] & 15] << 16;
            }
        else
            for (x = 0; x < width; x += 8, to += 32, from += 8) {
                to[0] = c[from[0]] | (u32)c[from[1]] << 16;
                to[2] = c[from[2]] | (u32)c[from[3]] << 16;
                to[8] = c[from[4]] | (u32)c[from[5]] << 16;
                to[10] = c[from[6]] | (u32)c[from[7]] << 16;
            }
    }
    for (y = 0; y < height; y += 8)
        made_at(texture + ((y0 + y) >> 3) * across * 8 + x0 * 8, (size_t)width * 16);
}

static u32 uses_of(u32 picture, u32 bytes, u32 format)
{
    const u8 *from = at(VDP1_AT + picture);
    u32 all = 0, i;

    for (i = 0; i < bytes; i++)
        all |= format == 0 ? 1u << (from[i] >> 4) | 1u << (from[i] & 15) : 1u << (from[i] >> 4);
    return all;
}

static void decode(u16 *texture, int across, int x0, int y0, u32 picture, int width, int height, u32 mode, u32 color)
{
    u16 row[512];
    int x, y, i;

    for (y = 0; y < ((height + 7) & ~7); y++) {
        u16 *to = texture + ((y0 + y) >> 3) * across * 8 + x0 * 8;
        const int line = spread8[y & 7] << 1;
        if (y < height)
            read_row(row, picture, width, y, mode, color);
        for (x = 0; x < width; x += 8, to += 64)
            for (i = 0; i < 8; i++)
                to[spread8[i] | line] = row[x + i];
    }
    for (y = 0; y < height; y += 8)
        made_at(texture + ((y0 + y) >> 3) * across * 8 + x0 * 8, (size_t)width * 16);
}

static void decode_one(const Decoding *d)
{
    const u32 bytes = (u32)(d->width * d->height) * (d->format == 5 ? 2 : 1) / (d->format < 2 ? 2 : 1);

    if (d->format != 1 && d->format != 5 && d->picture + bytes <= VRAM)
        decode_numbers(atlas, ATLAS, d->e->x, d->e->y, d->picture, d->width, d->height, d->mode, d->color);
    else
        decode(atlas, ATLAS, d->e->x, d->e->y, d->picture, d->width, d->height, d->mode, d->color);
}

static u32 changed1(u32 picture, u32 bytes)
{
    u32 newest = 0, i;

    for (i = picture >> BLOCK1; i << BLOCK1 < picture + bytes && i < VRAM >> BLOCK1; i++)
        newest = SDL_max(newest, vdp1_stamp[i]);
    return newest;
}

int vdp1_spot(u32 picture, u32 size, u32 mode, u32 color, Spot *s)
{
    const int width = (int)(size >> 8 & 63) * 8, height = (int)(size & 255);
    const u32 format = mode >> 3 & 7, bytes = (u32)(width * height) * (format == 5 ? 2 : 1) / (format < 2 ? 2 : 1);
    const u32 key1 = picture << 16 | size, key2 = (mode & 0xF8) << 16 | (format == 0 ? color & 0x7F0 : format < 5 && format > 1 ? color & 0x7FF : format == 1 ? color : 0);
    u32 h = (key1 * 2654435761u ^ key2 * 40503u) >> 20 & (ENTRIES - 1), newest;
    Entry *e;

    s->film = 0;
    picture <<= 3;
    newest = changed1(picture, bytes);
    if (width > 256 || (format == 5 && width * height > 128 * 128)) {      /* a film, or a whole screen */
        static u32 made, what1, what2;
        s->film = 1;
        s->x = s->y = 0;
        if (made < newest || what1 != key1 || what2 != key2 || !made) {
            render_idle();
            decode(film_texture, FILM_WIDE, 0, 0, picture, SDL_min(width, FILM_WIDE), SDL_min(height, FILM_HIGH), mode, color);
            made = picture_now, what1 = key1, what2 = key2;
            atlas_made++;
        }
        return 1;
    }
    while (entries[h].made && (entries[h].picture_size != key1 || entries[h].mode_color != key2))
        h = (h + 1) & (ENTRIES - 1);
    e = &entries[h];
    if (!e->made) {
        int x, y;
        if (entry_count > ENTRIES * 3 / 4 || !room_for(width / 8, (height + 7) / 8, &x, &y))
            return 0;
        entry_count++;
        e->picture_size = key1, e->mode_color = key2;
        e->x = (s16)(x * 8), e->y = (s16)(y * 8);
        atlas_used += width * ((height + 7) & ~7);
    } else if (format == 0) {
        if (bank_stamp[color >> 4 & 127] > e->made)
            for (h = 0; h < 16; h++)
                if (e->uses >> h & 1)
                    newest = SDL_max(newest, color_stamp[(color & 0x7F0) + h]);
    } else if (format > 1 && format < 5) {
        if (bank256_stamp[color >> 8 & 7] > e->made)
            for (h = 0; h < 16; h++)
                if (e->uses >> h & 1)
                    newest = SDL_max(newest, bank_stamp[((color >> 4 & 127) + h) & 127]);
    }
    else if (format == 1)
        newest = SDL_max(newest, changed1((color << 3) & (VRAM - 1), 32));
    if (e->made < newest || !e->made) {
        const Decoding d = { e, picture, mode, color, format, width, height };
        const int numbers = format != 1 && format != 5 && picture + bytes <= VRAM;
        if (!numbers)
            e->uses = 0xFFFF;
        else if (!e->made || changed1(picture, bytes) > e->made)
            e->uses = uses_of(picture, bytes, format);
        if (e->made && render_busy() && decoding_count < DECODINGS)
            decodings[decoding_count++] = d;
        else {
            if (e->made)
                render_idle();
            fresh = !e->made;
            decode_one(&d);
            fresh = 0;
        }
        e->made = picture_now;
        atlas_made++;
    }
    s->x = e->x, s->y = e->y;
    return 1;
}

/* ---- the scroll screens ---- */

u32 *layer_texture[LAYERS];
int cells_made;
static struct { u32 cell, made; } drawn[LAYERS][LAYER_HIGH / 8][LAYER_WIDE / 8];

/* A word of a map: which cells, which colors */
static void pattern_of(u32 word, u32 pattern, int two, int format, u32 *name, u32 *palette, int *flip)
{
    const u32 extra = pattern & 31;

    *palette = format == 0 ? word >> 12 | (pattern >> 5 & 7) << 4 : (word >> 12 & 7) << 4;
    if (!(pattern & 0x4000)) {
        *flip = (int)(word >> 10 & 3);
        *name = two ? (word & 0x3FF) << 2 | (extra & 3) | (extra >> 2 & 7) << 12 : (word & 0x3FF) | extra << 10;
    } else {
        *flip = 0;
        *name = two ? (word & 0xFFF) << 2 | (extra & 3) | (extra >> 4 & 1) << 14 : (word & 0xFFF) | (extra >> 2 & 7) << 12;
    }
}

/* A cell's dots as colors, ready to lie over what is behind them */
static void draw_cell(u32 *to, u32 cell_at, int flip, int format, u32 bank, int see_through, int mixes, u32 choice, u32 ratio)
{
    const u8 *const from = at(VDP2_AT + cell_at);
    int i, j;

    for (j = 0; j < 8; j++)
        for (i = 0; i < 8; i++) {
            const int sx = flip & 1 ? 7 - i : i, sy = flip & 2 ? 7 - j : j, k = sy * 8 + sx;
            const u32 d = format ? from[k] : k & 1 ? from[k >> 1] & 15u : from[k >> 1] >> 4;
            const u32 number_of = (bank + d) & 2047;
            u32 c = d || !see_through ? as_8888[number_of] : 0;
            if (c && mixes && (choice == 0 || colors_was[number_of] & 0x80)) {      /* the first bit; bytes are the other way */
                const u32 k32 = 32 - ratio;
                c = ((c >> 24) * k32 >> 5) << 24 | ((c >> 16 & 255) * k32 >> 5) << 16 | ((c >> 8 & 255) * k32 >> 5) << 8 | (255 * k32 >> 5);
            }
            to[ORDER(i, j)] = c;
        }
}

static void cell_one(const Celling *c)
{
    if (c->there)
        draw_cell(c->to, c->cell_at, c->flip, c->format, c->bank, c->see_through, c->mixes, c->choice, c->ratio);
    else
        memset(c->to, 0, 256);
    made_at(c->to, 256);
}

static void cell_soon(const Celling *c)
{
    if (render_busy() && celling_count < CELLINGS)
        cellings[celling_count++] = *c;
    else {
        render_idle();
        cell_one(c);
    }
}

/* The user's layout, as on the RG DS Plus */
const Part panel_parts[PART_COUNT] = {
    { 0,  2, 16,  7,  1, 0x001, 0x0FF,  16,   8, 23, 6 },   /* the weapon's name */
    { 0,  1, 17,  9,  2, 0x1CC, 0x1E8,   8,  16, 14, 6 },   /* its energy, the charge */
    { 1,  1, 20,  9,  7, 0x402, 0x47E,   8,  40,  0, 0 },   /* the player's energy */
    { 0, 13, 24, 14,  3, 0x100, 0x153, 104,   8, 14, 0 },   /* the points */
    { 1, 29, 24, 10,  3, 0x500, 0x500, 232,   8, 14, 3 },   /* the time: behind it, TIME, the time */
    { 0, 29, 24,  4,  1, 0x154, 0x157, 232,   8, 24, 3 },
    { 0, 29, 25,  8,  2, 0x134, 0x14E, 232,  16, 24, 4 },
    { 1, 34, 15,  5, 10, 0x480, 0x4E2, 272,  49,  9, 0 },   /* the speed: the bar, SPEED (as high as the energy's triangle), the number */
    { 0, 34, 14,  5,  1, 0x158, 0x15C, 272,  41, 23, 7 },
    { 0, 34, 21,  2,  2, 0x165, 0x17E, 272,  97, 30, 6 },
    { 1, 31,  2,  8,  8, 0x500, 0x500,  -1,  -1,  0, 0 }    /* behind the radar: one color, drawn larger */
};
u32 *parts_texture, radar_back;
static u8 part_at[2][64][64];               /* its number + 1 */

int panels_below(void) { return stage_number >= 0 && !options.one_screen && settings.panels_out == 2; }

static int goes_below(int n, int column, int row, u32 name)
{
    const int i = part_at[n][row][column];

    return i && name >= panel_parts[i - 1].first && name <= panel_parts[i - 1].last;
}

int vdp_parts(void)
{
    static struct { u32 word, made; } parts_drawn[PARTS_HIGH / 8][PARTS_WIDE / 8];
    static u32 setup_was[2];
    int i, x, y;

    if (VREG(0x28) & 0x303 || (VREG(0x30) & VREG(0x32) & 0xC000) != 0xC000 || VREG(0x74) & 0x700)
        return 0;
    for (i = 0; i < 2; i++) {               /* how they mix, which colors */
        const u32 calc = VREG(0xEC) >> i & 1, setup = VREG(0x30 + (u32)i * 2) | (VREG(0x28) >> (i * 8) & 255) << 16 |
                         (calc ? 1 | (VREG(0xEE) >> (i * 2) & 3) << 1 | (VREG(0x108) >> (i * 8) & 31) << 3 : 0) << 24;
        if (setup != setup_was[i])
            memset(parts_drawn, 0, sizeof parts_drawn);
        setup_was[i] = setup;
    }
    radar_back = 0;
    for (i = 0; i < PART_COUNT; i++) {
        const Part *const p = &panel_parts[i];
        const int n = p->screen, format = VREG(0x28) >> (n * 8 + 4) & 7, last = p->x < 0;
        const u32 pattern = VREG(0x30 + (u32)n * 2), size = VREG(0x3A) >> (n * 2) & 3, pages_of = (size & 1 ? 2 : 1) * (size & 2 ? 2 : 1);
        const u32 number = ((VREG(0x3C) >> (n * 4) & 7) << 6 | (VREG(0x40 + (u32)n * 4) & 63)) & ~(pages_of - 1);
        const u32 choice = VREG(0xEE) >> (n * 2) & 3, ratio = VREG(0x108) >> (n * 8) & 31;
        const int mixes = VREG(0xEC) >> n & 1 && (choice == 0 || choice == 3);
        for (y = 0; y < (last ? 1 : p->high); y++)
            for (x = 0; x < (last ? 1 : p->wide); x++) {
                const u32 word = r16u(VDP2_AT + ((number * 0x2000 + (u32)((p->row + y) * 64 + p->column + x) * 2) & (VRAM - 1)));
                u32 name, palette, bank, newest, *to, is;
                int flip, there;
                const int tx = p->at_x + x, ty = p->at_y + y;
                pattern_of(word, pattern, 0, format, &name, &palette, &flip);
                there = (name & 0xFFF) >= p->first && (name & 0xFFF) <= p->last;
                name = name * 32 & (VRAM - 1);
                bank = (palette << 4) + ((VREG(0xE4) >> (n * 4) & 7) << 8);
                if (last) {
                    u32 dots[64];
                    if (there) {
                        draw_cell(dots, name, flip, format, bank, 1, mixes, choice, ratio);
                        radar_back = dots[0];
                    }
                    continue;
                }
                newest = SDL_max(vdp2_stamp[name >> BLOCK2], format ? bank256_stamp[bank >> 8 & 7] : bank_stamp[bank >> 4 & 127]);
                is = there ? word | 0x10000 : 0x20000;
                if (parts_drawn[ty][tx].word == is && (!there || parts_drawn[ty][tx].made >= newest))
                    continue;
                parts_drawn[ty][tx].word = is;
                parts_drawn[ty][tx].made = picture_now;
                to = parts_texture + (ty * (PARTS_WIDE / 8) + tx) * 64;
                cell_soon(&(Celling){ to, name, bank, choice, ratio, (u8)flip, (u8)format, 1, (u8)mixes, (u8)there });
            }
    }
    return 1;
}

void vdp_layer(int n, Layer *l)
{
    static u32 setup_was[LAYERS];
    static const u16 across[4] = { 320, 352, 640, 704 }, down[4] = { 224, 240, 256, 256 };
    const u32 on = VREG(0x20), character = VREG(0x28) >> (n * 8) & 255, pattern = VREG(0x30 + (u32)n * 2);
    const int format = (int)(character >> 4 & 7), two = character & 1, tvmd = VREG(0);
    const u32 size = VREG(0x3A) >> (n * 2) & 3, high = VREG(0x3C) >> (n * 4) & 7, offset = (VREG(0xE4) >> (n * 4) & 7) << 8;
    const int pages_x = size & 1 ? 2 : 1, pages_y = size & 2 ? 2 : 1, see_through = !(on >> (8 + n) & 1);
    const u32 calc = VREG(0xEC), choice = VREG(0xEE) >> (n * 2) & 3, ratio = VREG(0x108) >> (n * 8) & 31;
    const int mixes = calc >> n & 1 && (choice == 0 || choice == 3);
    const u32 word_size = pattern & 0x8000 ? 2 : 4, side = two ? 32 : 64, page_bytes = side * side * word_size;
    const u32 setup = pattern | character << 16 | (u32)see_through << 24 | (u32)mixes << 25 | (mixes ? ratio << 26 : 0);
    const int apart = panels_below() && !two;
    int cx, cy, x_end, y_end;

    l->on = on >> n & 1 && format < 2 && !(character & 2);
    l->priority = VREG(0xF8) >> (n * 8) & 7;
    l->w = across[tvmd & 3];
    l->h = down[tvmd >> 4 & 3] * ((tvmd >> 6 & 3) == 3 ? 2 : 1);
    l->x = VREG(0x70 + (u32)n * 16) & 0x7FF;
    l->y = VREG(0x74 + (u32)n * 16) & 0x7FF;
    l->mixes = mixes;
    if (!l->on || !l->priority)
        return;
    if (setup != setup_was[n]) {
        memset(drawn[n], 0, sizeof drawn[n]);
        setup_was[n] = setup;
    }
    x_end = (l->x + l->w + 7) >> 3, y_end = (l->y + l->h + 7) >> 3;
    for (cy = l->y >> 3; cy < y_end; cy++)
        for (cx = l->x >> 3; cx < x_end; cx++) {
            const int px = (cx >> 6) % (2 * pages_x), py = (cy >> 6) % (2 * pages_y);
            const u32 plane = (u32)(py / pages_y * 2 + px / pages_x);
            const u32 map = VREG(0x40 + (u32)n * 4 + (plane & ~1u)) >> ((plane & 1) * 8) & 63;
            const u32 number = ((high << 6 | map) & ~(u32)(pages_x * pages_y - 1)) + (u32)(py % pages_y * pages_x + px % pages_x);
            const u32 ex = (u32)(cx & 63) >> two, ey = (u32)(cy & 63) >> two;
            const u32 a = VDP2_AT + ((number * page_bytes + (ey * side + ex) * word_size) & (VRAM - 1));
            u32 word = r16u(a), name, palette, cell_at, newest, bank;
            int flip, ix, iy, below;
            u32 *to;

            if (word_size == 2)
                pattern_of(word, pattern, two, format, &name, &palette, &flip);
            else {
                name = r16u(a + 2) & 0x7FFF;
                palette = format == 0 ? word & 127 : word & 0x70;
                flip = (int)(word >> 14);
            }
            below = apart && goes_below(n, cx & 63, cy & 63, name & 0xFFF);
            ix = cx & two, iy = cy & two;
            if (flip & 1) ix ^= two;
            if (flip & 2) iy ^= two;
            cell_at = (name * 32 + (u32)(iy * 2 + ix) * (format ? 64 : 32)) & (VRAM - 1);
            bank = (palette << 4) + offset;
            newest = SDL_max(vdp2_stamp[cell_at >> BLOCK2], format ? bank256_stamp[bank >> 8 & 7] : bank_stamp[bank >> 4 & 127]);
            word = below ? 1u << 31 : cell_at >> 5 << 9 | palette << 2 | (u32)flip;
            {
                const int tx = cx & (LAYER_WIDE / 8 - 1), ty = cy & (LAYER_HIGH / 8 - 1);
                if (drawn[n][ty][tx].cell == word && drawn[n][ty][tx].made >= newest && drawn[n][ty][tx].made)
                    continue;
                drawn[n][ty][tx].cell = word;
                drawn[n][ty][tx].made = picture_now;
                to = layer_texture[n] + (ty * (LAYER_WIDE / 8) + tx) * 64;
            }
            cells_made++;
            cell_soon(&(Celling){ to, cell_at, bank, choice, ratio, (u8)flip, (u8)format, (u8)see_through, (u8)mixes, (u8)!below });
        }
}

/* ---- the turning screens ---- */

enum { WORK_A_PICTURE = 500, PAGE_DOTS = 512 * 512 + 256 * 256 + 128 * 128 + 64 * 64 + 32 * 32 };
Page pages[PAGES];
int tiles_made, tiles_waiting, pages_made;
static int tile_work;
extern u32 pages_new_since;
static u32 dirty[PAGES][32];                /* a bit for each cell */
static u32 page_blocks[PAGES][(VRAM >> BLOCK2) / 32];      /* a bit for each block of the memory its tiles are in */
static int whole_page;                      /* it leaves the cache in one piece */
static int blinks_due;                      /* a stage begins */
static u16 *tile_uses;                      /* which of its colors a tile has, by the map's word */
static u32 *tile_uses_made, *tile_where, *tile_where_made;     /* where one like it was drawn: page and cell */
static struct { int on; int color; u16 palettes; } blinking;
static u16 changes[PAGES][16], page_uses[PAGES][16];     /* by the first four bits of the map's word */
static int palette_tiles[16], blink_score[16];

u16 blinking_color(void)
{
    int p;

    for (p = 0; p < 16 && blinking.on; p++)
        if (blinking.palettes >> p & 1)
            return SWAP16(colors_was[0x700 + p * 16 + blinking.color]);
    return 0;
}

u32 page_base(int which, int x, int y)
{
    const u32 planes = VREG(0x3A) >> (8 + which * 4), high = VREG(0x3E) >> (which * 4) & 7;
    const int pages_x = planes & 1 ? 2 : 1, pages_y = planes & 2 ? 2 : 1;
    u32 plane, map;

    x &= 4 * pages_x - 1, y &= 4 * pages_y - 1;
    plane = (u32)(y / pages_y * 4 + x / pages_x);
    map = VREG(0x50 + (u32)which * 16 + (plane & ~1u)) >> ((plane & 1) * 8) & 63;
    return ((((high << 6 | map) & ~(u32)(pages_x * pages_y - 1)) + (u32)(y % pages_y * pages_x + x % pages_x)) * 0x800) & (VRAM - 1);
}

static u32 tile_at(u32 word, u32 *bank, int *flip)       /* 16 x 16 dots: four cells */
{
    u32 name, palette;

    pattern_of(word, VREG(0x38), 1, 0, &name, &palette, flip);
    *bank = (palette + ((VREG(0xE6) & 7) << 4)) & 127;
    return name * 32 & (VRAM - 1);
}

/* Its dots in the PICA's order: 8 x 16 upper ones, then the lower ones. Kept, since tiles with moving colors are made again and again */
enum { KEPT = 1024 };
static struct { u32 word, made; u8 dots[256]; } kept[KEPT];

static const u8 *tile_dots(u32 word, u32 a, int flip)
{
    const u32 h = (word * 40503u >> 4) & (KEPT - 1), key = word | 0x10000;
    u32 i, j;

    if (kept[h].word != key || kept[h].made < vdp2_stamp[a >> BLOCK2]) {
        kept[h].word = key;
        kept[h].made = picture_now;
        for (j = 0; j < 16; j++) {
            const u32 sy = flip & 2 ? 15 - j : j;
            const u8 *row = at(VDP2_AT + a + (sy >> 3) * 64 + (sy & 7) * 4);
            u8 *line = kept[h].dots + (j >> 3) * 128 + (spread8[j & 7] << 1);
            for (i = 0; i < 16; i++) {
                const u32 sx = flip & 1 ? 15 - i : i;
                const u32 b = row[(sx >> 3) * 32 + ((sx & 7) >> 1)];
                line[(i >> 3) * 64 + spread8[i & 7]] = (u8)(sx & 1 ? b & 15 : b >> 4);
            }
        }
    }
    return kept[h].dots;
}

static u32 uses(u32 word)
{
    u32 bank, a, i, k;
    int flip;

    a = tile_at(word, &bank, &flip);
    if (!tile_uses_made[word] || tile_uses_made[word] < vdp2_stamp[a >> BLOCK2]) {
        const u8 *p = at(VDP2_AT + a);
        for (k = i = 0; i < 128; i++)
            k |= 1u << (p[i] >> 4) | 1u << (p[i] & 15);
        tile_uses[word] = (u16)k;
        tile_uses_made[word] = picture_now;
    }
    return tile_uses[word];
}

/* The middle of two colors at once, for two dots; where one of them doesn't blink the result doesn't */
static inline u32 middle(u32 a, u32 b) { return ((a & b) + (((a ^ b) & 0xF7BCF7BCu) >> 1)) | ((a | b) & 0x00010001u); }

/* The place of a tile's part in one of the page's sizes: size 16, 8, 4, 2, 1 */
static u16 *level_at(Page *p, int level, int tx, int ty)
{
    static const int starts[PAGE_LEVELS] = { 0, 512 * 512, 512 * 512 + 256 * 256, 512 * 512 + 256 * 256 + 128 * 128, 512 * 512 + 256 * 256 + 128 * 128 + 64 * 64 };
    const int size = 16 >> level, x = tx * size, y = ty * size;

    return p->dots + starts[level] + ((y >> 3) * (PAGE >> level >> 3) + (x >> 3)) * 64 + ORDER(x & 7, y & 7);
}

static void draw_tile(Page *p, int cell)
{
    const u32 word = r16u(VDP2_AT + p->base + (u32)cell * 2);
    const int tx = cell & 31, ty = cell >> 5;
    u32 bank, a, newest, i, j;
    int flip, level, blinks = -1;
    u16 *to[2], sixteen[16];

    a = tile_at(word, &bank, &flip);
    page_blocks[p - pages][a >> BLOCK2 >> 5] |= 1u << (a >> BLOCK2 & 31);
    newest = SDL_max(vdp2_stamp[a >> BLOCK2], bank_stamp[bank]);
    to[0] = level_at(p, 0, tx, ty), to[1] = to[0] + PAGE * 8;
    if (tile_where_made[word] && tile_where_made[word] >= newest && pages[tile_where[word] >> 10].cells[tile_where[word] & 1023] == word) {     /* there is one like it */
        Page *q = &pages[tile_where[word] >> 10];
        const int c = tile_where[word] & 1023;
        tile_work += 1;
        const u16 *from = level_at(q, 0, c & 31, c >> 5);
        memcpy(to[0], from, 256);
        memcpy(to[1], from + PAGE * 8, 256);
        for (level = 1; level < PAGE_LEVELS; level++)
            memcpy(level_at(p, level, tx, ty), level_at(q, level, c & 31, c >> 5), 512u >> (level * 2));
    } else {
        tile_work += 8;
        if (blinking.on && bank >= 0x70 && blinking.palettes >> (bank - 0x70) & 1)
            blinks = blinking.color;
        for (i = 0; i < 16; i++)
            sixteen[i] = (int)i == blinks ? as_5551[bank * 16 + i] & ~1 : as_5551[bank * 16 + i];
        {
            const u8 *dots = tile_dots(word, a, flip);
            u16 small[64 + 16 + 4 + 1], *from = small, *next;
            for (j = 0; j < 2; j++) {
                u32 *line = (u32 *)(void *)to[j];
                for (i = 0; i < 128; i += 4, dots += 4, line += 2) {
                    const u32 one = sixteen[dots[0]] | (u32)sixteen[dots[1]] << 16, two = sixteen[dots[2]] | (u32)sixteen[dots[3]] << 16;
                    const u32 m = middle(one, two);
                    line[0] = one, line[1] = two;       /* four dots, two of a row in each: and their middle */
                    small[j * 32 + i / 4] = (u16)middle(m & 0xFFFF, m >> 16);
                }
            }
            /* `small` has its four quarters in order, as the PICA's: so the next sizes come from four that follow each other */
            for (level = 1, i = 64; level < PAGE_LEVELS; level++, i >>= 2) {
                next = from + i;
                memcpy(level_at(p, level, tx, ty), from, i * 2);
                for (j = 0; j < i / 4; j++) {
                    const u16 *four = from + j * 4;
                    const u32 m = middle(four[0] | (u32)four[1] << 16, four[2] | (u32)four[3] << 16);
                    if (level + 1 < PAGE_LEVELS)
                        next[j] = (u16)middle(m & 0xFFFF, m >> 16);
                }
                from = next;
            }
        }
        tile_where[word] = (u32)(p - pages) << 10 | (u32)cell;
        tile_where_made[word] = picture_now;
    }
    p->cells[cell] = (u16)word;
    if (!whole_page) {
        made_at(to[0], 256), made_at(to[1], 256);
        for (level = 1; level < PAGE_LEVELS; level++)
            made_at(level_at(p, level, tx, ty), 512u >> (level * 2));
    }
    tiles_made++;
}

/* The colors of the ground that changed. Mostly it is one that blinks, for thousands of tiles: it isn't in the textures, the
 * PICA puts it there when it draws. Tiles with others are drawn again */
static void ground_look(void)
{
    /* The stages whose ground has such a color. To find it out while the stage is seen means to draw all pages again */
    static const struct { u8 stage, color; u16 palettes; } known[] = { { 1, 10, 0x0F }, { 6, 3, 0x61 } };
    const int dark = !(VREG(0) >> 15);
    u32 any = 0;
    int p, i, k, blinked = 0;

    tiles_made = tiles_waiting = cells_made = tile_work = 0;
    for (p = 0; p < 16; p++)
        any |= ground_changes[p];
    if (stage_number >= 0 && (blinks_due || (dark && any))) {       /* nobody saw the pages yet: those there are begin again */
        memset(&blinking, 0, sizeof blinking);
        for (i = 0; i < (int)(sizeof known / sizeof *known); i++)
            if (known[i].stage == stage_number) {
                const int first = __builtin_ctz(known[i].palettes);
                blinking.on = 1, blinking.color = known[i].color;
                for (p = first; p < 16; p++)
                    if (known[i].palettes >> p & 1 && colors_was[0x700 + p * 16 + blinking.color] == colors_was[0x700 + first * 16 + blinking.color])
                        blinking.palettes |= (u16)(1 << p);
            }
        for (i = 0; i < PAGES; i++)
            pages[i].made = 0;
        memset(tile_where_made, 0, 65536 * 4);
        blinks_due = 0;
        return;
    }
    if (!any)                               /* time passes for the scores only when something changes */
        return;
    if (blinking.on) {                      /* do they still blink together? */
        const u16 now = blinking_color();
        for (p = 0; p < 16; p++)
            if (blinking.palettes >> p & 1) {
                if (SWAP16(colors_was[0x700 + p * 16 + blinking.color]) != now)
                    blinking.palettes &= (u16)~(1 << p);
                else {
                    if (ground_changes[p] >> blinking.color & 1)
                        blinked += palette_tiles[p];
                    ground_changes[p] &= (u16)~(1 << blinking.color);
                }
            }
    }
    {
        int most = 0, color = 0;
        u32 with = 0;
        for (p = 0; p < 16; p++)
            for (k = 0; k < 16; k++)
                if (ground_changes[p] >> k & 1) {
                    int n = 0, q;
                    u32 set = 0;
                    for (q = 0; q < 16; q++)
                        if (ground_changes[q] >> k & 1 && colors_was[0x700 + q * 16 + k] == colors_was[0x700 + p * 16 + k])
                            n += palette_tiles[q], set |= 1u << q;
                    if (n > most)
                        most = n, color = k, with = set;
                }
        /* one that changes for many tiles and again and again */
        for (k = 0; k < 16; k++)
            blink_score[k] = blink_score[k] * 15 / 16 + (blinking.on && k == blinking.color ? blinked : k == color ? most : 0);
        if (most > 300 && blink_score[color] > most * 4 && (!blinking.on || (color != blinking.color && blink_score[color] > blink_score[blinking.color] * 2))) {
            blinking.on = 1;
            blinking.color = color;
            blinking.palettes = (u16)with;
            for (i = 0; i < PAGES; i++)
                pages[i].made = 0;
            memset(tile_where_made, 0, 65536 * 4);
            pages_new_since = picture_now;
            plat_log("color %d of palettes %X blinks for %d tiles", color, (unsigned)with, most);
        }
    }
    for (i = 0; i < PAGES; i++)             /* which of their tiles that are, we ask when they are seen */
        if (pages[i].made)
            for (p = 0; p < 16; p++)
                changes[i][p] |= ground_changes[p] & page_uses[i][p];
}

static u16 sorted_cells[PAGES][1024], sorted_from[PAGES][17];      /* a page's cells by the first four bits */

static void sort_cells(int i)
{
    const u16 *const cells = pages[i].cells;
    int cell, p, n = 0;

    for (p = 0; p < 16; p++) {
        sorted_from[i][p] = (u16)n;
        for (cell = 0; cell < 1024; cell++)
            if (cells[cell] >> 12 == p)
                sorted_cells[i][n++] = (u16)cell;
    }
    sorted_from[i][16] = (u16)n;
}

static void find_dirty(int i)
{
    const u16 *const cells = pages[i].cells;
    const u32 pattern = VREG(0x38), more = (pattern >> 5 & 7) << 4;
    u32 any = 0, cell;
    int p, n;

    for (p = 0; p < 16; p++)
        any |= changes[i][p];
    if (!any)
        return;
    if (((more + ((VREG(0xE6) & 7) << 4)) & 0x70) == 0x70)      /* else the ground doesn't have these colors */
        for (p = 0; p < 16; p++)
            if (changes[i][p])
                for (n = sorted_from[i][p]; n < sorted_from[i][p + 1]; n++) {
                    cell = sorted_cells[i][n];
                    if (changes[i][p] & tile_uses[cells[cell]])
                        dirty[i][cell >> 5] |= 1u << (cell & 31);
                }
    memset(changes[i], 0, sizeof changes[i]);
}

/* Is anything new in the memory this page is made of? */
static int page_changed(int i)
{
    const Page *const p = &pages[i];
    u32 b;
    int k;

    if (vdp2_newest <= p->made)
        return 0;
    for (k = 0; k < 0x800 >> BLOCK2; k++)
        if (vdp2_stamp[(p->base >> BLOCK2) + (u32)k] > p->made)
            return 1;
    for (k = 0; k < (VRAM >> BLOCK2) / 32; k++)
        for (b = page_blocks[i][k]; b; b &= b - 1)
            if (vdp2_stamp[k * 32 + __builtin_ctz(b)] > p->made)
                return 1;
    return 0;
}

u32 pages_new_since;                        /* the stage began, or all pages have to be drawn again */
int vdp_page_ready(u32 base)                /* or there is no room for one more */
{
    int i, room = 0;

    for (i = 0; i < PAGES; i++) {
        if (pages[i].base == base && pages[i].made)
            return 1;
        room |= pages[i].base == ~0u;
    }
    return !room;
}

static u8 page_works[PAGES];

/* A page as it is now; a new one is drawn whole, in one with changes only so many tiles for each picture */
static void page_work(int i)
{
    Page *const p = &pages[i];
    const u32 base = p->base;
    int cell;

    u32 setup = VREG(0x38) << 8 | VREG(0xE6);
    static u32 setup_was;
    if (setup != setup_was) {
        for (cell = 0; cell < PAGES; cell++)
            pages[cell].made = 0;
        memset(tile_where_made, 0, 65536 * 4);
        setup_was = setup;
    }
    if (!p->made) {
        const u16 *const map = (const u16 *)(const void *)at(VDP2_AT + base);
        pages_made++;
        memset(page_uses[i], 0, sizeof page_uses[i]);
        memset(changes[i], 0, sizeof changes[i]);
        memset(page_blocks[i], 0, sizeof page_blocks[i]);
        whole_page = 1;
        for (cell = 0; cell < 1024; cell++) {
            page_uses[i][SWAP16(map[cell]) >> 12] |= (u16)uses(SWAP16(map[cell]));
            draw_tile(p, cell);
            palette_tiles[SWAP16(map[cell]) >> 12] += !p->counted;
        }
        p->counted = 1;
        whole_page = 0;
        made_at(p->dots, PAGE_DOTS * 2);
        sort_cells(i);
        memset(dirty[i], 0, sizeof dirty[i]);
    } else {
        if (page_changed(i)) {
            for (cell = 0; cell < 1024; cell++) {
                const u32 word = r16u(VDP2_AT + base + (u32)cell * 2);
                u32 bank;
                int flip;
                page_uses[i][word >> 12] |= (u16)uses(word);
                if (word != p->cells[cell] || vdp2_stamp[tile_at(word, &bank, &flip) >> BLOCK2] > p->made)
                    draw_tile(p, cell);
            }
            sort_cells(i);
        }
        find_dirty(i);
        for (cell = 0; cell < 32; cell++)
            while (dirty[i][cell]) {
                const int bit = __builtin_ctz(dirty[i][cell]);
                if (tile_work >= WORK_A_PICTURE) {
                    tiles_waiting += __builtin_popcount(dirty[i][cell]);
                    break;
                }
                dirty[i][cell] &= ~(1u << bit);
                draw_tile(p, cell * 32 + bit);
            }
    }
    p->made = picture_now;
}

/* The page is as it should be when the picture is drawn */
Page *vdp_page(u32 base)
{
    Page *p = NULL, *old = &pages[0];
    int i;

    for (i = 0; i < PAGES && !p; i++) {
        if (pages[i].base == base)
            p = &pages[i];
        else if (pages[i].used < old->used)
            old = &pages[i];
    }
    if (!p) {
        p = old;
        if (!p->dots && !(p->dots = plat_linear(PAGE_DOTS * 2)))
            return NULL;
        p->base = base;
        p->made = 0;
        p->counted = 0;
    }
    i = (int)(p - pages);
    if (p->used != picture_now) {
        p->used = picture_now;
        if (render_busy() && page_work_count < PAGES)
            page_works[page_work_count++] = (u8)i;
        else {
            render_idle();
            page_work(i);
        }
    }
    return p;
}

void vdp_work(void)
{
    const int decode_these = decoding_count, cells = celling_count, works = page_work_count;
    int i;

    decoding_count = celling_count = page_work_count = 0;
    for (i = 0; i < decode_these; i++)
        decode_one(&decodings[i]);
    for (i = 0; i < cells; i++)
        cell_one(&cellings[i]);
    for (i = 0; i < works; i++)
        page_work(page_works[i]);
}

void vdp_ahead(void)
{
    int i;

    if (tiles_made && picture_now - pages_new_since >= 100)     /* else there is nothing to do, or the stage begins */
        return;
    for (i = 0; i < 64; i++)
        if (!vdp_page_ready(page_base(0, i & 7, i >> 3))) {
            vdp_page(page_base(0, i & 7, i >> 3));
            break;
        }
}

/* The pages the map has, as many as fit until then: before the stage is seen there is time */
void vdp_prepare(u64 until)
{
    int which, i;

    for (which = 0; which < 2; which++)
        for (i = 0; i < 64; i++) {
            const u32 base = page_base(which, i & 7, i >> 3);
            if (plat_ns() >= until)
                return;
            if (!vdp_page_ready(base))
                vdp_page(base);
        }
}

/* A new stage: other tiles blink */
static void pages_forget(void)
{
    int i;

    for (i = 0; i < PAGES; i++)
        pages[i].base = ~0u, pages[i].made = pages[i].used = 0, pages[i].counted = 0;
    memset(&blinking, 0, sizeof blinking);
    memset(blink_score, 0, sizeof blink_score);
    memset(tile_where_made, 0, 65536 * 4);
    memset(palette_tiles, 0, sizeof palette_tiles);
    memset(dirty, 0, sizeof dirty);
    blinks_due = 1;
}

void vdp_new_stage(void) { pages_forget(); pages_new_since = picture_now; }

/* After loading a state all of the video memory is another's */
void render_state(void)
{
    if (!state_loads())
        return;
    video_written(VDP1_AT, VRAM);
    video_written(VDP2_AT, VRAM);
    all_changed = 1;
    vdp_new_stage();
}

void vdp_start(void)
{
    int i;

    for (i = 0; i < 8; i++)
        spread8[i] = (u8)((i & 1) | (i & 2) << 1 | (i & 4) << 2);
    for (i = 0; i < PART_COUNT; i++)
        for (int y = 0; y < panel_parts[i].high; y++)
            for (int x = 0; x < panel_parts[i].wide; x++)
                part_at[panel_parts[i].screen][panel_parts[i].row + y][panel_parts[i].column + x] = (u8)(i + 1);
    parts_texture = plat_linear(PARTS_WIDE * PARTS_HIGH * 4);
    vdp2_was = calloc(1, VRAM);
    pictures_was = calloc(1, VRAM - PICTURES);
    tile_uses = calloc(65536, 2);
    tile_uses_made = calloc(65536, 4);
    tile_where = calloc(65536, 4);
    tile_where_made = calloc(65536, 4);
    atlas = plat_linear(ATLAS * ATLAS * 2);
    film_texture = plat_linear(FILM_WIDE * FILM_HIGH * 2);
    for (i = 0; i < LAYERS; i++)
        layer_texture[i] = plat_linear(LAYER_WIDE * LAYER_HIGH * 4);
    if (!vdp2_was || !pictures_was || !tile_uses || !tile_uses_made || !tile_where || !tile_where_made || !atlas || !film_texture ||
        !layer_texture[0] || !layer_texture[1] || !parts_texture)
        plat_fail("Not enough memory for the pictures");
    memset(atlas, 0, ATLAS * ATLAS * 2);
    memset(film_texture, 0, FILM_WIDE * FILM_HIGH * 2);
    memset(parts_texture, 0, PARTS_WIDE * PARTS_HIGH * 4);
    made_at(parts_texture, PARTS_WIDE * PARTS_HIGH * 4);
    for (i = 0; i < LAYERS; i++)
        memset(layer_texture[i], 0, LAYER_WIDE * LAYER_HIGH * 4);
    made_at(atlas, ATLAS * ATLAS * 2);
    made_at(film_texture, FILM_WIDE * FILM_HIGH * 2);
    for (i = 0; i < LAYERS; i++)
        made_at(layer_texture[i], LAYER_WIDE * LAYER_HIGH * 4);
    pages_forget();
    atlas_empty();
}
