/* Pictures between two of a film: finds what moved where, and draws it on the way. The films have 15 pictures a second at
 * most, and in many places every second one is only the one before again.
 *
 * Squares of the first one are looked for in the second, and the other way round. Then each dot takes the way that fits it
 * best of those near it, and is put where it is half of the way. What moves otherwise than most of the picture is in front:
 * so a figure stays there, though what is behind it fits in both. Where too little fits nothing is drawn between: another
 * scene, or a flash. */
#include <stdlib.h>
#include "main.h"
#include "between.h"
#if defined(__SSE2__) || defined(_M_X64)
#include <emmintrin.h>
#define FAST 1
#endif

enum { EDGE = 16, LOST = 50, BLOCK = 8, WIDE = BETWEEN_WIDTH / BLOCK, HIGH = BETWEEN_HEIGHT / BLOCK, LEVELS = 3, DOTS = BETWEEN_WIDTH * BETWEEN_HEIGHT };
typedef struct {
    int w, h, row;
    u8 *dots;                               /* the edge's dots go on all around */
    u8 room[(BETWEEN_WIDTH + EDGE * 2) * (BETWEEN_HEIGHT + EDGE * 2)];
} Gray;

/* of the one that is looked at now; between_find() is not used twice at once */
static Gray grays[2][LEVELS];               /* how bright: as it is, half and a quarter as large */
static BetweenWay blocks[2][HIGH][WIDE];    /* from each one to the other */
static BetweenWay ways[2][DOTS];
static u8 off[2][DOTS];                     /* how badly that fits */
static int scores[DOTS];
static int width, height, wide, high;

static void set_size(Gray *g, int w, int h)
{
    g->w = w;
    g->h = h;
    g->row = w + EDGE * 2;
    g->dots = g->room + EDGE * g->row + EDGE;
}

static void go_on(Gray *g)
{
    int y;

    for (y = 0; y < g->h; y++) {
        u8 *p = g->dots + y * g->row;
        memset(p - EDGE, p[0], EDGE);
        memset(p + g->w, p[g->w - 1], EDGE);
    }
    for (y = 1; y <= EDGE; y++) {
        memcpy(g->dots - y * g->row - EDGE, g->dots - EDGE, (size_t)g->row);
        memcpy(g->dots + (g->h - 1 + y) * g->row - EDGE, g->dots + (g->h - 1) * g->row - EDGE, (size_t)g->row);
    }
}

static void make_grays(Gray *g, const u32 *from)
{
    int i, x, y;

    set_size(g, width, height);
    for (y = 0; y < height; y++)
        for (x = 0; x < width; x++, from++)
            g->dots[y * g->row + x] = (u8)(((*from & 255) * 5 + (*from >> 8 & 255) * 9 + (*from >> 16 & 255) * 2) >> 4);
    go_on(g);
    for (i = 1; i < LEVELS; i++) {
        const Gray *b = &g[i - 1];
        set_size(&g[i], b->w / 2, b->h / 2);
        for (y = 0; y < g[i].h; y++)
            for (x = 0; x < g[i].w; x++) {
                const u8 *p = b->dots + y * 2 * b->row + x * 2;
                g[i].dots[y * g[i].row + x] = (u8)((p[0] + p[1] + p[b->row] + p[b->row + 1] + 2) >> 2);
            }
        go_on(&g[i]);
    }
}

/* The dots from so many left of and above a place on. Far outside all are as at the edge */
static const u8 *around(const Gray *g, int x, int y, int size)
{
    return g->dots + (SDL_clamp(y, -size, g->h + size) - size) * g->row + SDL_clamp(x, -size, g->w + size) - size;
}

/* How different so many dots in a row are: 5, 8 or 12 */
static int row_differs(const u8 *p, const u8 *q, int count)
{
#ifdef FAST
    __m128i a, b;
    if (count == 5) {
        u64 v, w;
        memcpy(&v, p, 8);
        memcpy(&w, q, 8);
        a = _mm_cvtsi64_si128((long long)(v << 24));
        b = _mm_cvtsi64_si128((long long)(w << 24));
        return _mm_cvtsi128_si32(_mm_sad_epu8(a, b));
    }
    a = _mm_loadl_epi64((const __m128i *)(const void *)p);
    b = _mm_loadl_epi64((const __m128i *)(const void *)q);
    if (count == 12) {
        int v, w;
        memcpy(&v, p + 8, 4);
        memcpy(&w, q + 8, 4);
        a = _mm_unpacklo_epi64(a, _mm_cvtsi32_si128(v));
        b = _mm_unpacklo_epi64(b, _mm_cvtsi32_si128(w));
        a = _mm_sad_epu8(a, b);
        return _mm_cvtsi128_si32(a) + _mm_cvtsi128_si32(_mm_srli_si128(a, 8));
    }
    return _mm_cvtsi128_si32(_mm_sad_epu8(a, b));
#else
    int i, sum = 0;

    for (i = 0; i < count; i++)
        sum += abs(p[i] - q[i]);
    return sum;
#endif
}

/* How different a place is in both, if it moves by so much: 0 to 255 for each dot, times 16. size: half of the square's */
static int differs(int from, int level, int cx, int cy, int mx, int my, int size)
{
    const Gray *a = &grays[from][level];
    const u8 *p = around(a, cx, cy, size), *q = around(&grays[!from][level], cx + mx, cy + my, size);
    int y, sum = 0;

    for (y = 0; y < size * 2; y++, p += a->row, q += a->row)
        sum += row_differs(p, q, size * 2);
    return sum * 16 / (size * size * 4);
}

static int far_from(BetweenWay v, BetweenWay w) { return abs(v.x - w.x) + abs(v.y - w.y); }

static void find_blocks(int from, SDL_AtomicInt *stop)
{
    BetweenWay (*moves)[WIDE] = blocks[from];
    int x, y, i, j, level;

    memset(blocks[from], 0, sizeof blocks[from]);
    for (level = LEVELS - 1; level >= 0; level--) {
        const int reach = level == LEVELS - 1 ? 10 : 1, size = level == 0 ? 6 : 4;
        for (y = 0; y < high && !SDL_GetAtomicInt(stop); y++)
            for (x = 0; x < wide; x++) {
                const int cx = (x * BLOCK + BLOCK / 2) >> level, cy = (y * BLOCK + BLOCK / 2) >> level;
                BetweenWay best = { 0, 0 }, tries[6], v;
                int least = differs(from, level, cx, cy, 0, 0, size) - 12, n = 0;       /* rather nothing moves */
                tries[n++] = moves[y][x];
                if (x)
                    tries[n++] = moves[y][x - 1];
                if (y)
                    tries[n++] = moves[y - 1][x];
                if (y && x + 1 < wide)
                    tries[n++] = moves[y - 1][x + 1];
                if (level < LEVELS - 1 && x + 1 < wide)
                    tries[n++] = moves[y][x + 1];
                if (level < LEVELS - 1 && y + 1 < high)
                    tries[n++] = moves[y + 1][x];
                for (i = 0; i < n; i++) {
                    const int d = differs(from, level, cx, cy, tries[i].x, tries[i].y, size);
                    if (d < least)
                        least = d, best = tries[i];
                }
                v = best;
                for (j = -reach; j <= reach; j++)
                    for (i = -reach; i <= reach; i++) {
                        const BetweenWay t = { (s16)(v.x + i), (s16)(v.y + j) };
                        const int cost = (far_from(t, v) << level) + (x ? SDL_min(far_from(t, moves[y][x - 1]) << level, 24) : 0);
                        int d;
                        if (cost / 2 >= least)
                            continue;
                        d = differs(from, level, cx, cy, t.x, t.y, size) + cost / 2;
                        if (d < least)
                            least = d, best = t;
                    }
                moves[y][x] = best;
            }
        if (level)
            for (y = 0; y < high; y++)
                for (x = 0; x < wide; x++)
                    moves[y][x].x *= 2, moves[y][x].y *= 2;
    }
}

/* The way most of the picture goes */
static BetweenWay most_go(int from)
{
    static int counts[2][512];
    BetweenWay v = { 0, 0 };
    int i, x, y;

    SDL_zeroa(counts);
    for (y = 0; y < high; y++)
        for (x = 0; x < wide; x++) {
            counts[0][blocks[from][y][x].x & 511]++;
            counts[1][blocks[from][y][x].y & 511]++;
        }
    for (i = 0; i < 512; i++) {
        if (counts[0][i] > counts[0][v.x & 511])
            v.x = (s16)(i < 256 ? i : i - 512);
        if (counts[1][i] > counts[1][v.y & 511])
            v.y = (s16)(i < 256 ? i : i - 512);
    }
    return v;
}

/* Each dot goes the way of its own square or of one beside it: things don't end where squares do */
static void find_dots(int from, BetweenWay all)
{
    const Gray *a = &grays[from][0], *b = &grays[!from][0];
    int x, y, i, k, n;

    for (y = 0; y < height; y++)
        for (x = 0; x < width; x++) {
            const int row = y / BLOCK, column = x / BLOCK, down = y % BLOCK < BLOCK / 2 ? -1 : 1, right = x % BLOCK < BLOCK / 2 ? -1 : 1;
            const int row2 = SDL_clamp(row + down, 0, high - 1), column2 = SDL_clamp(column + right, 0, wide - 1);
            const BetweenWay tries[6] = { all, { 0, 0 }, blocks[from][row][column], blocks[from][row][column2], blocks[from][row2][column], blocks[from][row2][column2] };
            int least = 1 << 20;
            for (k = 0; k < 6; k++) {
                const u8 *p, *q;
                int d = k ? 75 : 0;         /* three for each dot */
                for (i = 0; i < k && far_from(tries[i], tries[k]); i++) ;
                if (i < k)
                    continue;
                p = around(a, x, y, 2);
                q = around(b, x + tries[k].x, y + tries[k].y, 3) + b->row + 1;      /* 3: five dots are one more than twice 2 */
                for (n = 0; n < 5; n++, p += a->row, q += b->row)
                    d += row_differs(p, q, 5);
                if (d < least) {
                    least = d;
                    ways[from][y * width + x] = tries[k];
                }
            }
            off[from][y * width + x] = (u8)SDL_min(least / 25, 255);
        }
}

/* Each dot goes as most of those around it: a figure has no holes, and nothing flies off alone */
static void calm(Between *to, int apart)
{
    static BetweenWay was[DOTS];
    int x, y, i, k;

    memcpy(was, to->ways, (size_t)(width * height) * sizeof *was);
    for (y = 0; y < height; y++)
        for (x = 0; x < width; x++) {
            BetweenWay near[9];
            int least = 1 << 20, same = 1;
            for (i = 0; i < 9; i++) {
                near[i] = was[SDL_clamp(y + (i / 3 - 1) * apart, 0, height - 1) * width + SDL_clamp(x + (i % 3 - 1) * apart, 0, width - 1)];
                same &= !far_from(near[i], near[0]);
            }
            if (same && !far_from(near[0], was[y * width + x]))
                continue;
            for (i = 0; i < 9; i++) {
                int sum = i == 4 ? -4 : 0;
                for (k = 0; k < 9; k++)
                    sum += SDL_min(far_from(near[i], near[k]), 16);
                if (sum < least)
                    least = sum, to->ways[y * width + x] = near[i];
            }
        }
}

/* 0 to 200: how much darker or brighter one is as a whole */
static int other_light(void)
{
    int counts[2][16] = { { 0 } }, i, sum = 0;

    for (i = 0; i < width * height; i++) {
        counts[0][grays[0][0].dots[i / width * grays[0][0].row + i % width] >> 4]++;
        counts[1][grays[1][0].dots[i / width * grays[1][0].row + i % width] >> 4]++;
    }
    for (i = 0; i < 16; i++)
        sum += abs(counts[0][i] - counts[1][i]);
    return sum * 100 / (width * height);
}

/* A picture's color between four dots; x, y in 256ths of a dot. Two colors at once in each number */
static void look(const Between *w, const u32 *from, int x, int y, u32 *rb, u32 *g)
{
    int right, down;
    u32 fx, fy, a, b, c, d;

    x = SDL_clamp(x, 0, (w->width - 1) * 256);
    y = SDL_clamp(y, 0, (w->height - 1) * 256);
    from += (y >> 8) * w->width + (x >> 8);
    right = x >> 8 < w->width - 1;
    down = y >> 8 < w->height - 1 ? w->width : 0;
    fx = (u32)(x & 255) >> 4;
    fy = (u32)(y & 255) >> 4;
    a = from[0], b = from[right], c = from[down], d = from[down + right];
    *rb = ((a & 0xFF00FF) * (16 - fx) + (b & 0xFF00FF) * fx) / 16 & 0xFF00FF;
    *rb = (*rb * (16 - fy) + (((c & 0xFF00FF) * (16 - fx) + (d & 0xFF00FF) * fx) / 16 & 0xFF00FF) * fy) / 16 & 0xFF00FF;
    *g = (((a >> 8 & 255) * (16 - fx) + (b >> 8 & 255) * fx) * (16 - fy) + ((c >> 8 & 255) * (16 - fx) + (d >> 8 & 255) * fx) * fy) / 256;
}

/* part: 0 is the first one, 1 the second */
void between_make(const Between *w, float part, u32 *to)
{
    const int t = (int)(part * 256);
    int x, y;

    if (t <= 0 || t >= 256 || w->apart) {
        memcpy(to, t < 256 ? w->first : w->second, (size_t)(w->width * w->height) * sizeof *to);
        return;
    }
    for (y = 0; y < w->height; y++)
        for (x = 0; x < w->width; x++) {
            const int at = y * w->width + x;
            const BetweenWay v = w->ways[at];
            u32 rb, g, rb2, g2;
            if (!v.x && !v.y) {
                const u32 a = w->first[at], b = w->second[at];
                rb = a & 0xFF00FF, g = a >> 8 & 255, rb2 = b & 0xFF00FF, g2 = b >> 8 & 255;
            } else {
                look(w, w->first, x * 256 - v.x * t, y * 256 - v.y * t, &rb, &g);
                look(w, w->second, x * 256 + v.x * (256 - t), y * 256 + v.y * (256 - t), &rb2, &g2);
            }
            rb = (rb * (u32)(256 - t) + rb2 * (u32)t) >> 8 & 0xFF00FF;
            g = (g * (u32)(256 - t) + g2 * (u32)t) >> 8;
            to[at] = rb | g << 8;
        }
}

/* So many dots of what moves by itself are not where they should be half of the way: a figure is torn */
static int lost(const Between *to, BetweenWay all)
{
    static u32 made[DOTS];
    const u32 *const both[2] = { to->first, to->second };
    int from, x, y, k, n = 0;

    between_make(to, 0.5f, made);
    for (from = 0; from < 2; from++)
        for (y = 0; y < height; y++)
            for (x = 0; x < width; x++) {
                const BetweenWay v = ways[from][y * width + x];
                const BetweenWay turned = { (s16)-v.x, (s16)-v.y };
                const int px = x + v.x / 2, py = y + v.y / 2;
                int d = 0;
                if ((far_from(from ? turned : v, all) < 4 && off[from][y * width + x] <= 16) || px < 0 || py < 0 || px >= width || py >= height)
                    continue;
                for (k = 0; k < 24; k += 8)
                    d += abs((int)(both[from][y * width + x] >> k & 255) - (int)(made[py * width + px] >> k & 255));
                n += d > 90;
            }
    return n / 2;
}

void between_find(Between *to, const u32 *a, const u32 *b, int w, int h)
{
    enum { NONE = -1000000 };
    static u8 taken[DOTS];
    BetweenWay all;
    long sum = 0;
    int from, x, y, i, bad = 0;

    to->first = a;
    to->second = b;
    to->width = width = w;
    to->height = height = h;
    wide = w / BLOCK;
    high = h / BLOCK;
    make_grays(grays[0], a);
    make_grays(grays[1], b);
    for (from = 0; from < 2; from++) {
        find_blocks(from, &to->stop);
        if (SDL_GetAtomicInt(&to->stop)) {
            to->apart = 1;
            return;
        }
        find_dots(from, most_go(from));
        for (i = 0; i < w * h; i++) {
            sum += off[from][i];
            bad += off[from][i] > 24;
        }
    }
    to->apart = sum > 12L * 2 * w * h || (sum > 5L * 2 * w * h && other_light() > 40) ? OTHER_SCENE : 0;
    if (to->apart)
        return;
    all = most_go(0);
    for (i = 0; i < w * h; i++)
        scores[i] = NONE;
    for (from = 0; from < 2; from++)
        for (y = 0; y < h; y++)
            for (x = 0; x < w; x++) {
                const int at = y * w + x;
                BetweenWay v = ways[from][at];
                int px, py, score;
                if (from)
                    v.x = (s16)-v.x, v.y = (s16)-v.y;
                px = from ? x - v.x + (v.x >> 1) : x + (v.x >> 1);
                py = from ? y - v.y + (v.y >> 1) : y + (v.y >> 1);
                if (px < 0 || py < 0 || px >= w || py >= h)
                    continue;
                score = off[from][at] > 40 ? NONE + 1 : SDL_min(far_from(v, all), 32) * 2 - off[from][at];
                if (score > scores[py * w + px]) {
                    scores[py * w + px] = score;
                    to->ways[py * w + px] = v;
                }
            }
    for (i = 0; i < w * h; i++)             /* nothing came here: what is beside it, rather what is behind */
        taken[i] = scores[i] != NONE;
    for (y = 0; y < h; y++)
        for (x = 0; x < w; x++) {
            const int at = y * w + x;
            int left, right;
            if (taken[at])
                continue;
            for (left = x; left >= 0 && !taken[y * w + left]; left--) ;
            for (right = x; right < w && !taken[y * w + right]; right++) ;
            if (left < 0 && right >= w)
                to->ways[at] = all;
            else if (left < 0 || (right < w && far_from(to->ways[y * w + right], all) < far_from(to->ways[y * w + left], all)))
                to->ways[at] = to->ways[y * w + right];
            else
                to->ways[at] = to->ways[y * w + left];
        }
    calm(to, 3);
    calm(to, 2);
    calm(to, 1);
    calm(to, 1);
    to->apart = lost(to, all) > w * h / LOST ? TORN : 0;
}
