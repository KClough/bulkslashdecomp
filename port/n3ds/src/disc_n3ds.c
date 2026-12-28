/* In place of src/disc.c: the disc as .cue and .bin, or .iso, in port/n3ds's folder on the SD card. Files are read in long
 * runs: the card is slow for each call, not for each byte. The game reads one sector after the other, so what follows
 * is read with it. The music is read by the sound's thread: it has its own file. */
#include "main.h"
#include "plat.h"
#include "disc_n3ds.h"

enum { RAW = 2352, DATA = 2048, RUN = 32 };

DiscFile disc_files[64];
int disc_file_count;
static FILE *image, *sound_image;
static int step, skip;
static u8 *run;                         /* the last sectors read */
static u32 run_from = ~0u, run_count, wanted_next, length;
u64 disc_ns;                            /* spent reading */

FILE *open_file(const char *path) { return fopen(path, "rb"); }

int disc_read(u32 sector, void *to)
{
    if (sector < run_from || sector - run_from >= run_count) {
        const u64 from = plat_ns();
        const u32 count = sector == wanted_next ? RUN : 8;
        if (sector >= length || fseek(image, (long)sector * step, SEEK_SET))
            return 0;
        run_count = (u32)(fread(run, 1, (size_t)(count * (u32)step), image) / (size_t)step);
        run_from = sector;
        wanted_next = sector + run_count;
        disc_ns += plat_ns() - from;
        if (!run_count)
            return 0;
    }
    memcpy(to, run + (sector - run_from) * (u32)step + skip, DATA);
    return 1;
}

int disc_read_raw(u32 sector, void *to)
{
    if (step != RAW || !sound_image)
        return 0;
    if (ftell(sound_image) != (long)sector * RAW && fseek(sound_image, (long)sector * RAW, SEEK_SET))
        return 0;
    return fread(to, 1, RAW, sound_image) == RAW;
}

static u32 little(const u8 *p) { return p[0] | p[1] << 8 | p[2] << 16 | (u32)p[3] << 24; }

/* The game's files are all in the root folder */
static int read_folder(void)
{
    u8 d[DATA];
    u32 first, size, s, p;

    if (!disc_read(16, d) || memcmp(d + 1, "CD001", 5))
        return 0;
    first = little(d + 158);
    size = little(d + 166);
    disc_file_count = 0;
    for (s = 0; s * DATA < size; s++) {
        if (!disc_read(first + s, d))
            return 0;
        for (p = 0; p + 48 <= DATA && d[p] && disc_file_count < 64; p += d[p]) {
            DiscFile *f = &disc_files[disc_file_count++];   /* the folder itself and the one above too: the game counts them */
            int i;
            for (i = 0; i < d[p + 32] && i < 15 && d[p + 33 + i] != ';'; i++)
                f->name[i] = (char)d[p + 33 + i];
            f->name[i] = 0;
            f->first = little(d + p + 2);
            f->size = little(d + p + 10);
        }
    }
    return 1;
}

/* The .bin or .iso itself: port/n3ds/tools make one .bin of all tracks */
int disc_open(const char *path, char *why, int size)
{
    u8 head[16];
    int i, k;

    disc_close();
    image = fopen(path, "rb");
    sound_image = fopen(path, "rb");
    if (!image || !sound_image) {
        snprintf(why, (size_t)size, "%s\ncan't be opened", path);
        return 0;
    }
    setvbuf(image, NULL, _IONBF, 0);
    setvbuf(sound_image, malloc(16 * RAW), _IOFBF, 16 * RAW);
    if (!run)
        run = malloc(RUN * RAW);
    if (!run || fread(head, 1, 12, image) != 12) {
        snprintf(why, (size_t)size, "%s\ncan't be read", path);
        return 0;
    }
    step = RAW, skip = 16;
    if (head[0] || head[1] != 0xFF || head[11])
        step = DATA, skip = 0;
    fseek(image, 0, SEEK_END);
    length = (u32)(ftell(image) / step);
    run_from = ~0u, run_count = 0;
    if (!read_folder()) {
        snprintf(why, (size_t)size, "%s\nis not an image of the disc", path);
        return 0;
    }
    for (k = 0; k < program_count; k++) {
        for (i = 0; programs[k].file && i < disc_file_count && strcmp(disc_files[i].name, programs[k].file); i++)
            ;
        if (programs[k].file && i == disc_file_count) {
            snprintf(why, (size_t)size, "%s\nis another game's disc", path);
            return 0;
        }
    }
    return 1;
}

void disc_read_ahead(void) { }

void disc_close(void)
{
    if (image)
        fclose(image);
    if (sound_image)
        fclose(sound_image);
    image = sound_image = NULL;
}
