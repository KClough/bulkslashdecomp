/* What only Android has (android/phone.c): the disc's image comes from the system's file window, and Vulkan drivers can be chosen */
#ifndef PHONE_H
#define PHONE_H

#ifdef __ANDROID__
#define PHONE 1
#endif
#ifndef PHONE
#define PHONE 0
#endif

/* A mobile graphics chip, on Android or in a Linux handheld (cmake -DMOBILE_GPU=ON): the lean shaders, and fewer lines when it is slow */
#if PHONE || defined(MOBILE_GPU)
#define MOBILE 1
#else
#define MOBILE 0
#endif

#if PHONE
#include <SDL3/SDL.h>

enum { DRIVERS = 16, DRIVER_NAME = 49 };

const char *phone_disc(const char *chosen);         /* copies what was chosen, a line each, into the app; the image, or NULL and SDL_GetError() */
void phone_forget_disc(void);                       /* the next start asks again */

int phone_drivers(char names[DRIVERS][DRIVER_NAME]);    /* those that are installed */
const char *phone_driver(void);                     /* the chosen one, "": the phone's own. Another one is used from the next start on */
void phone_driver_choose(const char *name);
void phone_driver_install(void);                    /* opens the system's file window */
int phone_driver_waits(void);                       /* another one is chosen than the one in use */
void phone_start_again(void);                       /* when the game ends, Android starts the app anew */
void phone_end(void);                               /* it ends */
const char *phone_driver_said(void);                /* how that went, or NULL */
void phone_events(void);

void phone_driver_load(void);                       /* before the graphics card is looked for */
void phone_driver_device(void);                     /* now it is */
const char *phone_card(const char *name);           /* what the graphics card is called: other drivers are for Adreno only */
void phone_driver_pauses(void);                     /* until phone_driver_device() a player who leaves doesn't count against it */
void phone_driver_works(void);                      /* pictures are shown */

int phone_full_speed(int on);                       /* the card doesn't save power then, where it can be told. 1: that is new */
int phone_at_full_speed(void);
enum { PART_START, PART_SPRITES, PART_SCREEN, PART_SKY, PART_LIGHT, PART_EFFECTS, PART_END, PARTS };
void phone_time(SDL_GPUDevice *gpu, SDL_GPUCommandBuffer *commands, int part);   /* this part of the picture is drawn: when, by the card's own clock */
void phone_say(char *text, size_t size);            /* for performance.txt */
/* The speed test: the stage's picture with one setting after the other changed, and the card's time for each in log.txt */
void phone_test_start(void);
int phone_test(char *text, size_t size);            /* 1: it runs; text: how far it is */
void phone_test_step(void);                         /* before each picture of the menu */
void phone_test_stop(void);

void phone_shaders_load(SDL_GPUDevice *gpu);        /* what the driver made of them, from the last start */
void phone_shaders_save(SDL_GPUDevice *gpu);
#endif
#endif
