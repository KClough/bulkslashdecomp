/* A process of its own that makes the sound effects (effects.c). Only handhelds have it: elsewhere they are made bit by bit */
#ifndef MAKER_H
#define MAKER_H
#include "../effects.h"

#ifdef RENDERER_GLES
int maker_start(u32 (*work)(void), const Sample *made);    /* work() makes them there, and gives their sum. 0: no such process */
int maker_done(Sample *to, u32 *sum);                       /* 1, once: they are made, and in `to` */
s16 *maker_room(int id);                                    /* where one is to be made; NULL: there was no process */
void maker_end(void);
#else
static inline int maker_start(u32 (*work)(void), const Sample *made) { (void)work, (void)made; return 0; }
static inline int maker_done(Sample *to, u32 *sum) { (void)to, (void)sum; return 0; }
static inline s16 *maker_room(int id) { (void)id; return NULL; }
static inline void maker_end(void) { }
#endif
#endif
