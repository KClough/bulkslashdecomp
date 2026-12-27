#ifndef BETWEEN_H
#define BETWEEN_H

#include <SDL3/SDL.h>
#include "memory.h"

enum { BETWEEN_WIDTH = 288, BETWEEN_HEIGHT = 208 };         /* the largest */
enum { OTHER_SCENE = 1, TORN };
typedef struct { s16 x, y; } BetweenWay;
typedef struct {
    const u32 *first, *second;              /* 0x00BBGGRR */
    int width, height, apart;               /* apart: nothing is between them */
    SDL_AtomicInt stop, done;               /* stop: it isn't needed any more. done: for who called it */
    BetweenWay ways[BETWEEN_WIDTH * BETWEEN_HEIGHT];    /* from the first to the second, for what is there half of the way */
} Between;

void between_find(Between *to, const u32 *a, const u32 *b, int w, int h);       /* a, b must stay */
void between_make(const Between *w, float part, u32 *to);

#endif
