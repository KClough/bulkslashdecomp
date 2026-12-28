/* The controls on the screen */
#ifndef TOUCH_H
#define TOUCH_H

#include <SDL3/SDL.h>
#include "port.h"

typedef struct { int image, x, y, size; } TouchPart;
enum { TOUCH_PARTS = 10, TOUCH_IMAGES = 51 };

void touch_begin(SDL_Window *w);            /* the game begins: from now on they are there */
void touch_screen(int w, int h);            /* before the others */
int touch_event(const SDL_Event *e);
void touch_at(const SDL_Event *e, float *x, float *y);
void touch_let_go(void);
int touch_place(const SDL_Event *e);        /* a finger puts the buttons elsewhere; 1: it came down on none and went up */
u16 touch_buttons(int playing);             /* 1 is pressed; playing: see play_state() */
int touch_steers(void);                     /* a finger turns the machine: mouse.c */
int touch_parts(TouchPart *parts);          /* what to draw now, in the screen's dots; how many */
int touch_version(void);                    /* another one: all images are old */
SDL_Surface *touch_image(int image, int size);

#endif
