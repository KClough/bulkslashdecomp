/* Keys, mouse and pad. Each button of the Saturn's pad has two places for a key or a mouse button and one for the pad;
 * the left stick is always the direction keys too. */
#include "main.h"
#include "input.h"
#include "touch.h"
#include "../gen/addresses.h"

enum { UP = 0x1000, DOWN = 0x2000, LEFT = 0x4000, RIGHT = 0x8000, START = 0x0800, A = 0x0400, B = 0x0100, C = 0x0200,
       X = 0x0040, Y = 0x0020, Z = 0x0010, L = 0x0008, R = 0x0080 };
/* codes: a key's scancode; from MOUSE on the mouse's buttons, then its wheel; the pad's buttons; its axes, two for each */
enum { STICK = 16000, TRIGGER = 12000, WHEEL_TIME = 80, TAP_TIME = 100 };

static const u16 bits[BUTTONS] = { UP, DOWN, LEFT, RIGHT, A, B, C, X, Y, Z, L, R, START };
const char *const button_names[BUTTONS] = { "Up", "Down", "Left", "Right", "A", "B", "C", "X", "Y", "Z", "L", "R", "Start" };
const char *const button_keys[BUTTONS] = { "up", "down", "left", "right", "a", "b", "c", "x", "y", "z", "l", "r", "start" };
const char *const button_helps[BUTTONS] = { "Forward; plane: down", "Back; plane: up", "Steps aside; plane: turns (with mouse steering: slides)",
    "Steps aside; plane: turns (with mouse steering: slides)",
    "Robot or plane", "Attack; hold: charge", "Jump; plane: speed", "Calls your navigator", "Calls your navigator",
    "Calls your navigator", "Turns left; plane: slides left", "Turns right; plane: slides right", "Pause" };
static const int first_bound[BUTTONS][SLOTS] = {
    { SDL_SCANCODE_UP, SDL_SCANCODE_W, PAD + SDL_GAMEPAD_BUTTON_DPAD_UP },
    { SDL_SCANCODE_DOWN, SDL_SCANCODE_S, PAD + SDL_GAMEPAD_BUTTON_DPAD_DOWN },
    { SDL_SCANCODE_LEFT, SDL_SCANCODE_A, PAD + SDL_GAMEPAD_BUTTON_DPAD_LEFT },
    { SDL_SCANCODE_RIGHT, SDL_SCANCODE_D, PAD + SDL_GAMEPAD_BUTTON_DPAD_RIGHT },
    { SDL_SCANCODE_Z, 0, PAD + SDL_GAMEPAD_BUTTON_WEST },
    { SDL_SCANCODE_X, 0, PAD + SDL_GAMEPAD_BUTTON_SOUTH },
    { SDL_SCANCODE_C, 0, PAD + SDL_GAMEPAD_BUTTON_EAST },
    { SDL_SCANCODE_1, 0, PAD + SDL_GAMEPAD_BUTTON_LEFT_SHOULDER },
    { SDL_SCANCODE_2, 0, PAD + SDL_GAMEPAD_BUTTON_NORTH },
    { SDL_SCANCODE_3, 0, PAD + SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER },
    { SDL_SCANCODE_Q, 0, AXIS + 2 * SDL_GAMEPAD_AXIS_LEFT_TRIGGER },
    { SDL_SCANCODE_E, 0, AXIS + 2 * SDL_GAMEPAD_AXIS_RIGHT_TRIGGER },
    { SDL_SCANCODE_RETURN, 0, PAD + SDL_GAMEPAD_BUTTON_START },
};
/* As in newer games: the right trigger fires, the left one jumps, the upper ones turn or slide */
static const int modern_pad[BUTTONS] = { PAD + SDL_GAMEPAD_BUTTON_DPAD_UP, PAD + SDL_GAMEPAD_BUTTON_DPAD_DOWN,
    PAD + SDL_GAMEPAD_BUTTON_DPAD_LEFT, PAD + SDL_GAMEPAD_BUTTON_DPAD_RIGHT, PAD + SDL_GAMEPAD_BUTTON_SOUTH,
    AXIS + 2 * SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, AXIS + 2 * SDL_GAMEPAD_AXIS_LEFT_TRIGGER, PAD + SDL_GAMEPAD_BUTTON_WEST,
    PAD + SDL_GAMEPAD_BUTTON_NORTH, PAD + SDL_GAMEPAD_BUTTON_EAST, PAD + SDL_GAMEPAD_BUTTON_LEFT_SHOULDER,
    PAD + SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, PAD + SDL_GAMEPAD_BUTTON_START };
int bound[BUTTONS][SLOTS];
enum { PADS = 8 };
static SDL_Gamepad *pads[PADS];         /* all there are; some devices report one that is none */
static SDL_Gamepad *gamepad;            /* the one of them that was used last */
static int state;                       /* what play_state() says */
static Uint64 tapped_until[CODES];      /* pressed since the game asked last, though it may be let go again. Not for long: while
                                         * a stage loads the game doesn't ask, and would find an old press after it */
static Uint64 wheel_until[4];           /* the wheel can't be held: a turn is a short press */

void input_defaults(void) { memcpy(bound, first_bound, sizeof bound); }

void input_modern_pad(void)
{
    int i;

    for (i = 0; i < BUTTONS; i++)
        bound[i][PAD_SLOT] = modern_pad[i];
}

/* Settings kept before W, A, S and D were the arrows too: who had the keys of that time gets today's */
void input_new_defaults(void)
{
    static const int old[BUTTONS] = { SDL_SCANCODE_UP, SDL_SCANCODE_DOWN, SDL_SCANCODE_LEFT, SDL_SCANCODE_RIGHT, SDL_SCANCODE_Z,
        SDL_SCANCODE_X, SDL_SCANCODE_C, SDL_SCANCODE_A, SDL_SCANCODE_S, SDL_SCANCODE_D, SDL_SCANCODE_Q, SDL_SCANCODE_W,
        SDL_SCANCODE_RETURN };
    int i;

    for (i = 0; i < BUTTONS; i++)
        if (bound[i][0] != old[i] || (bound[i][1] && bound[i][1] < MOUSE))
            return;
    for (i = 0; i < BUTTONS; i++) {
        bound[i][0] = first_bound[i][0];
        if (!bound[i][1])
            bound[i][1] = first_bound[i][1];
    }
}

void input_mouse_buttons(void)
{
    static const struct { int button, code; } first[] = { { 5, MOUSE + 1 }, { 6, MOUSE + 3 }, { 4, MOUSE + 2 }, { 10, MOUSE + 4 },
        { 11, MOUSE + 5 }, { 7, WHEEL }, { 9, WHEEL + 1 } };        /* B, C, A, L, R, X, Z */
    int i, k;

    for (i = 0; i < BUTTONS; i++)
        for (k = 0; k < PAD_SLOT; k++)
            if (bound[i][k] >= MOUSE)
                return;
    for (i = 0; i < (int)SDL_arraysize(first); i++)
        if (!bound[first[i].button][1])
            bound[first[i].button][1] = first[i].code;
}

void input_defaults_all(void)
{
    input_defaults();
    if (settings.mouse)
        input_mouse_buttons();
}

int input_pad(void) { return gamepad != NULL; }

void input_pad_way(int *x, int *y)
{
    const int far = 16000;
    const int across = gamepad ? SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_LEFTX) : 0, along = gamepad ? SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_LEFTY) : 0;

    *x = *y = 0;
    if (!gamepad)
        return;
    if (SDL_abs(across) > far || SDL_abs(along) > far) {
        if (SDL_abs(across) > SDL_abs(along))
            *x = across < 0 ? -1 : 1;
        else
            *y = along < 0 ? -1 : 1;
        return;
    }
    *y = SDL_GetGamepadButton(gamepad, SDL_GAMEPAD_BUTTON_DPAD_DOWN) - SDL_GetGamepadButton(gamepad, SDL_GAMEPAD_BUTTON_DPAD_UP);
    if (!*y)
        *x = SDL_GetGamepadButton(gamepad, SDL_GAMEPAD_BUTTON_DPAD_RIGHT) - SDL_GetGamepadButton(gamepad, SDL_GAMEPAD_BUTTON_DPAD_LEFT);
}

void input_close(void)
{
    int i;

    for (i = 0; i < PADS; i++)
        if (pads[i])
            SDL_CloseGamepad(pads[i]);
    SDL_zeroa(pads);
    gamepad = NULL;
}

static void add_pad(SDL_JoystickID id)
{
    int i, room = -1;

    for (i = 0; i < PADS; i++)
        if (pads[i] && SDL_GetGamepadID(pads[i]) == id)
            return;
        else if (!pads[i] && room < 0)
            room = i;
    if (room < 0)
        return;
    pads[room] = SDL_OpenGamepad(id);
    log_line("pad %d: %s", (int)id, pads[room] ? SDL_GetGamepadName(pads[room]) : SDL_GetError());
    if (!gamepad)
        gamepad = pads[room];
}

static void remove_pad(SDL_JoystickID id)
{
    int i;

    for (i = 0; i < PADS; i++)
        if (pads[i] && SDL_GetGamepadID(pads[i]) == id) {
            log_line("pad %d is gone", (int)id);
            if (gamepad == pads[i])
                gamepad = NULL;
            SDL_CloseGamepad(pads[i]);
            pads[i] = NULL;
        }
    for (i = 0; i < PADS && !gamepad; i++)
        gamepad = pads[i];
}

/* The player took this one */
static void use_pad(SDL_JoystickID id)
{
    int i;

    for (i = 0; i < PADS; i++)
        if (pads[i] && pads[i] != gamepad && SDL_GetGamepadID(pads[i]) == id) {
            log_line("pad %d is used", (int)id);
            gamepad = pads[i];
        }
}

void input_log_held(int buttons)
{
    char text[200] = "";
    int i;

    for (i = 0; gamepad && i < SDL_GAMEPAD_BUTTON_COUNT; i++)
        if (SDL_GetGamepadButton(gamepad, (SDL_GamepadButton)i))
            SDL_snprintf(text + SDL_strlen(text), sizeof text - SDL_strlen(text), " button %d", i);
    for (i = 0; gamepad && i < SDL_GAMEPAD_AXIS_COUNT; i++)
        SDL_snprintf(text + SDL_strlen(text), sizeof text - SDL_strlen(text), " %d", SDL_GetGamepadAxis(gamepad, (SDL_GamepadAxis)i));
    log_line("still held since the menu: %04X, pad%s", buttons, text);
}

static int wheel_of(const SDL_Event *e)
{
    const float turned = e->wheel.direction == SDL_MOUSEWHEEL_FLIPPED ? -1.0f : 1.0f;
    const float x = e->wheel.x * turned, y = e->wheel.y * turned;

    return y > 0 ? 0 : y < 0 ? 1 : x < 0 ? 2 : x > 0 ? 3 : -1;
}

void input_event(const SDL_Event *e)
{
    if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN)
        use_pad(e->gbutton.which);
    else if (e->type == SDL_EVENT_GAMEPAD_AXIS_MOTION && SDL_abs(e->gaxis.value) > 24000)
        use_pad(e->gaxis.which);
    if (e->type == SDL_EVENT_GAMEPAD_ADDED)
        add_pad(e->gdevice.which);
    else if (e->type == SDL_EVENT_GAMEPAD_REMOVED)
        remove_pad(e->gdevice.which);
    else if (e->type == SDL_EVENT_MOUSE_WHEEL && wheel_of(e) >= 0)
        wheel_until[wheel_of(e)] = SDL_GetTicks() + WHEEL_TIME;
    else if (e->type == SDL_EVENT_KEY_DOWN && !e->key.repeat)
        tapped_until[e->key.scancode] = SDL_GetTicks() + TAP_TIME;
    else if (e->type == SDL_EVENT_MOUSE_BUTTON_DOWN && e->button.button <= 32)
        tapped_until[MOUSE + e->button.button] = SDL_GetTicks() + TAP_TIME;
    else if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && gamepad && e->gbutton.which == SDL_GetGamepadID(gamepad))
        tapped_until[PAD + e->gbutton.button] = SDL_GetTicks() + TAP_TIME;
}

/* The sticks as the player wants them. An axis is what it is for: LEFTX and LEFTY steer, whichever stick that is */
static int axis_of(int axis)
{
    const int stick = axis < SDL_GAMEPAD_AXIS_LEFT_TRIGGER;
    int from = axis, v, invert;

    if (stick && state && settings.swap_sticks > 2 - state)         /* 1: as the plane, 2: as the robot too */
        from = (axis + 2) % 4;
    v = SDL_GetGamepadAxis(gamepad, (SDL_GamepadAxis)from);
    invert = from == SDL_GAMEPAD_AXIS_LEFTY ? settings.invert_left : from == SDL_GAMEPAD_AXIS_RIGHTY ? settings.invert_right : 0;
    return state && invert > 2 - state ? -v : v;
}

static int pressed(int code, const bool *keys, int key_count, SDL_MouseButtonFlags mouse)
{
    if (code <= 0 || code >= CODES)
        return 0;
    if (SDL_GetTicks() < tapped_until[code])
        return 1;
    if (code < MOUSE)
        return code < key_count && keys[code];
    if (code < WHEEL)
        return code > MOUSE && code <= MOUSE + 32 && (mouse >> (code - MOUSE - 1) & 1);
    if (code < PAD)
        return code - WHEEL < 4 && SDL_GetTicks() < wheel_until[code - WHEEL];
    if (!gamepad)
        return 0;
    if (code < AXIS)
        return code - PAD < SDL_GAMEPAD_BUTTON_COUNT && SDL_GetGamepadButton(gamepad, (SDL_GamepadButton)(code - PAD));
    else {
        const int axis = (code - AXIS) / 2;
        const int v = axis < SDL_GAMEPAD_AXIS_COUNT ? axis_of(axis) : 0;
        return (code & 1 ? -v : v) > (axis >= SDL_GAMEPAD_AXIS_LEFT_TRIGGER ? TRIGGER : STICK);
    }
}

/* Modern controls. In the game's first layout left and right move the plane sideways, and L and R turn it. Here left and
 * right turn it, and L and R move it; as the robot, left and right step aside and L and R turn. That is so with each of the
 * game's layouts. With the mouse to turn the plane, the keys for left and right are free to move it, as in a shooter. */
static u16 modern_buttons(u16 pressed, int move)
{
    const u32 step[2] = { A_button_robot_left, A_button_robot_right }, turn[2] = { A_button_robot_turn_left, A_button_robot_turn_right };
    const u32 fly[2] = { A_button_plane_left, A_button_plane_right }, slide[2] = { A_button_plane_turn_left, A_button_plane_turn_right };
    const u32 *sides = state == 1 ? step : move ? slide : fly, *shoulders = state == 1 ? turn : move ? fly : slide;
    u16 all = pressed & (u16)~(LEFT | RIGHT | L | R);

    all |= pressed & LEFT ? r16u(sides[0]) : 0;
    all |= pressed & RIGHT ? r16u(sides[1]) : 0;
    all |= pressed & L ? r16u(shoulders[0]) : 0;
    all |= pressed & R ? r16u(shoulders[1]) : 0;
    return all;
}

u16 input_buttons(int playing)
{
    int count, i, k;
    const bool *keys = SDL_GetKeyboardState(&count);
    const SDL_MouseButtonFlags mouse = SDL_GetMouseFocus() ? SDL_GetMouseState(NULL, NULL) : 0;
    const int modern = settings.control_style && settings.right_stick != 2;     /* the Twin-Stick has its own */
    u16 all = touch_buttons(playing), by_key = 0;

    state = playing;
    for (i = 0; i < BUTTONS; i++)
        for (k = 0; k < SLOTS; k++)
            if (pressed(bound[i][k], keys, count, mouse))
                *(bound[i][k] < PAD ? &by_key : &all) |= bits[i];
    SDL_zeroa(tapped_until);
    if (gamepad) {
        const int x = axis_of(SDL_GAMEPAD_AXIS_LEFTX), y = axis_of(SDL_GAMEPAD_AXIS_LEFTY);
        const int right_x = axis_of(SDL_GAMEPAD_AXIS_RIGHTX), right_y = axis_of(SDL_GAMEPAD_AXIS_RIGHTY);
        all |= x < -STICK ? LEFT : x > STICK ? RIGHT : 0;
        all |= y < -STICK ? UP : y > STICK ? DOWN : 0;
        if (settings.right_stick == 1 || (modern && state))
            all |= right_x < -STICK ? L : right_x > STICK ? R : 0;
        else if (settings.right_stick == 2) {   /* as Sega's Twin-Stick has it: layout D of the English version */
            all |= right_x < -STICK ? X : right_x > STICK ? Z : 0;
            all |= right_y < -STICK ? Y : right_y > STICK ? B : 0;
        }
    }
    if (modern && state)
        return modern_buttons(all, 0) | modern_buttons(by_key, settings.mouse);
    return all | by_key;
}

int input_code(const SDL_Event *e, int *pad)
{
    *pad = e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN || e->type == SDL_EVENT_GAMEPAD_AXIS_MOTION;
    if (e->type == SDL_EVENT_KEY_DOWN)
        return e->key.repeat ? 0 : (int)e->key.scancode;
    if (e->type == SDL_EVENT_MOUSE_BUTTON_DOWN)
        return MOUSE + e->button.button;
    if (e->type == SDL_EVENT_MOUSE_WHEEL && wheel_of(e) >= 0)
        return WHEEL + wheel_of(e);
    if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN)
        return PAD + e->gbutton.button;
    if (e->type == SDL_EVENT_GAMEPAD_AXIS_MOTION && SDL_abs(e->gaxis.value) > 24000 && e->gaxis.axis > SDL_GAMEPAD_AXIS_LEFTY)
        return AXIS + 2 * e->gaxis.axis + (e->gaxis.value < 0);
    return 0;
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

const char *input_name(int code)
{
    static const char *const mouse[] = { "?", "Mouse L", "Mouse M", "Mouse R" };
    static const char *const wheel[] = { "Wheel up", "Wheel dn", "Wheel l", "Wheel r" };
    static const char *const pad[] = { "South", "East", "West", "North", "Back", "Guide", "Start", "L stick", "R stick", "LB",
        "RB", "D up", "D down", "D left", "D right", "Misc", "Paddle 1", "Paddle 2", "Paddle 3", "Paddle 4", "Touchpad" };
    static const char *const axes[] = { "L right", "L left", "L down", "L up", "R right", "R left", "R down", "R up", "LT", "LT",
        "RT", "RT" };
    static const char *const labels[] = { NULL, "A", "B", "X", "Y", "Cross", "Circle", "Square", "Triangle" };
    static char text[9];

    if (code <= 0)
        return "-";
    if (code < MOUSE) {
        const char *n = SDL_GetScancodeName((SDL_Scancode)SDL_min(code, SDL_SCANCODE_COUNT - 1));
        const SDL_Keycode k = SDL_GetKeyFromScancode((SDL_Scancode)code, SDL_KMOD_NONE, false);
        if (k > ' ' && k < 127)         /* what is printed on it, whatever the country */
            n = SDL_GetKeyName(k);
        SDL_snprintf(text, sizeof text, "%s", n && *n ? n : "?");
        return text;
    }
    if (code < WHEEL) {
        if (code - MOUSE < 4)
            return mouse[code - MOUSE];
        SDL_snprintf(text, sizeof text, "Mouse %d", code - MOUSE);
        return text;
    }
    if (code < PAD)
        return code - WHEEL < 4 ? wheel[code - WHEEL] : "?";
    if (code < AXIS) {
        const int b = code - PAD;
        const int label = gamepad && b < 4 ? (int)SDL_GetGamepadButtonLabel(gamepad, (SDL_GamepadButton)b) : 0;
        if (label > 0 && label < (int)SDL_arraysize(labels))
            return labels[label];
        return b < (int)SDL_arraysize(pad) ? pad[b] : "?";
    }
    return code - AXIS < (int)SDL_arraysize(axes) ? axes[code - AXIS] : "?";
}

/* Capitals, spaces and the like don't matter */
int same_word(const char *a, const char *b)
{
    for (;; a++, b++) {
        while (*a == ' ' || *a == '-' || *a == '_')
            a++;
        while (*b == ' ' || *b == '-' || *b == '_')
            b++;
        if (SDL_tolower((unsigned char)*a) != SDL_tolower((unsigned char)*b))
            return 0;
        if (!*a)
            return 1;
    }
}

int input_code_of(const char *name)
{
    int code;

    if (!*name || same_word(name, "none"))
        return 0;
    code = (int)SDL_GetScancodeFromName(name);
    if (code)
        return code;
    for (code = 1; code < CODES; code++) {
        if (code == SDL_SCANCODE_COUNT)
            code = MOUSE + 1;
        if (same_word(input_name(code), name))
            return code;
    }
    return -1;
}

void input_rumble(float low, float high, int milliseconds)
{
    if (gamepad)
        SDL_RumbleGamepad(gamepad, (Uint16)(SDL_clamp(low, 0.0f, 1.0f) * 65535), (Uint16)(SDL_clamp(high, 0.0f, 1.0f) * 65535),
                          (Uint32)milliseconds);
}
