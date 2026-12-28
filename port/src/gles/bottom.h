/* The second screen of a handheld (Anbernic's RG DS Plus): the game's panels are drawn there */
#ifndef BOTTOM_H
#define BOTTOM_H
#include <SDL3/SDL.h>
#include <GLES3/gl3.h>
void bottom_begin(SDL_Window *window);          /* with BULKSLASH_BOTTOM: the display's name; "picture": only for tests */
int bottom_there(void);
GLuint bottom_frame(int *width, int *height);   /* to draw the next picture in, its first row at the top */
void bottom_done(void);                         /* it is drawn: bottom_show() hands it over after the other screen's */
void bottom_show(void);
void bottom_end(void);
#endif
