/* Save states: the whole game at one frame, in a file. See docs/STATES.md */
#ifndef STATE_H
#define STATE_H

#include "memory.h"

/* The game's C stack is a part of its state, so it has a stack of its own at a place that never changes. For that state.c needs a
 * few lines of assembly for each system. Elsewhere (Visual C++, 32 bits) there are no states, and all else is as it was. */
#ifndef STATES
#ifdef __3DS__                          /* port/n3ds/src/state_n3ds.c */
#define STATES 1
#elif (defined __linux__ && (defined __aarch64__ || defined __x86_64__)) || (defined _WIN32 && defined __GNUC__ && defined __x86_64__)
#define STATES 1
#else
#define STATES 0
#endif
#endif

/* ---- for main.c ---- */
enum { LEFT_QUIT = 1, LEFT_RESTART };
int state_run(void (*game)(void));      /* runs it until it calls state_leave(); what that said */
void state_leave(int why);
/* The game wants something that isn't its own: work(number) runs on the program's stack. All that uses the window, the graphics
 * card, or on Android Java has to: they look at the stack. What is given to it isn't in a state, unless it is kept */
void state_host(void (*work)(int), int number);
int state_point(void);                  /* once a frame, in such work; what was asked for is done here. 1: the menu is to be shown
                                         * again, 0: the game goes on, maybe elsewhere */
void *state_memory(size_t size);        /* the game's memory, at its place; NULL: that can't be had */

/* ---- for the menu ---- */
enum { STATE_SLOTS = 6, STATE_WIDE = 68, STATE_HIGH = 40 };
enum { STATE_EMPTY, STATE_GOOD, STATE_OTHER, STATE_BROKEN };     /* OTHER: of another version of the program, or another disc */
typedef struct {
    int is;
    char where[16], when[20];
    int wide, high;
    u32 dots[STATE_WIDE * STATE_HIGH];  /* 0xAABBGGRR */
} StateSlot;
int states_work(void);
const StateSlot *state_slot(int n);
void state_look(void);                  /* reads what the slots are */
void state_ask(int save, int n);        /* at the next state_point() */
const char *state_said(void);           /* how that went, or "" */

/* ---- for the files that have something to keep: each has a routine that names it, for saving and for loading ---- */
void state_keep(void *what, size_t size);
int state_loads(void);                  /* what was kept is back now: make again what follows from it */
#define KEEP(x) state_keep(&(x), sizeof(x))

void base_state(void);
void main_state(void);
void sh2_state(void);
void sgl_state(void);
void motion_state(void);
void wide_state(void);
void far_state(void);
void cheats_state(void);
void gfs_state(void);
void scsp_state(void);
void sound_state(void);
void effects_state(void);
void movie_state(void);
void backup_state(void);
void rumble_state(void);
void room_state(void);
void mouse_state(void);
void render_state(void);
#ifndef BULKSLASH_N3DS
int render_picture(u32 *to, int most_wide, int most_high, int *wide, int *high);    /* the last picture, made small */
#endif
#ifdef PILOT
void pilot_state(void);
#endif

#endif
