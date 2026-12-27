#ifndef CINEPAK_H
#define CINEPAK_H

#include "memory.h"

enum { CINEPAK_STRIPS = 8 };
typedef struct {
    u16 color[4];                           /* for the four dots of a square, as the Saturn has them */
    u32 full[4];                            /* 0x00BBGGRR: all of the color */
} CinepakEntry;
typedef struct {
    int width, height;
    u16 *dots;                              /* the picture, which the next one changes parts of */
    u32 *full;                              /* the same with all of the colors */
    CinepakEntry books[CINEPAK_STRIPS][2][256]; /* for each strip: of 4 by 4 dots with one entry, and with four */
} Cinepak;

int cinepak_open(Cinepak *c, int width, int height);
void cinepak_close(Cinepak *c);
int cinepak_decode(Cinepak *c, const u8 *data, u32 size);      /* 0: damaged */

#endif
