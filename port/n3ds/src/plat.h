/* What the 3DS port asks of the machine: plat_3ds.c, or plat_host.c for tests on a computer */
#ifndef PLAT_H
#define PLAT_H
#include <SDL3/SDL.h>
#include "memory.h"

u8 *plat_memory(void);                      /* the Saturn's memory, cleared (base.c) */
u64 plat_ns(void);

/* a worker on another core: plat_work runs one job at a time, plat_wait waits for its end */
typedef struct Worker Worker;
Worker *plat_worker(int core, void (*job)(void *), size_t stack);    /* NULL: do it yourself */
void plat_work(Worker *w, void *what);
void plat_wait(Worker *w);
int plat_busy(Worker *w);

int plat_audio_open(int rate);
s16 *plat_audio_buffer(int samples);        /* where the next stereo samples go; NULL: enough are waiting */
void plat_audio_send(int samples);
int plat_audio_waiting(void);               /* samples */
void plat_audio_pause(int on);
void plat_audio_clear(void);                /* what waits isn't played */

u16 plat_buttons(int state);                /* pressed: the Saturn's bits; state: play_state() */
int plat_events(void);                      /* 0: the program ends */
void plat_show_at(u64 time, int blanks);    /* the picture that was made is shown then */
double plat_since_shown(u64 time);          /* ms, for the logs */
void plat_hold(int blanks, u64 drawing, int later);     /* drawing: so long the PICA will take, or 0 */                  /* before a picture is handed over: not too early */
extern int blanks_late;
void pad_start(void);                       /* pad_3ds.c */
void pad_dark(void);                        /* nothing is on the lower screen */
void pad_lower(void);                       /* it is for the menu now */
void pad_say(const char *text);             /* a word on it, while the game stands still */
void pad_select(void);                      /* SELECT is pressed: the settings */
int plat_menu(void);                        /* one picture of the menu, on the lower screen; 0: the program ends */
void pad_save(const char *name);
void pad_picture(void);                    /* a picture comes there */
void plat_fail(const char *text) __attribute__((noreturn));
void plat_log(const char *format, ...) __attribute__((format(printf, 1, 2)));
#endif
