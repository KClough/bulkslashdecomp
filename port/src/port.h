/* What the port's own files share */
#ifndef PORT_H
#define PORT_H

#include <stdio.h>
#include "memory.h"
#include "game.h"
#include "sh2.h"

#if defined(__GNUC__)
#define PRINTF_LIKE __attribute__((format(printf, 1, 2)))
#else
#define PRINTF_LIKE
#endif

/* addresses that stand for routines the game calls through the BIOS's tables */
#define HOST_CALLS 0x07B00000u
enum { HOST_NOTHING, HOST_EXIT, HOST_BUP_INIT };    /* the other backup routines follow, in the table's order */

/* base.c */
void memory_init(void);
void memory_forget(void);                           /* all as at the start, for a new one; so do the others: */
void sh2_forget(void);
void gfs_forget(void);
void sgl_forget(void);
void motion_forget(void);
void wide_forget(void);
void far_forget(void);
void movie_forget(void);
void movie_begin(void);
int movie_moves(void);
void movie_at(float blanks);
const u32 *movie_picture(int *width, int *height, int *changed);
void sound_forget(void);
void cheats_forget(void);
void cheats_frame(void);
void set_overlay(const char *file);
extern const Program *overlay;

/* main.c */
void fail(const char *format, ...) PRINTF_LIKE;
void frame_shown(int blanks);                       /* waits until it is time for the next picture */
void wait_blank(void);                              /* lets a 60th of a second go by with nothing new shown */
void quit_game(void);
u32 host_call(u32 which, u32 a, u32 b, u32 c, u32 d);
u16 pad_buttons(void);                              /* as the Saturn's: 0 is pressed */

/* disc.c */
FILE *open_file(const char *path);                  /* to read */
int disc_open(const char *path, char *why, int size);
float disc_ahead(void);                            /* how much of that is done: 1 is all */
void disc_read_ahead(void);                        /* on another thread, for the disc that is played */
void disc_close(void);
int disc_read(u32 sector, void *to);                /* the 2048 bytes of a sector */
int disc_read_raw(u32 sector, void *to);            /* all 2352; 0 if the image hasn't them */
typedef struct {
    char name[16];
    u32 first, size;
} DiscFile;
extern DiscFile disc_files[];
extern int disc_file_count;

/* sgl.c: SGL's variables, from 060FFC00 on */
#define SGL 0x060FFC00u
#define VDP2_REGISTERS 0x060FFCC0u                  /* SGL's copy of them */
void sgl_drain(void);
float seen_from(void);                              /* the distance of the screen the last models were seen on */

/* A sprite or polygon to draw: VDP1's command, but with exact corners */
typedef struct {
    float x[4], y[4], w[4];                         /* on the screen, times w */
    float front;                                    /* what is nearer than this (in w) isn't drawn */
    u16 control, mode, color, picture, size, gouraud;
    u8 window;
    u32 depth, group, number;                       /* what they are sorted by */
    int thing;                                      /* what it is a part of (motion.c), or -1 */
    u8 dull, mark;                                                /* no glow comes from it; and none lies over it */
    u8 hud;                                                       /* it doesn't change with the field of view */
    u8 flat, radar, model, shine;                                 /* a picture on the screen; one that goes with the radar */
    float before_x[4], before_y[4], before_w[4];    /* where it was a frame ago */
} Quad;
typedef struct {
    s16 left, top, right, bottom;
} Window;
extern Quad *quads;                                 /* in the order to draw them in */
extern int quad_count;
extern Window windows[2];
extern int screen_width, screen_height;             /* in VDP1's dots */

/* motion.c: pictures between the game's own */
int moving_model(u32 shape, const float place[3][4], float distance, float middle_x, float middle_y);
int thing_kind(int thing);
int moving_sprite(u32 command, const float at[4], u16 *kind);     /* its place on the screen, its depth, how large */
void motion_find(void);                             /* where all of it was in the frame before */
void motion_next(void);
int motion_cut(void);                               /* nothing leads from the last frame to this one */
void motion_commands(void);                         /* SGL's commands are done with */
enum { NUMBERS = 28 };
typedef struct {
    float at[NUMBERS];                              /* VDP2's rotation parameters, as numbers */
} Turning;
void turning_screens(Turning two[2], float part);
int ground_by_table(const Turning *t, double x, double y, double to[2]);     /* 0: nothing is there, -1: this can't tell */
int sky_seen(const Turning *sky, float part, float *middle, float *horizon);
void direction_of(float x, float y, float z, float to[3]);  /* right, up, forward, as the camera sees it; near: shorter than 1 */
float distance_of(float x, float y, float z);        /* from the camera */
int camera_seen(float to[3][4], float was[3][4], float part);
int ground_seen(float plane[4], float part);         /* the ground in the camera's space: its normal, how far along it */

/* wide.c: more to see than on the Saturn */
extern int stage_number;                            /* 0 to 6 while a stage is played, or -1 */
u32 stage_place(int which);
enum { VIEW_MATRIX, CAMERAS, CAMERA, VIEW_DISTANCE, FAR_FADE, MAP_PARTS, BUILDING_SIZES, BUILDING_HIDDEN, TALK_SCENE,
       SECOND_BATTLE, STAGE, SKY_X, SKY_Y, GROUND_MATRIX, SET_SCREEN, SET_SCREEN_MATRIX,
       PLAYER, PAUSED, OBJECTS, INIT_OBJECTS, NEW_OBJECT, OBJECT_TASK, PLACED_OBJECTS, OBJECT_PLACED, ROOM, STRENGTH,
       NO_NEW_OBJECTS, LOAD_MAP_SQUARE, MAP_MIDDLE_X, MAP_MIDDLE_Z, PLAYER_SHOTS };
int frame_number(void);
int play_state(void);                               /* 0: menus and the like, 1: the player is the robot, 2: the plane */
void wide_frame(void);                              /* once for each of the game's frames */
int wide_extra(void);                               /* how many of VDP1's dots more on each side */
int tall_extra(void);                               /* and above and below */
float zoomed_out(void);                             /* the field of view: so many times as much of the world is in the picture */
int more_to_see(void);                              /* than on the Saturn */
int world_extra(void);                              /* wide_extra() and tall_extra() for the world, in its own dots */
int world_extra_down(void);
float panels_out(void);                             /* 0 to 1: how far the panels have moved to the sides */
void objects_drawn(void);
extern int wide_only;                               /* what is drawn now, the Saturn wouldn't have: not in SGL's count */
int map_is_ours(void);                              /* the game draws its map now, but ours is shown */
s32 ball_seen(u32 place, int radius);              /* is it in the wide picture? How deep, or less than 0 */
int sight(int depth);                               /* how far the picture's corners are at a depth */
void draw_far_objects(void);                        /* far.c */
int farther(void);                                  /* how much farther one sees, in the game's units */

/* gfs.c */
int file_read(int id, u32 offset, void *to, u32 size);      /* any bytes of a file */

/* movie.c */
void movie_sound(s16 *to, int samples);             /* adds a film's sound */

/* sound.c */
int sound_open(void);
int sound_record(const char *path);
void sound_close(void);
void sound_frame(int blanks);                       /* the sound that goes with a picture */
void sound_pause(int on);
void sound_devices(void);   /* after a change of them */
void music_play(u32 sector, u32 count);             /* CD audio */
void music_stop(void);

/* backup.c */
u32 backup_call(u32 which, u32 a, u32 b, u32 c, u32 d);

/* effects.c */
void effect_sent(u32 channel, u32 id, u32 volume);
void effect_sent_from(u32 channel, u32 pan);
void effects_forget(void);
void effects_stop(void);
int effects_are_ours(void);                         /* the driver's are silent */
void effects_frame(float *to, int samples);

#endif
