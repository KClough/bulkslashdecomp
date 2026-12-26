/* Tries src/input.c with a pad that isn't there: SDL makes one up. Build it like the port, with src/input.c only:
 *   cc -Iport/src port/tests/input.c port/src/input.c $(pkg-config --cflags --libs sdl3) */
#include "main.h"
#include "input.h"

#include "../gen/addresses.h"

Settings settings;
u8 *memory;
static int shaken, bad;

static bool SDLCALL shake(void *data, Uint16 low, Uint16 high)
{
    (void)data;
    shaken = low / 256 * 1000 + high / 256;
    return true;
}

static void check(const char *what, int is, int wanted)
{
    printf("%s %-34s %04X\n", is == wanted ? "ok " : "BAD", what, (unsigned)is);
    bad += is != wanted;
}

static void pump(int code_wanted, const char *what)
{
    SDL_Event e;
    int code = 0, pad;

    SDL_UpdateJoysticks();
    while (SDL_PollEvent(&e)) {
        input_event(&e);
        if (input_code(&e, &pad))
            code = input_code(&e, &pad);
    }
    if (what)
        check(what, code, code_wanted);
}

/* the game's layouts, as set_buttons has them */
static void layout(int n)
{
    static const u16 turns[4][8] = { { 0x4000, 0x8000, 8, 0x80, 8, 0x80, 0x4000, 0x8000 }, { 0x4000, 0x8000, 8, 0x80, 0x4000, 0x8000, 8, 0x80 },
        { 8, 0x80, 0x4000, 0x8000, 0x4000, 0x8000, 8, 0x80 }, { 8, 0x80, 0x4000, 0x8000, 8, 0x80, 0x4000, 0x8000 } };
    static const u32 to[8] = { A_button_robot_left, A_button_robot_right, A_button_robot_turn_left, A_button_robot_turn_right,
        A_button_plane_left, A_button_plane_right, A_button_plane_turn_left, A_button_plane_turn_right };
    int i;

    for (i = 0; i < 8; i++)
        w16u(to[i], turns[n][i]);
}

/* What the game does with it, in a layout: 1 step, 2 turn, as the plane 3 turn, 4 slide; less than 0 to the left */
static int means(u16 b, int playing)
{
    if (playing == 1)
        return b == r16u(A_button_robot_left) ? -1 : b == r16u(A_button_robot_right) ? 1 : b == r16u(A_button_robot_turn_left) ? -2 :
               b == r16u(A_button_robot_turn_right) ? 2 : 0;
    return b == r16u(A_button_plane_left) ? -3 : b == r16u(A_button_plane_right) ? 3 : b == r16u(A_button_plane_turn_left) ? -4 :
           b == r16u(A_button_plane_turn_right) ? 4 : 0;
}

static void modern_style(SDL_Joystick *j)
{
    static const struct { const char *what; int axis, swap, playing, wanted; } t[] = {
        { "robot, left stick: step", 0, 0, 1, 1 }, { "robot, right stick: turn", 2, 0, 1, 2 },
        { "plane, left stick: turn", 0, 0, 2, 3 }, { "plane, right stick: slide", 2, 0, 2, 4 },
        { "swapped in flight, right: turn", 2, 1, 2, 3 }, { "swapped in flight, left: slide", 0, 1, 2, 4 },
        { "swapped in flight, robot: step", 0, 1, 1, 1 }, { "right trigger, robot: turn", 5, 0, 1, 2 },
        { "right trigger, plane: slide", 5, 0, 2, 4 } };
    int i, n;

    settings.control_style = 1;
    for (n = 0; n < 4; n++)
        for (i = 0; i < (int)SDL_arraysize(t); i++) {
            const int rest = t[i].axis > 3 ? -32768 : 0;
            layout(n);
            settings.swap_sticks = t[i].swap;
            SDL_SetJoystickVirtualAxis(j, t[i].axis, 30000);
            pump(0, NULL);
            check(t[i].what, means(input_buttons(t[i].playing), t[i].playing), t[i].wanted);
            SDL_SetJoystickVirtualAxis(j, t[i].axis, rest);
            pump(0, NULL);
        }
    settings.swap_sticks = 0;
    SDL_SetJoystickVirtualAxis(j, 0, 30000);
    pump(0, NULL);
    check("in menus the left stick is right", input_buttons(0), 0x8000);
    SDL_SetJoystickVirtualAxis(j, 0, 0);
    pump(0, NULL);
    settings.control_style = 0;
}

int main(void)
{
    SDL_VirtualJoystickDesc d;
    SDL_JoystickID id;
    SDL_Joystick *j;
    SDL_Event e;
    int i;

    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "dummy");
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD))
        return printf("%s\n", SDL_GetError()), 1;
    SDL_INIT_INTERFACE(&d);
    d.type = SDL_JOYSTICK_TYPE_GAMEPAD;
    d.naxes = SDL_GAMEPAD_AXIS_COUNT;
    d.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
    d.Rumble = shake;
    id = SDL_AttachVirtualJoystick(&d);
    memory = SDL_calloc(1, MEMORY_SIZE);
    input_defaults();
    pump(0, NULL);
    check("a pad", input_pad(), 1);
    j = SDL_GetJoystickFromID(id);
    for (i = 4; i < 6; i++)
        SDL_SetJoystickVirtualAxis(j, i, -32768);       /* triggers rest at the end */
    pump(0, NULL);
    check("nothing pressed", input_buttons(1), 0);
    for (i = 0; i < 15; i++) {
        static const int wanted[15] = { 0x100, 0x200, 0x400, 0x20, 0, 0, 0x800, 0, 0, 0x40, 0x10, 0x1000, 0x2000, 0x4000, 0x8000 };
        char what[40];
        SDL_snprintf(what, sizeof what, "button %d", i);
        SDL_SetJoystickVirtualButton(j, i, true);
        pump(2000 + i, NULL);
        check(what, input_buttons(1), wanted[i]);
        SDL_SetJoystickVirtualButton(j, i, false);
        pump(0, NULL);
    }
    modern_style(j);
    SDL_SetJoystickVirtualAxis(j, 4, 32767);
    pump(2100 + 8, "left trigger's code");
    check("left trigger is L", input_buttons(1), 0x8);
    SDL_SetJoystickVirtualAxis(j, 4, -32768);
    SDL_SetJoystickVirtualAxis(j, 0, -30000);
    pump(0, "the left stick can't be chosen");
    check("left stick left", input_buttons(1), 0x4000);
    SDL_SetJoystickVirtualAxis(j, 0, 0);
    SDL_SetJoystickVirtualAxis(j, 2, 30000);
    pump(2100 + 4, "right stick's code");
    check("right stick: nothing", input_buttons(1), 0);
    settings.right_stick = 1;
    check("right stick right is R", input_buttons(1), 0x80);
    settings.right_stick = 2;
    check("Twin-Stick: right is Z", input_buttons(1), 0x10);
    settings.right_stick = 1;
    settings.swap_sticks = 1;
    check("swapped in flight: right stick steers", input_buttons(2), 0x8000);
    check("but not as the robot", input_buttons(1), 0x80);
    check("nor in menus", input_buttons(0), 0x80);
    settings.swap_sticks = 2;
    check("swapped always: as the robot", input_buttons(1), 0x8000);
    check("still not in menus", input_buttons(0), 0x80);
    SDL_SetJoystickVirtualAxis(j, 2, 0);
    SDL_SetJoystickVirtualAxis(j, 3, -30000);
    pump(0, NULL);
    check("its up is up", input_buttons(2), 0x1000);
    settings.invert_left = 2;
    check("the other's Y inverted: no change", input_buttons(2), 0x1000);
    settings.invert_right = 1;
    check("inverted in flight: down", input_buttons(2), 0x2000);
    check("not as the robot", input_buttons(1), 0x1000);
    settings.invert_right = 2;
    check("inverted always", input_buttons(1), 0x2000);
    settings.swap_sticks = 0;
    SDL_SetJoystickVirtualAxis(j, 3, 0);
    SDL_SetJoystickVirtualAxis(j, 1, -30000);
    pump(0, NULL);
    check("left stick inverted", input_buttons(1), 0x2000);
    check("not in menus", input_buttons(0), 0x1000);
    settings.invert_left = settings.invert_right = 0;
    SDL_SetJoystickVirtualAxis(j, 1, 0);
    SDL_SetJoystickVirtualAxis(j, 2, 30000);
    pump(0, NULL);
    settings.right_stick = 0;
    input_bind(4, PAD_SLOT, 2104);
    check("bound to A", input_buttons(1), 0x400);
    input_bind(5, PAD_SLOT, 2104);
    check("then to B instead", input_buttons(1), 0x100);
    check("A has none now", bound[4][PAD_SLOT], 0);
    SDL_SetJoystickVirtualAxis(j, 2, 0);
    input_rumble(1, 0.5f, 100);
    check("rumble", shaken, 255127);
    SDL_zero(e);
    e.type = SDL_EVENT_MOUSE_WHEEL;
    e.wheel.y = 1;
    input_event(&e);
    input_bind(6, 1, 1100);
    pump(0, NULL);
    check("wheel up is C", input_buttons(1), 0x200);
    SDL_Delay(120);
    check("and then no more", input_buttons(1), 0);
    for (i = -3; i < 2300; i++)                 /* whatever is in settings.txt */
        input_bind(0, 0, i), input_buttons(1), input_name(i);
    input_bind(0, 0, 0x7FFFFFFF);
    input_buttons(1);
    SDL_DetachVirtualJoystick(id);
    pump(0, NULL);
    check("pad gone", input_pad() + input_buttons(1), 0);
    input_rumble(1, 1, 10);
    input_close();
    SDL_Quit();
    printf("%d bad\n", bad);
    return bad != 0;
}
