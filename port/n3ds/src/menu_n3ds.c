/* What src/menu.c needs: SDL's few ways to draw, into a picture of the lower screen, and which of the 3DS's buttons is which of the
 * Saturn's, as src/input.c has it for a computer. */
#include <3ds.h>
#include "main.h"
#include "input.h"
#include "touch.h"

/* ---- drawing ---- */

struct SDL_Renderer { SDL_Surface *on; SDL_Rect clip; Uint16 color; };

SDL_Surface *SDL_CreateSurface(int w, int h, int format)
{
    SDL_Surface *s = calloc(1, sizeof *s);

    (void)format;
    if (s && !(s->pixels = calloc((size_t)(w * h), 2)))
        free(s), s = NULL;
    if (s)
        s->w = w, s->h = h;
    return s;
}

SDL_Renderer *SDL_CreateSoftwareRenderer(SDL_Surface *s)
{
    SDL_Renderer *r = calloc(1, sizeof *r);

    if (r)
        r->on = s, r->clip = (SDL_Rect){ 0, 0, s->w, s->h };
    return r;
}

void SDL_SetRenderDrawBlendMode(SDL_Renderer *r, int mode) { (void)r; (void)mode; }
void SDL_RenderPresent(SDL_Renderer *r) { (void)r; }

/* Nothing is behind the menu here: what can be seen through is darker */
void SDL_SetRenderDrawColor(SDL_Renderer *r, Uint8 red, Uint8 green, Uint8 blue, Uint8 alpha)
{
    r->color = (Uint16)((red * alpha / 255) >> 3 << 11 | (green * alpha / 255) >> 2 << 5 | (blue * alpha / 255) >> 3);
}

void SDL_SetRenderClipRect(SDL_Renderer *r, const SDL_Rect *box) { r->clip = box ? *box : (SDL_Rect){ 0, 0, r->on->w, r->on->h }; }

static void box(SDL_Renderer *r, int x, int y, int w, int h)
{
    const int left = SDL_max(x, r->clip.x), top = SDL_max(y, r->clip.y);
    const int right = SDL_min(x + w, r->clip.x + r->clip.w), bottom = SDL_min(y + h, r->clip.y + r->clip.h);

    for (y = top; y < bottom; y++)
        for (x = left; x < right; x++)
            r->on->pixels[y * r->on->w + x] = r->color;
}

void SDL_RenderClear(SDL_Renderer *r)
{
    int i;

    for (i = 0; i < r->on->w * r->on->h; i++)
        r->on->pixels[i] = r->color;
}

void SDL_RenderFillRect(SDL_Renderer *r, const SDL_FRect *b) { box(r, (int)floorf(b->x), (int)floorf(b->y), (int)b->w, (int)b->h); }

void SDL_RenderRect(SDL_Renderer *r, const SDL_FRect *b)
{
    const int x = (int)floorf(b->x), y = (int)floorf(b->y), w = (int)b->w, h = (int)b->h;

    box(r, x, y, w, 1);
    box(r, x, y + h - 1, w, 1);
    box(r, x, y, 1, h);
    box(r, x + w - 1, y, 1, h);
}

void menu_dots(SDL_Renderer *r, float at_x, float at_y, int w, int h, const Uint32 *dots)
{
    const int left = (int)floorf(at_x), top = (int)floorf(at_y);
    int x, y;

    for (y = 0; y < h; y++)
        for (x = 0; x < w; x++, dots++) {
            r->color = (Uint16)((*dots >> 3 & 31) << 11 | (*dots >> 10 & 63) << 5 | (*dots >> 19 & 31));
            box(r, left + x, top + y, 1, 1);
        }
}

/* libctru's letters are 8 by 8 dots, as SDL's are */
void SDL_RenderDebugText(SDL_Renderer *r, float at_x, float at_y, const char *text)
{
    const u8 *const letters = consoleGetDefault()->font.gfx;
    int x = (int)floorf(at_x), y = (int)floorf(at_y), i, k;

    for (; *text; text++, x += 8)
        for (i = 0; i < 8; i++)
            for (k = 0; k < 8; k++)
                if (letters[(u8)*text * 8 + i] >> (7 - k) & 1)
                    box(r, x + k, y + i, 1, 1);
}

/* ---- the buttons ---- */

enum { A_BIT, B_BIT, SELECT_BIT, START_BIT, RIGHT_BIT, LEFT_BIT, UP_BIT, DOWN_BIT, R_BIT, L_BIT, X_BIT, Y_BIT, ZL_BIT = 14, ZR_BIT = 15 };
#define ON(bit) (PAD + bit)
const char *const button_names[BUTTONS] = { "Up", "Down", "Left", "Right", "A", "B", "C", "X", "Y", "Z", "L", "R", "Start" };
const char *const button_keys[BUTTONS] = { "up", "down", "left", "right", "a", "b", "c", "x", "y", "z", "l", "r", "start" };
const char *const button_helps[BUTTONS] = { "Forward; plane: down", "Back; plane: up", "Steps aside; plane: turns", "Steps aside; plane: turns",
    "Robot or plane", "Attack; hold: charge", "Jump; plane: speed", "Calls your navigator", "Calls your navigator",
    "Calls your navigator", "Turns left; plane: slides left", "Turns right; plane: slides right", "Pause" };
#define CROSS { ON(UP_BIT) }, { ON(DOWN_BIT) }, { ON(LEFT_BIT) }, { ON(RIGHT_BIT) }
static const int first_bound[2][BUTTONS][SLOTS] = {     /* original: the Saturn's pad, button by button; modern: as newer games have it */
    { CROSS, { ON(Y_BIT) }, { ON(B_BIT) }, { ON(A_BIT) }, { ON(ZL_BIT) }, { ON(X_BIT) }, { ON(ZR_BIT) }, { ON(L_BIT) }, { ON(R_BIT) }, { ON(START_BIT) } },
    { CROSS, { ON(B_BIT) }, { ON(ZR_BIT), ON(Y_BIT) }, { ON(ZL_BIT), ON(A_BIT) }, { ON(X_BIT) }, { 0 }, { 0 }, { ON(L_BIT) }, { ON(R_BIT) }, { ON(START_BIT) } },
};
int bound[BUTTONS][SLOTS];

void input_defaults(void) { memcpy(bound, first_bound[settings.control_style != 0], sizeof bound); }
void input_defaults_all(void) { input_defaults(); }
void input_modern_pad(void) { input_defaults(); }

/* Settings kept before L and R turned, ZL jumped and ZR attacked: these four change places if they are where they were, and the
 * view is as far as it goes now */
void input_new_defaults(void)
{
    enum { ATTACK = 5, JUMP = 6, TURN_LEFT = 10, TURN_RIGHT = 11 };

    if (settings.control_style && bound[ATTACK][0] == ON(R_BIT) && bound[JUMP][0] == ON(L_BIT) && bound[TURN_LEFT][0] == ON(ZL_BIT) &&
        bound[TURN_RIGHT][0] == ON(ZR_BIT)) {
        bound[ATTACK][0] = ON(ZR_BIT), bound[JUMP][0] = ON(ZL_BIT);
        bound[TURN_LEFT][0] = ON(L_BIT), bound[TURN_RIGHT][0] = ON(R_BIT);
    }
    if (!settings.far_view)
        settings.far_view = modern.far_view;
}
int input_pad(void) { return 1; }

void input_style(void)
{
    if (!memcmp(bound, first_bound[settings.control_style == 0], sizeof bound))
        input_defaults();
}

void input_bind(int button, int slot, int code)
{
    int i, k;

    for (i = 0; i < BUTTONS; i++)
        for (k = 0; k < SLOTS; k++)
            if (code && bound[i][k] == code)
                bound[i][k] = 0;
    bound[button][slot] = code;
}

int input_code(const SDL_Event *e, int *pad)
{
    *pad = e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN;
    return *pad ? PAD + e->gbutton.button : 0;
}

const char *input_name(int code)
{
    static const char *const names[16] = { "A", "B", "SELECT", "START", "D right", "D left", "D up", "D down", "R", "L", "X", "Y", "?", "?", "ZL", "ZR" };

    return code <= 0 ? "-" : code >= PAD && code < PAD + 16 ? names[code - PAD] : "?";
}

/* ---- the lower screen, touched: it is as large as the menu ---- */

void touch_let_go(void) { }
void touch_at(const SDL_Event *e, float *x, float *y) { *x = e->tfinger.x, *y = e->tfinger.y; }
