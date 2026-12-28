/* The Saturn's video memory as textures for the 3DS: what changed, and its pictures as the PICA wants them */
#ifndef VDP_N3DS_H
#define VDP_N3DS_H
#include "memory.h"

#define VDP1_AT 0x05C00000u
#define VDP2_AT 0x05E00000u
#define COLORS_AT 0x05F00000u
#define VREG(n) r16u(0x05F80000u + (n))

/* memory for the GPU; what was written has to leave the cache */
void *plat_linear(size_t size);
void plat_flush(const void *at, size_t size);

extern u32 picture_now;                     /* counts the pictures; a thing made in one is old when what it is of changed later */
void video_written(u32 a, u32 size);        /* by a copy into video memory (sh2.c, gfs.c) */
void vdp_start(void);
void vdp_look(void);                        /* once for each picture: what changed? */

/* ---- VDP1's pictures, all in one texture of 1024 x 1024 RGBA5551 */
enum { ATLAS = 1024, FILM_WIDE = 512, FILM_HIGH = 256 };
extern u16 *atlas, *film_texture;
extern int atlas_used, atlas_starts, atlas_made;
typedef struct { s16 x, y, film; } Spot;    /* film: it is in film_texture */
int vdp1_spot(u32 picture, u32 size, u32 mode, u32 color, Spot *s);     /* 0: there is no room */
void atlas_begin(void);                     /* before the pictures of a frame are asked for */
void atlas_empty(void);
void vdp_flush(void);                       /* what was made goes to the memory */

/* ---- the scroll screens: as seen, in a texture of 1024 x 512 RGBA8 each */
enum { LAYER_WIDE = 1024, LAYER_HIGH = 512, LAYERS = 2 };
extern u32 *layer_texture[LAYERS];
extern int cells_made;
typedef struct { int on, x, y, w, h, priority, mixes; } Layer;    /* x, y: the texture's dot at the picture's top left */
void vdp_layer(int n, Layer *l);

/* ---- the game's panels on the lower screen: parts of the scroll screens, with the names of their characters, as messages can fly
 * over the same places and stay above. Each has a place in a texture of 256 x 128 RGBA8 */
enum { PARTS_WIDE = 256, PARTS_HIGH = 128, PART_COUNT = 11 };
typedef struct { u8 screen, column, row, wide, high; u16 first, last; s16 x, y; u8 at_x, at_y; } Part;   /* x, y: on the lower screen; at: 8 dots each */
extern const Part panel_parts[PART_COUNT];
extern u32 *parts_texture, radar_back;      /* what is behind the radar */
int panels_below(void);                     /* a stage, with its panels on the lower screen */
int vdp_parts(void);                        /* 0: their places hold other things now, someone talks */

/* ---- the turning screens: pages of 512 x 512 dots, RGBA5551 with smaller ones after it. Alpha 0: the color that blinks */
enum { PAGES = 40, PAGE = 512, PAGE_LEVELS = 5 };
typedef struct {
    u32 base;                               /* in VDP2's memory; ~0: free */
    u32 used, made;
    u16 *dots;
    int counted;
    u16 cells[1024];                        /* the map's words that are drawn */
} Page;
extern Page pages[PAGES];
extern int tiles_made, tiles_waiting, pages_made;
u32 page_base(int which, int x, int y);     /* which: 0 the ground, 1 the sky; page x, y of 8 x 8 */
Page *vdp_page(u32 base);
int vdp_page_ready(u32 base);
void vdp_prepare(u64 until);
void vdp_ahead(void);                       /* one more page of the ground, if there is time */
void vdp_work(void);                        /* what had to wait until the PICA was done */
extern u32 pages_new_since;
void vdp_new_stage(void);
u16 blinking_color(void);                   /* RGB555 */
u32 color_8888(u32 number);
#endif
