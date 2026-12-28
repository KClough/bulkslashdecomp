#ifndef RENDER_N3DS_H
#define RENDER_N3DS_H
void render_start(void);
void render_picture(int blanks);                  /* what the game's memory and the quads say now */
void render_save(const char *folder, int number);
void render_end(void);
void render_rest(void);
int render_small(u32 *to, int most_wide, int most_high, s32 *wide, s32 *high);      /* 0: there is none */
const char *render_last(void);
int render_busy(void);                      /* the PICA still draws the last picture: what that one uses can't change yet */
void render_idle(void);                     /* waits until it is done, and does what waited for it */
const char *render_says(void);              /* for the log */
#endif
