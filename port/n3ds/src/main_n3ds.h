#ifndef MAIN_N3DS_H
#define MAIN_N3DS_H
#include "memory.h"
#include "disc_n3ds.h"
typedef struct {
    int frames, hash, dump, tell, pictures, fast, no_worker;
    int saturn;                             /* no wider picture: as the desktop's --original */
    int select;                             /* tests: SELECT is pressed in this frame */
    int one_screen;                         /* the panels stay on the upper screen */
    const char *states;                     /* tests: s1000:0,l1400:1,... saves and loads at those frames */
    const char *menu;                       /* tests: what is pressed there, see pad_3ds.c */
    const char *keys, *folder, *disc, *wav;
} Options;
extern Options options;
typedef struct { u64 game, game_most, library, sgl, picture, sound, sound_cpu, sound_wait, disc; } Times;   /* ns */
extern Times times;
void options_read(int count, char **args);
void run_game(void);
void state_disc(const void *first_program, u32 size);    /* state_n3ds.c */
#endif
