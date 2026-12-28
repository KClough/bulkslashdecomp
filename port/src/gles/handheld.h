/* A handheld with two screens (Anbernic's RG DS Plus) */
#ifndef HANDHELD_H
#define HANDHELD_H
#include <SDL3/SDL.h>
SDL_Window *window_on_display(int width, int height);
void back_begin(void);
int panel_blank(Uint64 *ago);
#endif
