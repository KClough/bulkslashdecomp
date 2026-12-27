/* Leaves out every second picture of a film, and lets between.c draw it: between FILM [N OUT.ppm]. Says how far that is from
 * the real one (dB, more is better), next to only mixing both, and showing the one before again. N: that one is written:
 * the one before, ours, the real one, the one after */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../src/between.h"
#include "../src/cinepak.h"

static u32 be(const u8 *p) { return (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3]; }
static double differ(const u32 *a, const u32 *b, int n)
{
    double sum = 0;
    int i, k;
    for (i = 0; i < n; i++)
        for (k = 0; k < 24; k += 8) {
            const int d = (int)(a[i] >> k & 255) - (int)(b[i] >> k & 255);
            sum += d * d;
        }
    return sum / n / 3;
}

/* FILM OUT.ppm FIRST COUNT: the pictures between neighbours: the first, half of the way, the second */
static int neighbours(const u8 *d, Cinepak *c, const char *path, int first, int count)
{
    static u32 two[2][BETWEEN_WIDTH * BETWEEN_HEIGHT], made[BETWEEN_WIDTH * BETWEEN_HEIGHT];
    static Between way;
    FILE *o = path ? fopen(path, "wb") : NULL;
    int i, k, n = 0, all = 0, apart = 0, size = c->width * c->height;

    if (o)
        fprintf(o, "P6 %d %d 255\n", c->width * 3, c->height * count);
    for (i = 0; i < (int)be(d + 60) && n <= first + count; i++) {
        const u8 *p = d + 64 + i * 16;
        if (be(p + 8) == 0xFFFFFFFFu)
            continue;
        cinepak_decode(c, d + be(d + 4) + be(p), be(p + 4));
        if (n && differ(two[!(n & 1)], c->full, size) < 0.5)
            continue;                       /* the same again */
        memcpy(two[n & 1], c->full, (size_t)size * 4);
        if (n++ <= first)
            continue;
        between_find(&way, two[n & 1], two[!(n & 1)], c->width, c->height);
        between_make(&way, 0.5f, made);
        all++;
        apart += way.apart;
        for (k = 0; o && k < size * 3; k++) {
            const u32 *which[3] = { two[n & 1], made, two[!(n & 1)] };
            const u32 v = which[k / c->width % 3][k / (c->width * 3) * c->width + k % c->width];
            fputc((int)(v & 255), o), fputc((int)(v >> 8 & 255), o), fputc((int)(v >> 16 & 255), o);
        }
    }
    printf("%d different neighbours, nothing between %d\n", all, apart);
    return 0;
}

int main(int argc, char **argv)
{
    static Cinepak c;
    static Between way;
    FILE *f = argc > 1 ? fopen(argv[1], "rb") : NULL;
    static u8 d[40000000];
    static u32 three[3][BETWEEN_WIDTH * BETWEEN_HEIGHT], made[BETWEEN_WIDTH * BETWEEN_HEIGHT], mixed[BETWEEN_WIDTH * BETWEEN_HEIGHT];
    double all[3] = { 0 }, find = 0, make = 0;
    int i, k, n = 0, count = 0, size, better = 0, apart = 0;

    if (!f || !fread(d, 1, sizeof d, f) || !cinepak_open(&c, (int)be(d + 32), (int)be(d + 28)))
        return 1;
    size = c.width * c.height;
    if (argc > 4)
        return neighbours(d, &c, *argv[2] == '-' ? NULL : argv[2], atoi(argv[3]), atoi(argv[4]));
    for (i = 0; i < (int)be(d + 60); i++) {
        const u8 *p = d + 64 + i * 16;
        double now[3];
        clock_t t;
        if (be(p + 8) == 0xFFFFFFFFu)
            continue;
        cinepak_decode(&c, d + be(d + 4) + be(p), be(p + 4));
        memcpy(three[n % 3], c.full, (size_t)size * 4);
        if (n++ < 2)
            continue;
        {
            const u32 *a = three[n % 3], *real = three[(n + 1) % 3], *b = three[(n + 2) % 3];
            if (differ(a, real, size) < 4 || differ(real, b, size) < 4)
                continue;                   /* it stands still */
            if (argc > 3 && n - 2 != atoi(argv[2]))
                continue;
            t = clock();
            between_find(&way, a, b, c.width, c.height);
            find += (double)(clock() - t);
            t = clock();
            between_make(&way, 0.5f, made);
            make += (double)(clock() - t);
            apart += way.apart;
            for (k = 0; k < size; k++)
                mixed[k] = (a[k] >> 1 & 0x7F7F7F) + (b[k] >> 1 & 0x7F7F7F);
            now[0] = differ(made, real, size), now[1] = differ(mixed, real, size), now[2] = differ(a, real, size);
            better += now[0] < now[2];
            for (k = 0; k < 3; k++)
                all[k] += 10 * log10(65025 / (now[k] + 0.1));
            count++;
            if (argc > 3) {
                const u32 *which[4] = { a, made, real, b };
                FILE *o = fopen(argv[3], "wb");
                fprintf(o, "P6 %d %d 255\n", c.width * 4, c.height);
                for (k = 0; k < size * 4; k++) {
                    const u32 v = which[k / c.width % 4][k / (c.width * 4) * c.width + k % c.width];
                    fputc((int)(v & 255), o), fputc((int)(v >> 8 & 255), o), fputc((int)(v >> 16 & 255), o);
                }
                fclose(o);
                return 0;
            }
        }
    }
    if (count)
        printf("%d pictures: ours %.2f, mixed %.2f, the one before %.2f dB; better than that in %d%%; %.2f ms to find, %.2f to make; %d apart\n", count, all[0] / count,
               all[1] / count, all[2] / count, better * 100 / count, find * 1000 / CLOCKS_PER_SEC / count, make * 1000 / CLOCKS_PER_SEC / count, apart);
    return 0;
}
