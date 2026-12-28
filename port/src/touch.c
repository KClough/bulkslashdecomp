/* Controls on the screen, for phones without a pad: a stick under the left thumb, wherever that comes down, buttons under the
 * right one, and what is drawn over the rest of the right side turns the machine as the mouse does. FIRE can be held and
 * drawn too. render.c draws the parts, each of which is a small picture made here.
 *
 * With a pad they are hidden. Some phones report a pad that isn't one, so a touch brings them back until the pad says something. */
#include <math.h>
#include "main.h"
#include "input.h"
#include "phone.h"
#include "touch.h"

enum { FIRE, JUMP, FORM, NAVIGATOR, TURN_L, TURN_R, PAUSE, MENU, KINDS };
enum { UP = 0x1000, DOWN = 0x2000, LEFT = 0x4000, RIGHT = 0x8000 };
enum { STICK = KINDS, STEER, FINGERS = 10, TAP_TIME = 100, STEER_ON = 400 };
static const u16 bits[KINDS] = { 0x0100, 0x0200, 0x0400, 0x0020, 0x0008, 0x0080, 0x0800, 0 };      /* B, C, A, Y, L, R, Start */
static const char *const labels[3][KINDS] = {       /* in menus, as the robot, as the plane: see play_state() */
    { "B", "C", "A", "Y", "L", "R", "START", "MENU" },
    { "FIRE", "JUMP", "FLY", "NAVI", "L", "R", "PAUSE", "MENU" },
    { "FIRE", "SPEED", "ROBOT", "NAVI", "L", "R", "PAUSE", "MENU" } };
/* The middle of each and how wide it is, in hundredths of the height: from the left or (below 0) the right, from the top or the bottom */
static const struct { float x, y, size; } places[KINDS + 1] = { { -17, -19, 20 }, { -38, -12, 15 }, { -35, -30, 15 }, { -54, -14, 12 },
    { 13, -52, 13 }, { -13, -40, 13 }, { 27, 9, 12 }, { 11, 9, 12 }, { 22, -23, 30 } };

typedef struct { float x, y, size; } Place;
typedef struct { SDL_FingerID id; int on, what; float x, y; } Finger;
static Finger fingers[FINGERS];
static SDL_Window *window;
static Place spots[KINDS + 1];              /* in the screen's dots; the last is the stick's when nobody touches it */
#define rest spots[STICK]
static float stick_x, stick_y;              /* its middle while one does */
static float width, height;
static int state, pad_spoke, awake, version;
static u16 tapped;
static Uint64 tapped_until, steered;

static int others_hidden(void) { return settings.touch == 2 || (settings.touch == 0 && (!PHONE || (input_pad() && !awake))); }

/* Without a pad there is always a way to the menu */
static int is_shown(int kind)
{
    if (!window || (menu_shown() && !menu_shows_touch()))
        return 0;
    if (menu_shows_touch() == 2)
        return 1;
    return kind == MENU && PHONE && !input_pad() ? 1 : !others_hidden();
}

static float scale_of(void)
{
    static const float sizes[] = { 0.8f, 1, 1.2f, 1.4f };
    return sizes[settings.touch_size];
}

static void lay_out(void)
{
    static int size_before = -1, opacity_before = -1;
    static float height_before;
    const float density = SDL_GetWindowPixelDensity(window);
    const float swap = settings.touch_swapped ? -1 : 1;
    float each, left = 0, right = 0, up = 0;
    SDL_Rect safe;
    int w = 0, h = 0, i;

    SDL_GetWindowSizeInPixels(window, &w, &h);
    if (SDL_GetWindowSafeArea(window, &safe)) {     /* not under the camera */
        left = SDL_max((float)safe.x * density, 0);
        right = SDL_max((float)w - (float)(safe.x + safe.w) * density, 0);
        up = SDL_clamp((float)h - (float)(safe.y + safe.h) * density - (float)h * 0.03f, 0, (float)h * 0.12f);     /* nor under Android's bar */
    }
    left *= width / (float)SDL_max(w, 1);
    right *= width / (float)SDL_max(w, 1);
    up *= height / (float)SDL_max(h, 1);
    if (height_before != height || size_before != settings.touch_size || opacity_before != settings.touch_opacity)
        version++;
    height_before = height;
    size_before = settings.touch_size;
    opacity_before = settings.touch_opacity;
    each = height / 100 * scale_of();
    for (i = 0; i <= STICK; i++) {
        const float way = i == MENU || i == PAUSE ? 1 : swap, x = places[i].x * way;        /* the radar is at the other side */
        spots[i].x = x < 0 ? width - right + x * each : left + x * each;
        spots[i].y = places[i].y < 0 ? height - up + places[i].y * each : places[i].y * each;
        spots[i].size = SDL_roundf(places[i].size * each);
        spots[i].x = SDL_clamp(spots[i].x + (float)settings.touch_moved[i][0] * way * height / 1000, spots[i].size / 2, width - spots[i].size / 2);
        spots[i].y = SDL_clamp(spots[i].y + (float)settings.touch_moved[i][1] * height / 1000, spots[i].size / 2, height - spots[i].size / 2);
    }
}

void touch_begin(SDL_Window *w) { window = w; }

/* Nothing is held any more */
void touch_let_go(void)
{
    SDL_zeroa(fingers);
    tapped = 0;
    steered = 0;
}

static Finger *finger_of(SDL_FingerID id)
{
    int i;

    for (i = 0; i < FINGERS; i++)
        if (fingers[i].on && fingers[i].id == id)
            return &fingers[i];
    return NULL;
}

static int held(int what)
{
    int i;

    for (i = 0; i < FINGERS; i++)
        if (fingers[i].on && fingers[i].what == what)
            return 1;
    return 0;
}

/* What a finger that comes down there is for; -1: nothing */
static int what_is_at(float x, float y)
{
    float nearest = 1.25f;                  /* a little beside it is still meant */
    int i, found = -1;

    for (i = 0; i < KINDS; i++) {
        const float far = hypotf(x - spots[i].x, y - spots[i].y) / (spots[i].size / 2);
        if (is_shown(i) && far < nearest) {
            nearest = far;
            found = i;
        }
    }
    if (found >= 0 || others_hidden())
        return found;
    if (settings.touch_stick ? hypotf(x - rest.x, y - rest.y) < rest.size * 0.75f :
                               (settings.touch_swapped ? width - x : x) < width * 0.42f && y > height * 0.25f)
        return held(STICK) ? -1 : STICK;
    return held(STEER) || !settings.touch_steering ? -1 : STEER;
}

static void come_down(SDL_FingerID id, float x, float y)
{
    const int what = what_is_at(x, y);
    int i;

    if (what == MENU) {
        touch_let_go();
        menu_open(1);
        return;
    }
    for (i = 0; i < FINGERS && what >= 0; i++)
        if (!fingers[i].on) {
            fingers[i] = (Finger){ id, 1, what, x, y };
            break;
        }
    if (what == STICK) {
        stick_x = settings.touch_stick ? rest.x : SDL_clamp(x, rest.size / 2, width - rest.size / 2);
        stick_y = settings.touch_stick ? rest.y : SDL_min(y, height - rest.size / 2);
    } else if (what >= 0 && what < KINDS) {
        tapped |= bits[what];
        tapped_until = SDL_GetTicks() + TAP_TIME;
    }
}

static void move(Finger *f, float x, float y)
{
    if (settings.touch_steering && (f->what == STEER || f->what == FIRE)) {
        const float by = 540 * (float)settings.touch_steering / height;
        mouse_drag((x - f->x) * by, (y - f->y) * by);
        steered = SDL_GetTicks();
    }
    f->x = x;
    f->y = y;
    if (f->what == STICK && !settings.touch_stick) {        /* it comes along when the thumb goes far */
        const float dx = x - stick_x, dy = y - stick_y, far = hypotf(dx, dy), most = rest.size * 0.6f;
        if (far > most) {
            stick_x += dx * (1 - most / far);
            stick_y += dy * (1 - most / far);
        }
    }
}

/* How large the picture is that Android shows. For a while that can be another size than the window's */
void touch_screen(int w, int h)
{
    width = (float)w;
    height = (float)h;
}

/* Where a finger is, in the dots of that */
void touch_at(const SDL_Event *e, float *x, float *y)
{
    *x = e->tfinger.x * width;
    *y = e->tfinger.y * height;
}

/* 1: it was a finger, and not for the menu */
int touch_event(const SDL_Event *e)
{
    float x, y;

    if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN || (e->type == SDL_EVENT_GAMEPAD_AXIS_MOTION && SDL_abs(e->gaxis.value) > 12000)) {
        if (awake)
            touch_let_go();
        pad_spoke = 1;
        awake = 0;
    } else if (e->type == SDL_EVENT_GAMEPAD_REMOVED)
        pad_spoke = 0;
    else if (e->type == SDL_EVENT_GAMEPAD_ADDED || e->type == SDL_EVENT_WINDOW_FOCUS_LOST || e->type == SDL_EVENT_WILL_ENTER_BACKGROUND)
        touch_let_go();
    if (e->type != SDL_EVENT_FINGER_DOWN && e->type != SDL_EVENT_FINGER_UP && e->type != SDL_EVENT_FINGER_MOTION &&
        e->type != SDL_EVENT_FINGER_CANCELED)
        return 0;
    if (menu_shown())
        return 0;
    if (!window || !width)
        return 1;
    touch_at(e, &x, &y);
    if (e->type == SDL_EVENT_FINGER_DOWN) {
        if (input_pad() && !pad_spoke)
            awake = 1;
        come_down(e->tfinger.fingerID, x, y);
    } else {
        Finger *f = finger_of(e->tfinger.fingerID);
        if (f && e->type == SDL_EVENT_FINGER_MOTION)
            move(f, x, y);
        else if (f)
            f->on = 0;
    }
    return 1;
}

int touch_place(const SDL_Event *e)
{
    static SDL_FingerID id;
    static int what = -1, down;
    static float from_x, from_y;
    float x, y, nearest = 1.25f;
    int i;

    touch_at(e, &x, &y);
    if (e->type == SDL_EVENT_FINGER_DOWN && !down) {
        down = 1;
        id = e->tfinger.fingerID;
        what = -1;
        for (i = 0; i <= STICK; i++) {
            const float far = hypotf(x - spots[i].x, y - spots[i].y) / (spots[i].size / 2);
            if (far < nearest) {
                nearest = far;
                what = i;
            }
        }
        if (what >= 0) {
            from_x = x - spots[what].x;
            from_y = y - spots[what].y;
        }
    } else if (down && id == e->tfinger.fingerID) {
        if (e->type == SDL_EVENT_FINGER_UP || e->type == SDL_EVENT_FINGER_CANCELED) {
            down = 0;
            i = what;
            what = -1;
            return i < 0 && e->type == SDL_EVENT_FINGER_UP;
        }
        if (what >= 0) {                    /* by as much as it is away from where it is now */
            const float way = settings.touch_swapped && what != MENU && what != PAUSE ? -1 : 1;
            int *moved = settings.touch_moved[what];
            const float half = spots[what].size / 2;
            x = SDL_clamp(x - from_x, half, width - half);
            y = SDL_clamp(y - from_y, half, height - half);
            moved[0] += (int)lroundf((x - spots[what].x) * way * 1000 / height);
            moved[1] += (int)lroundf((y - spots[what].y) * 1000 / height);
            lay_out();
        }
    }
    return 0;
}

/* The stick is for eight directions, as the Saturn's pad. */
static u16 directions(void)
{
    const int flies = state && settings.swap_sticks > 2 - state;       /* the stick that does this on a pad */
    const int invert = flies ? settings.invert_right : settings.invert_left;
    float x = 0, y = 0, far;
    u16 all = 0;
    int i;

    for (i = 0; i < FINGERS; i++)
        if (fingers[i].on && fingers[i].what == STICK) {
            x = fingers[i].x - stick_x;
            y = fingers[i].y - stick_y;
        }
    far = hypotf(x, y);
    if (far < rest.size * 0.11f)
        return 0;
    if (state && invert > 2 - state)
        y = -y;
    if (SDL_fabsf(x) > far * 0.3827f)       /* an eighth of a turn for each */
        all |= x < 0 ? LEFT : RIGHT;
    if (SDL_fabsf(y) > far * 0.3827f)
        all |= y < 0 ? UP : DOWN;
    return all;
}

u16 touch_buttons(int playing)
{
    u16 all;
    int i;

    state = playing;
    all = directions();
    for (i = 0; i < FINGERS; i++)
        if (fingers[i].on && fingers[i].what < KINDS)
            all |= bits[fingers[i].what];
    if (SDL_GetTicks() < tapped_until)
        all |= tapped;
    tapped = 0;
    return all;
}

/* Is a finger drawn over the screen, or was one just now? What it asked for is still being done then */
int touch_steers(void) { return state && (held(STEER) || (steered && SDL_GetTicks() - steered < STEER_ON)); }

/* ---- what they look like ---- */

int touch_version(void) { return version; }

/* The parts to draw, in the screen's dots. An image: the kind, the state, held or not */
int touch_parts(TouchPart *parts)
{
    int i, n = 0;

    if (!window || (menu_shown() && !menu_shows_touch()))
        return 0;
    lay_out();
    for (i = 0; i < KINDS; i++)
        if (is_shown(i))
            parts[n++] = (TouchPart){ (i * 3 + state) * 2 + held(i), (int)(spots[i].x - spots[i].size / 2), (int)(spots[i].y - spots[i].size / 2), (int)spots[i].size };
    if (is_shown(STICK)) {
        const int on = held(STICK), small = (int)(rest.size * 0.45f);
        const float x = on ? stick_x : rest.x, y = on ? stick_y : rest.y;
        float dx = 0, dy = 0, far;
        for (i = 0; i < FINGERS; i++)
            if (fingers[i].on && fingers[i].what == STICK) {
                dx = fingers[i].x - x;
                dy = fingers[i].y - y;
            }
        far = hypotf(dx, dy);
        if (far > rest.size / 2) {
            dx *= rest.size / 2 / far;
            dy *= rest.size / 2 / far;
        }
        parts[n++] = (TouchPart){ KINDS * 6, (int)(x - rest.size / 2), (int)(y - rest.size / 2), (int)rest.size };
        parts[n++] = (TouchPart){ KINDS * 6 + 1 + on, (int)(x + dx) - small / 2, (int)(y + dy) - small / 2, small };
    }
    return n;
}

/* A disc with a ring around it, and what is written on it. The caller destroys it */
SDL_Surface *touch_image(int image, int size)
{
    SDL_Surface *s = SDL_CreateSurface(size, size, SDL_PIXELFORMAT_RGBA32), *words = NULL;
    const int kind = image / 6, now = image % 6, lit = kind < KINDS ? now & 1 : now == 2;
    const char *text = kind < KINDS ? labels[now / 2][kind] : "";
    const int letters = (int)SDL_strlen(text), dot = letters ? SDL_max((int)((float)size * 0.88f / (float)SDL_max(letters * 8, 20)), 1) : 1;
    const float strength = (float)settings.touch_opacity / 10, ring = SDL_max((float)size * (kind < KINDS ? 0.03f : 0.02f), 1.5f), r = (float)size / 2;
    int x, y;

    if (!s)
        return NULL;
    if (letters) {
        SDL_Renderer *pen;
        words = SDL_CreateSurface(letters * 8, 8, SDL_PIXELFORMAT_RGBA32);
        pen = words ? SDL_CreateSoftwareRenderer(words) : NULL;
        if (pen) {
            SDL_SetRenderDrawColor(pen, 0, 0, 0, 0);
            SDL_RenderClear(pen);
            SDL_SetRenderDrawColor(pen, 255, 255, 255, 255);
            SDL_RenderDebugText(pen, 0, 0, text);
            SDL_RenderPresent(pen);
            SDL_DestroyRenderer(pen);
        }
    }
    for (y = 0; y < size; y++)
        for (x = 0; x < size; x++) {
            const float far = hypotf((float)x + 0.5f - r, (float)y + 0.5f - r);
            const float in = SDL_clamp(r - far, 0.0f, 1.0f), edge = SDL_clamp(far - (r - ring) + 0.5f, 0.0f, 1.0f);
            const int tx = words ? (int)floorf((float)(x - (size - words->w * dot) / 2) / (float)dot) : -1;
            const int ty = words ? (int)floorf((float)(y - (size - 8 * dot) / 2) / (float)dot) : -1;
            Uint8 *p = (Uint8 *)s->pixels + y * s->pitch + x * 4;
            const int on = words && tx >= 0 && ty >= 0 && tx < words->w && ty < 8 && ((Uint8 *)words->pixels)[ty * words->pitch + tx * 4 + 3] > 127;
            const float light = on ? 1 : edge;
            p[0] = (Uint8)(lit ? 255 : 16 + 204 * light);
            p[1] = (Uint8)(lit ? 200 + 55 * light : 32 + 200 * light);
            p[2] = (Uint8)(lit ? 60 + 195 * light : 80 + 175 * light);
            p[3] = (Uint8)(255 * in * SDL_min(strength * (on ? 2.2f : 0.6f + 0.9f * edge), 1.0f));
        }
    SDL_DestroySurface(words);
    return s;
}
