/* The few things of SDL that the port's shared files use, for the 3DS build (and its test build on a computer). No SDL is linked. */
#ifndef BULKSLASH_COMPAT_SDL_H
#define BULKSLASH_COMPAT_SDL_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef uint8_t Uint8;
typedef uint16_t Uint16;
typedef uint32_t Uint32;
typedef uint64_t Uint64;
typedef int16_t Sint16;
typedef int32_t Sint32;
typedef int64_t Sint64;
typedef struct SDL_Window SDL_Window;
typedef struct SDL_Surface { int w, h; Uint16 *pixels; } SDL_Surface;      /* RGB565 */
typedef struct SDL_Renderer SDL_Renderer;
typedef struct { int x, y, w, h; } SDL_Rect;
typedef struct { float x, y, w, h; } SDL_FRect;
typedef struct SDL_GPUDevice SDL_GPUDevice;
typedef struct SDL_GPUFence SDL_GPUFence;
typedef struct SDL_Gamepad SDL_Gamepad;
typedef Uint64 SDL_FingerID;

/* src/menu.c's events. The buttons are numbered as the 3DS's bits; no keyboard and no mouse ever come */
enum { SDL_EVENT_QUIT = 1, SDL_EVENT_KEY_DOWN, SDL_EVENT_GAMEPAD_BUTTON_DOWN, SDL_EVENT_FINGER_DOWN, SDL_EVENT_FINGER_MOTION, SDL_EVENT_FINGER_UP,
       SDL_EVENT_FINGER_CANCELED, SDL_EVENT_MOUSE_MOTION, SDL_EVENT_MOUSE_BUTTON_DOWN, SDL_EVENT_MOUSE_BUTTON_UP, SDL_EVENT_MOUSE_WHEEL };
enum { SDL_GAMEPAD_BUTTON_SOUTH, SDL_GAMEPAD_BUTTON_EAST, SDL_GAMEPAD_BUTTON_BACK, SDL_GAMEPAD_BUTTON_START, SDL_GAMEPAD_BUTTON_DPAD_RIGHT,
       SDL_GAMEPAD_BUTTON_DPAD_LEFT, SDL_GAMEPAD_BUTTON_DPAD_UP, SDL_GAMEPAD_BUTTON_DPAD_DOWN, SDL_GAMEPAD_BUTTON_WEST = 11 };
typedef enum { SDL_SCANCODE_RETURN = 40, SDL_SCANCODE_ESCAPE, SDL_SCANCODE_BACKSPACE, SDL_SCANCODE_SPACE = 44, SDL_SCANCODE_Z = 29, SDL_SCANCODE_F1 = 58,
       SDL_SCANCODE_F11 = 68, SDL_SCANCODE_DELETE = 76, SDL_SCANCODE_RIGHT = 79, SDL_SCANCODE_LEFT, SDL_SCANCODE_DOWN, SDL_SCANCODE_UP } SDL_Scancode;
enum { SDL_KMOD_ALT = 0x300, SDL_BUTTON_LEFT = 1, SDL_BUTTON_RIGHT = 3, SDL_PIXELFORMAT_RGBA32 = 0, SDL_BLENDMODE_NONE = 0 };
typedef struct SDL_Event {
    Uint32 type;
    struct { SDL_Scancode scancode; int mod; bool repeat; } key;
    struct { int button; } gbutton;
    struct { SDL_FingerID fingerID; float x, y; } tfinger;      /* in dots */
    struct { Uint32 windowID; float x, y; } motion;
    struct { Uint32 windowID; int button; float x, y; } button;
    struct { float y; } wheel;
} SDL_Event;
typedef struct { int type; Uint64 size; } SDL_PathInfo;

#define SDL_min(a, b) ((a) < (b) ? (a) : (b))
#define SDL_max(a, b) ((a) > (b) ? (a) : (b))
#define SDL_clamp(x, a, b) ((x) < (a) ? (a) : (x) > (b) ? (b) : (x))
#define SDL_abs abs
#define SDL_arraysize(a) (sizeof(a) / sizeof((a)[0]))
#define SDL_zeroa(a) memset((a), 0, sizeof(a))
#define SDL_zero(a) memset(&(a), 0, sizeof(a))
#define SDL_snprintf snprintf
#define SDL_strncmp strncmp
#define SDL_strlcpy strlcpy
#define SDL_strchr strchr
#define SDL_strstr strstr
#define SDL_atoi atoi
#define SDL_memcpy memcpy
#define SDL_fabsf fabsf
#define SDL_floorf floorf
#define SDL_strlen strlen
#define SDL_free free
#define SDL_PI_F 3.14159265f

Uint64 SDL_GetTicksNS(void);
Uint64 SDL_GetTicks(void);
static inline SDL_Window *SDL_GetWindowFromID(Uint32 id) { (void)id; return NULL; }
static inline float SDL_GetWindowPixelDensity(SDL_Window *w) { (void)w; return 1; }
static inline bool SDL_OpenURL(const char *url) { (void)url; return false; }
static inline const char *SDL_GetError(void) { return ""; }

/* menu_n3ds.c draws them */
SDL_Surface *SDL_CreateSurface(int w, int h, int format);
SDL_Renderer *SDL_CreateSoftwareRenderer(SDL_Surface *s);
void SDL_SetRenderDrawBlendMode(SDL_Renderer *r, int mode);
void SDL_SetRenderDrawColor(SDL_Renderer *r, Uint8 red, Uint8 green, Uint8 blue, Uint8 alpha);
void SDL_RenderClear(SDL_Renderer *r);
void SDL_RenderFillRect(SDL_Renderer *r, const SDL_FRect *box);
void SDL_RenderRect(SDL_Renderer *r, const SDL_FRect *box);
void SDL_RenderDebugText(SDL_Renderer *r, float x, float y, const char *text);
void SDL_SetRenderClipRect(SDL_Renderer *r, const SDL_Rect *box);
void SDL_RenderPresent(SDL_Renderer *r);
void menu_dots(SDL_Renderer *r, float x, float y, int w, int h, const Uint32 *dots);       /* 0xAABBGGRR */
void *SDL_LoadFile(const char *path, size_t *size);
bool SDL_SaveFile(const char *path, const void *data, size_t size);
bool SDL_RenamePath(const char *from, const char *to);
bool SDL_GetPathInfo(const char *path, SDL_PathInfo *info);
#endif
