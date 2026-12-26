/* The mouse steers: it turns the robot, and points the plane's nose.
 *
 * The game knows buttons only, and turns as fast as it turns. So the mouse says how far there is to turn, and this holds
 * the game's own button for that way until the player has turned so far. The buttons are those of the chosen layout. */
#include "main.h"
#include "input.h"
#include "../gen/addresses.h"

enum { PITCH = 0x74, YAW = 0x76, STEEPEST = 0x3800 };       /* in the player; a whole turn is 0x10000 */
typedef struct { int left, angle, speed, others; } Way;     /* how far to turn, the angle, how much it changed; others: a key turns */
static Way yaw, pitch;
static float moved_x, moved_y;
static int held;

static void forget(void)
{
    memset(&yaw, 0, sizeof yaw);
    memset(&pitch, 0, sizeof pitch);
    moved_x = moved_y = 0;
}

/* The pointer belongs to the window while one plays, and is free in menus and in the pause */
void mouse_capture(SDL_Window *w)
{
    static int was;
    const int wanted = settings.mouse && !menu_shown() && play_state() && !r16s(A_demo) && SDL_GetWindowFlags(w) & SDL_WINDOW_INPUT_FOCUS;

    if (settings.mouse && !was)
        input_mouse_buttons();
    was = settings.mouse;
    if (wanted != held) {
        held = wanted;
        SDL_SetWindowRelativeMouseMode(w, held);
        forget();
    }
}

void mouse_moved(const SDL_Event *e)
{
    if (e->type == SDL_EVENT_MOUSE_MOTION && held) {
        moved_x += e->motion.xrel;
        moved_y += e->motion.yrel;
    }
}

/* 1 or -1: turn so that the angle grows or shrinks. brake: how much a turn slows down in a frame; least: what is
 * too little for the smallest turn that there is */
static int turn(Way *w, int angle, int others, float moved, int most, int brake, int least)
{
    const int change = (s16)(angle - w->angle);
    int rest;

    w->angle = angle;
    w->speed = SDL_abs(change) < 0x800 ? change : 0;            /* the game put the player elsewhere */
    if (others)
        w->others = 1;
    else if (!w->speed || moved != 0)
        w->others = 0;
    if (w->others) {                                            /* and it may turn on for a while */
        w->left = 0;
        return 0;
    }
    w->left = SDL_clamp(w->left - w->speed + (int)moved, -most, most);
    rest = w->left - w->speed * (SDL_abs(w->speed) + brake) / (2 * brake);      /* it turns on for so long */
    return rest > least ? 1 : rest < -least ? -1 : 0;
}

u16 mouse_buttons(int playing, u16 others)
{
    static int last, was_playing;
    static u16 pressed;
    const u32 player = playing ? stage_place(PLAYER) : 0;
    const float each = (float)settings.mouse_speed * 1.4f;
    int way;

    if (!playing || !settings.mouse || playing != was_playing) {
        forget();
        was_playing = playing;
        pressed = 0;
        if (playing) {
            yaw.angle = r16u(player + YAW);
            pitch.angle = r16u(player + PITCH);
        }
        return 0;
    }
    if (last == frame_number())
        return pressed;
    last = frame_number();
    pressed = 0;
    if (playing == 1) {                                         /* the robot walks with up and down */
        way = turn(&yaw, r16u(player + YAW), others & (r16u(A_button_robot_turn_left) | r16u(A_button_robot_turn_right)),
                   moved_x * each, 0x3000, 144, 144);
        pressed |= way > 0 ? r16u(A_button_robot_turn_right) : way < 0 ? r16u(A_button_robot_turn_left) : 0;
    } else {
        const int nose = r16s(player + PITCH);
        way = turn(&yaw, r16u(player + YAW), others & (r16u(A_button_plane_left) | r16u(A_button_plane_right)),
                   moved_x * each, 0x2000, 16, 100);
        pressed |= way > 0 ? r16u(A_button_plane_right) : way < 0 ? r16u(A_button_plane_left) : 0;
        way = turn(&pitch, nose, others & (r16u(A_button_down) | r16u(A_button_up)),
                   (settings.invert_mouse ? moved_y : -moved_y) * each, 0x2000, 16, 32);
        pitch.left = SDL_clamp(pitch.left, -STEEPEST - nose, STEEPEST - nose);
        pressed |= way > 0 ? r16u(A_button_down) : way < 0 ? r16u(A_button_up) : 0;
    }
    moved_x = moved_y = 0;
    return pressed;
}
