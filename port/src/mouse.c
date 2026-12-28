/* The mouse steers: it turns the robot, and points the plane's nose.
 *
 * The mouse says how far there is to turn. The game turns by a speed that its buttons raise, and that falls by itself
 * without them. Tapping them would turn as far, but the speed would go up and down all the time, and the plane, which
 * leans as much as it turns, would shake. So this sets the speed: never more than the buttons reach, and changing as
 * fast as with them. */
#include <math.h>
#include "main.h"
#include "input.h"
#include "touch.h"
#include "../gen/addresses.h"

/* in the player; a whole turn is 0x10000 */
enum { PITCH = 0x74, YAW = 0x76, FLIGHT_LAG = 0x7C, STATE = 0x86, TRANSFORMING = 0x90, PITCH_TURN = 0xA2, YAW_TURN = 0xA4,
       ROBOT_TURN = 0xE6, STEEPEST = 0x3800 };
enum { ROBOT_MOST = 576, ROBOT_STEP = 144, PLANE_MOST = 24, PLANE_STEP = 4 };      /* the game's own */
typedef struct { int angle, others; float left; } Way;      /* how far to turn, and the angle; others: a key turns */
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
    const int wanted = settings.mouse && !menu_shown() && play_state() && !r16s(A_demo) &&
                       SDL_GetWindowFlags(w) & SDL_WINDOW_INPUT_FOCUS;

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

void mouse_drag(float x, float y)
{
    moved_x += x;
    moved_y += y;
}

/* What the speed is to be, so that the angle grows by what is left. each: how far a speed of 1 turns in a frame;
 * quick: how much of it in one frame; NOT_OURS: a key turns */
enum { NOT_OURS = 0x10000 };
static int turn(Way *w, int angle, int others, float moved, float furthest, int speed, float each, int most, int step,
                float quick)
{
    const int change = (s16)(angle - w->angle);
    float wanted;
    int next;

    w->angle = angle;
    if (others)
        w->others = 1;
    else if (!change || moved != 0)
        w->others = 0;
    if (w->others) {                                            /* and it may turn on for a while */
        w->left = 0;
        return NOT_OURS;
    }
    if (SDL_abs(change) < 0x800)                                /* else the game put the player elsewhere */
        w->left -= (float)change;
    w->left = SDL_clamp(w->left + moved, -furthest, furthest);
    wanted = SDL_clamp(w->left / each * quick, (float)-most, (float)most);
    if (fabsf(wanted - (float)speed) < 0.8f * (float)step / PLANE_STEP && fabsf(wanted) >= 1)
        return speed;                                           /* the hand is never quite steady */
    next = (int)lroundf(wanted);
    return SDL_clamp(next, speed - step, speed + step);
}

/* Without a button the game takes this much from a speed before it turns by it */
static u32 before(int speed, int falls) { return (u32)(speed > 0 ? speed + falls : speed < 0 ? speed - falls : 0); }

/* others: what else is pressed */
u16 mouse_buttons(int playing, u16 others)
{
    static int last, was_playing;
    static u16 pressed;
    const u32 player = playing ? stage_place(PLAYER) : 0;
    const float each = settings.mouse ? (float)settings.mouse_speed * 1.4f : 7;
    int speed;

    if (!playing || (!settings.mouse && !touch_steers()) || playing != was_playing || r16s(player + TRANSFORMING)) {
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
        speed = turn(&yaw, r16u(player + YAW), others & (r16u(A_button_robot_turn_left) | r16u(A_button_robot_turn_right)),
                     moved_x * each, 0x3000, -r16s(player + ROBOT_TURN), 1, ROBOT_MOST, ROBOT_STEP, 0.35f);
        if (speed != NOT_OURS && !r16s(player + STATE)) {
            if (SDL_abs(speed) < ROBOT_STEP * 2)
                w16s(player + ROBOT_TURN, before(-speed, ROBOT_STEP));
            else {                                              /* with the button its feet move */
                w16s(player + ROBOT_TURN, before(-speed, -ROBOT_STEP));
                pressed |= speed > 0 ? r16u(A_button_robot_turn_right) : r16u(A_button_robot_turn_left);
            }
        }
    } else {
        const int nose = r16s(player + PITCH), lag = r16s(player + FLIGHT_LAG);
        speed = turn(&yaw, r16u(player + YAW), others & (r16u(A_button_plane_left) | r16u(A_button_plane_right)),
                     moved_x * each, 0x2000, r16s(player + YAW_TURN), 24 + (lag > 2048 ? 10 : (float)lag * 3 / 2048),
                     PLANE_MOST, PLANE_STEP, 0.2f);
        if (speed != NOT_OURS)
            w16s(player + YAW_TURN, before(speed, 1));
        speed = turn(&pitch, nose, others & (r16u(A_button_down) | r16u(A_button_up)),
                     (settings.invert_mouse ? moved_y : -moved_y) * each, 0x2000, -r16s(player + PITCH_TURN),
                     8 + (lag > 2048 ? 8 : (float)lag / 256), PLANE_MOST, PLANE_STEP, 0.2f);
        pitch.left = SDL_clamp(pitch.left, (float)(-STEEPEST - nose), (float)(STEEPEST - nose));
        if (speed != NOT_OURS)
            w16s(player + PITCH_TURN, before(-speed, 1));
    }
    moved_x = moved_y = 0;
    return pressed;
}
