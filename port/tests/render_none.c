/* No pictures at all: to test the game, and to see how long it takes by itself (cmake -DRENDERER=none) */
#include "../src/main.h"
#include "../src/state.h"

static int waits;

float render_least(void) { return 1; }
int render_waits(void) { return waits; }
void render_stay(void) {}
int render_start(void) { return 1; }
int render_init(SDL_Window *w, int x, int y) { (void)w; (void)x; (void)y; return 1; }
void render_frame(float part) { (void)part; }
void render_again(int on) { (void)on; }
void render_new(void) {}
int render_save(const char *path) { (void)path; return 1; }
void render_end(void) {}
float picture_shape(void) { return 4.0f / 3; }
void render_state(void) {}
int render_picture(u32 *to, int most_wide, int most_high, int *wide, int *high) { (void)to; (void)most_wide; (void)most_high; (void)wide; (void)high; return 0; }
