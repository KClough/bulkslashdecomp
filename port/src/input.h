/* The player's keys, mouse buttons and pad, and which button of the Saturn's pad each of them is */
#ifndef INPUT_H
#define INPUT_H

#include <stdio.h>
#include <SDL3/SDL.h>
#include "port.h"

enum { MOUSE = 1000, WHEEL = 1100, PAD = 2000, AXIS = 2100, CODES = 2200 };
enum { BUTTONS = 13, SLOTS = 3, PAD_SLOT = 2 };     /* for each button two keys or mouse buttons, and one of the pad */
extern const char *const button_names[BUTTONS], *const button_keys[BUTTONS], *const button_helps[BUTTONS];
extern int bound[BUTTONS][SLOTS];                   /* what input_code gives; 0: nothing */

void input_defaults(void);
void input_modern_pad(void);                        /* only the pad's; keys and mouse stay */
void input_event(const SDL_Event *e);               /* pads that come and go, the mouse's wheel */
u16 input_buttons(int playing);                     /* 1 is pressed; playing: see play_state() */
int input_code(const SDL_Event *e, int *pad);       /* what was pressed, or 0; pad: 1 if on a pad */
void input_bind(int button, int slot, int code);    /* and takes it from the button that had it */
int input_code_of(const char *name);                /* the same names, or a key's own; -1: there is none */
const char *input_name(int code);                   /* 8 letters at most */
int input_pad(void);                                /* is there one? */
void input_pad_way(int *x, int *y);                 /* where its cross or left stick points: -1, 0 or 1 each, not both */
void input_log_held(int buttons);                   /* to the log: what the player holds */
void input_close(void);
void input_new_defaults(void);
void input_defaults_all(void);                       /* with the mouse's, if it steers */
void input_mouse_buttons(void);                      /* gives the mouse's buttons something to do, if none has */
#ifdef BULKSLASH_N3DS
void input_style(void);                             /* settings.control_style changed: the buttons too, unless the player chose own ones */
#endif
int same_word(const char *a, const char *b);

/* mouse.c */
void mouse_capture(SDL_Window *w);
void mouse_moved(const SDL_Event *e);
void mouse_drag(float x, float y);                  /* a finger does the same */
u16 mouse_buttons(int playing, u16 others);         /* others: what else is pressed */

/* rumble.c */
void rumble_effect(u32 id, u32 place);              /* the game asked for this sound */
void rumble_frame(void);
void input_rumble(float low, float high, int milliseconds);     /* in input.c: the motors, 0 to 1 */

#endif
