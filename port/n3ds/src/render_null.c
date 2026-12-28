#include "render_n3ds.h"
void render_start(void) { }
void render_picture(int blanks) { (void)blanks; }
void render_save(const char *folder, int number) { (void)folder; (void)number; }
void render_end(void) { }
const char *render_says(void) { return ""; }
void render_rest(void) { }
int render_small(u32 *to, int most_wide, int most_high, s32 *wide, s32 *high) { (void)to; (void)most_wide; (void)most_high; (void)wide; (void)high; return 0; }
