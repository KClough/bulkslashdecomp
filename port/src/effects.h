/* What effects.c makes of the game's sound effects, for it and gles/maker.c */
#ifndef EFFECTS_H
#define EFFECTS_H
#include "port.h"

enum { EFFECTS = 32, SECONDS = 8 };     /* so long at most */

typedef struct {
    s16 *samples;                       /* left and right */
    int count, done;
} Sample;
#endif
