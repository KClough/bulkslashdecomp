/* The 3DS's buttons as the Saturn's, and the lower screen where no picture is on it.
 * Modern: as the desktop's modern pad (src/input.c): the Circle Pad steps aside, the C-Stick and ZL and ZR turn; with the plane the
 * other way around. It is the same with each of the game's own layouts. Original: the Saturn's pad, button by button.
 * SELECT opens the port's own menu (src/menu.c) on the lower screen. */
#include <3ds.h>
#include <stdio.h>
#include <stdlib.h>
#include "port.h"
#include "main.h"
#include "input.h"
#include "plat.h"
#include "render_n3ds.h"
#include "main_n3ds.h"
#include "../../gen/addresses.h"

enum { UP = 0x1000, DOWN = 0x2000, LEFT = 0x4000, RIGHT = 0x8000, START = 0x0800, A = 0x0400, B = 0x0100, C = 0x0200,
       X = 0x0040, Y = 0x0020, Z = 0x0010, L = 0x0008, R = 0x0080 };
typedef struct { u32 key; u16 button; } Key;
static const Key directions[] = { { KEY_CPAD_UP, UP }, { KEY_CPAD_DOWN, DOWN }, { KEY_CPAD_LEFT, LEFT }, { KEY_CPAD_RIGHT, RIGHT } };
static const Key menus[] = { { KEY_UP, UP }, { KEY_DOWN, DOWN }, { KEY_LEFT, LEFT }, { KEY_RIGHT, RIGHT }, { KEY_START, START }, { KEY_A, A }, { KEY_B, B },
    { KEY_X, X }, { KEY_Y, Y }, { KEY_L, L }, { KEY_R, R }, { KEY_ZL, L }, { KEY_ZR, R } };
static const u16 bits[BUTTONS] = { UP, DOWN, LEFT, RIGHT, A, B, C, X, Y, Z, L, R, START };
enum { REAL = KEY_A | KEY_B | KEY_START | KEY_DRIGHT | KEY_DLEFT | KEY_DUP | KEY_DDOWN | KEY_R | KEY_L | KEY_X | KEY_Y | KEY_ZL | KEY_ZR };
static int has_stick, taken, dark;          /* taken: the lower screen is for the menu now, or nothing; dark: nothing is on it */
static u32 tapped;                          /* pressed since the game asked last, though it may be let go again */
static u32 not_yet;                         /* held since the menu: not for the game */
static PrintConsole lower;

/* ---- the lower screen ---- */

static bool swallow(void *console, int c) { (void)console; (void)c; return true; }      /* what the game's parts print */

static void take_lower(void)                /* the pictures there have two buffers and more colors */
{
    if (taken)
        return;
    taken = dark = 1;
    gfxSetScreenFormat(GFX_BOTTOM, GSP_RGB565_OES);
    gfxSetDoubleBuffering(GFX_BOTTOM, false);
    lower.frameBuffer = (u16 *)(void *)gfxGetFramebuffer(GFX_BOTTOM, GFX_LEFT, NULL, NULL);
    memset(lower.frameBuffer, 0, 320 * 240 * 2);
    GSPGPU_FlushDataCache(lower.frameBuffer, 320 * 240 * 2);
    gfxScreenSwapBuffers(GFX_BOTTOM, false);
}

void pad_picture(void)
{
    if (!taken)
        return;
    taken = dark = 0;
    gfxSetScreenFormat(GFX_BOTTOM, GSP_BGR8_OES);
    gfxSetDoubleBuffering(GFX_BOTTOM, true);
}

static void darken(void)
{
    memset(lower.frameBuffer, 0, 320 * 240 * 2);
    GSPGPU_FlushDataCache(lower.frameBuffer, 320 * 240 * 2);
}

void pad_dark(void)
{
    take_lower();
    if (!dark)
        darken();
    dark = 1;
}

void pad_lower(void)
{
    if (taken)
        return;
    render_rest();                          /* no picture for the lower screen is on its way */
    take_lower();
}

#ifdef PILOT
/* For tests: what is really on the lower screen while no picture of the game is */
void pad_save(const char *name)
{
    char path[300];
    FILE *f;
    int i;

    snprintf(path, sizeof path, "%s%s.ppm", options.folder, name);
    if (!taken || !(f = fopen(path, "wb")))
        return;
    fprintf(f, "P6 320 240 255\n");
    for (i = 0; i < 320 * 240; i++) {
        const u16 c = lower.frameBuffer[i % 320 * 240 + 239 - i / 320];
        const u8 rgb[3] = { (u8)(c >> 11 << 3), (u8)((c >> 5 & 63) << 2), (u8)((c & 31) << 3) };
        fwrite(rgb, 1, 3, f);
    }
    fclose(f);
}
#endif

void pad_say(const char *text)
{
    pad_lower();
    darken();
    dark = 0;
    consoleSelect(&lower);
    lower.PrintChar = NULL;
    printf("\x1b[15;%dH%s", (int)(21 - strlen(text) / 2), text);
    fflush(stdout);
    lower.PrintChar = swallow;
    GSPGPU_FlushDataCache(lower.frameBuffer, 320 * 240 * 2);
#ifdef PILOT
    pad_save(text[0] == 'S' ? "saving" : "loading");
#endif
}

/* ---- the menu ---- */

static void show_menu(void)
{
    const SDL_Surface *const s = menu_picture();
    int x, y;

    dark = 0;
    for (x = 0; x < 320; x++)               /* the screen's lines go up */
        for (y = 0; y < 240; y++)
            lower.frameBuffer[x * 240 + 239 - y] = s->pixels[y * 320 + x];
    GSPGPU_FlushDataCache(lower.frameBuffer, 320 * 240 * 2);
}

static void press(int bit)
{
    SDL_Event e = { .type = SDL_EVENT_GAMEPAD_BUTTON_DOWN };

    e.gbutton.button = bit;
    menu_event(&e);
}

static void finger(Uint32 type, float x, float y)
{
    SDL_Event e = { .type = type };

    e.tfinger.x = x, e.tfinger.y = y;
    menu_event(&e);
}

#ifdef PILOT
/* --menu: what is pressed there, a letter each: v ^ < > a b x, S for SELECT; t and six digits: a tap at x, y; p: a picture */
static void scripted(void)
{
    static const char names[] = "abS>";
    static int wait, pictures;
    const char *p;
    char c;

    if (++wait % 3 || !options.menu || !*options.menu)
        return;
    c = *options.menu++;
    if (c == 'p') {
        const SDL_Surface *const s = menu_picture();
        char path[300];
        FILE *f;
        int i;
        snprintf(path, sizeof path, "%smenu%02d.ppm", options.folder, pictures++);
        if (!(f = fopen(path, "wb")))
            return;
        fprintf(f, "P6 320 240 255\n");
        for (i = 0; i < 320 * 240; i++) {
            const u16 d = s->pixels[i];
            const u8 rgb[3] = { (u8)(d >> 11 << 3), (u8)(d >> 5 << 2), (u8)(d << 3) };
            fwrite(rgb, 1, 3, f);
        }
        fclose(f);
    } else if (c == 't' && strlen(options.menu) >= 6) {
        const int at = atoi((char[]){ options.menu[0], options.menu[1], options.menu[2], options.menu[3], options.menu[4], options.menu[5], 0 });
        options.menu += 6;
        finger(SDL_EVENT_FINGER_DOWN, (float)(at / 1000), (float)(at % 1000));
        finger(SDL_EVENT_FINGER_UP, (float)(at / 1000), (float)(at % 1000));
    } else if ((p = strchr(names, c)))
        press((int[]){ 0, 1, 2, 4 }[p - names]);
    else
        press(c == '<' ? 5 : c == '^' ? 6 : c == 'v' ? 7 : c == 'x' ? 10 : 11);
}
#endif

int plat_menu(void)
{
    static int down;
    static touchPosition last;
    u32 pressed;
    int i;

    if (!aptMainLoop())
        return 0;
    hidScanInput();
    pressed = hidKeysDown();
    for (i = 0; i < 16 && menu_shown(); i++)
        if (pressed >> i & 1 && (REAL | KEY_SELECT) >> i & 1)
            press(i);
    if (hidKeysHeld() & KEY_TOUCH) {
        touchPosition t;
        hidTouchRead(&t);
        if (!down || t.px != last.px || t.py != last.py)
            finger(down ? SDL_EVENT_FINGER_MOTION : SDL_EVENT_FINGER_DOWN, t.px, t.py);
        last = t, down = 1;
    } else if (down) {
        down = 0;
        finger(SDL_EVENT_FINGER_UP, last.px, last.py);
    }
#ifdef PILOT
    scripted();
#endif
    if (menu_shown()) {
        show_menu();
        gspWaitForVBlank();
        return 1;
    }
    darken();                               /* until the game's picture comes */
    dark = 1;
    down = 0;
    tapped = 0;
    not_yet = ~0u;
    return 1;
}

void pad_select(void)
{
    if (menu_shown())
        return;
    pad_lower();
    press(2);
}

/* ---- the buttons ---- */

void pad_start(void)
{
    char path[300];
    FILE *f;
    int was = 0;

    has_stick = R_SUCCEEDED(irrstInit());
    snprintf(path, sizeof path, "%scontrols.txt", options.folder);      /* before there was a menu */
    if ((f = fopen(path, "r"))) {
        if (fscanf(f, "%d", &was) == 1 && was == 1 && settings.control_style) {
            settings.control_style = 0;
            input_style();
            settings_write();
        }
        fclose(f);
        remove(path);
    }
    consoleInit(GFX_BOTTOM, &lower);
    lower.PrintChar = swallow;
    pad_dark();
}

static u32 held(void)
{
    u32 keys = hidKeysHeld();

    if (has_stick) {
        irrstScanInput();
        keys |= irrstKeysHeld();
    }
    return keys;
}

void input_pad_way(int *x, int *y)
{
    const u32 keys = held();

    *y = !!(keys & KEY_DOWN) - !!(keys & KEY_UP);
    *x = *y ? 0 : !!(keys & KEY_RIGHT) - !!(keys & KEY_LEFT);
}

int plat_events(void)
{
    hidScanInput();
    tapped |= hidKeysDown();
    if (hidKeysDown() & KEY_SELECT)
        pad_select();
    return aptMainLoop();
}

static u16 buttons_of(u32 keys, const Key *list, int count)
{
    u16 all = 0;
    int i;

    for (i = 0; i < count; i++)
        if (keys & list[i].key)
            all |= list[i].button;
    return all;
}

static u16 buttons_for(u32 keys, int state)
{
    const int modern = settings.control_style && settings.right_stick != 2;
    u16 all = buttons_of(keys, directions, SDL_arraysize(directions));
    int i, k;

    if (state && settings.invert_left > 2 - state)
        all = (all & (u16)~(UP | DOWN)) | (all & UP ? DOWN : 0) | (all & DOWN ? UP : 0);
    if (!state)
        all |= buttons_of(keys, menus, SDL_arraysize(menus));
    else {
        for (i = 0; i < BUTTONS; i++)
            for (k = 0; k < SLOTS; k++)
                if (bound[i][k] >= PAD && bound[i][k] < PAD + 16 && (keys & REAL) >> (bound[i][k] - PAD) & 1)
                    all |= bits[i];
        if (settings.right_stick == 1 || modern)
            all |= keys & KEY_CSTICK_LEFT ? L : keys & KEY_CSTICK_RIGHT ? R : 0;
        else if (settings.right_stick == 2) {
            all |= keys & KEY_CSTICK_LEFT ? X : keys & KEY_CSTICK_RIGHT ? Z : 0;
            all |= keys & KEY_CSTICK_UP ? Y : keys & KEY_CSTICK_DOWN ? B : 0;
        }
    }
    if ((all & (UP | DOWN)) == (UP | DOWN)) all &= (u16)~(UP | DOWN);           /* the Saturn's pad can't */
    if ((all & (LEFT | RIGHT)) == (LEFT | RIGHT)) all &= (u16)~(LEFT | RIGHT);
    if (state && modern) {
        const u32 step[2] = { A_button_robot_left, A_button_robot_right }, turn[2] = { A_button_robot_turn_left, A_button_robot_turn_right };
        const u32 fly[2] = { A_button_plane_left, A_button_plane_right }, slide[2] = { A_button_plane_turn_left, A_button_plane_turn_right };
        const u32 *const sides = state == 1 ? step : fly, *const shoulders = state == 1 ? turn : slide;
        const u16 now = all;
        all = now & (u16)~(LEFT | RIGHT | L | R);
        all |= now & LEFT ? r16u(sides[0]) : 0;
        all |= now & RIGHT ? r16u(sides[1]) : 0;
        all |= now & L ? r16u(shoulders[0]) : 0;
        all |= now & R ? r16u(shoulders[1]) : 0;
    }
    return all;
}

#ifdef PILOT
/* For the log: what each of the 3DS's buttons is in the game */
static void say_buttons(void)
{
    static const struct { u32 key; const char *name; } all[] = { { KEY_CPAD_LEFT, "circle left" }, { KEY_CPAD_RIGHT, "circle right" },
        { KEY_CPAD_UP, "circle up" }, { KEY_CSTICK_LEFT, "stick left" }, { KEY_CSTICK_RIGHT, "stick right" }, { KEY_ZL, "ZL" }, { KEY_ZR, "ZR" },
        { KEY_L, "L" }, { KEY_R, "R" }, { KEY_A, "A" }, { KEY_B, "B" }, { KEY_X, "X" }, { KEY_Y, "Y" }, { KEY_START, "START" } };
    const int was = settings.control_style;
    int kept[BUTTONS][SLOTS], i;

    memcpy(kept, bound, sizeof kept);

    for (i = 0; i < (int)SDL_arraysize(all); i++) {
        u16 b[4];
        settings.control_style = 1, input_defaults(), b[0] = buttons_for(all[i].key, 0), b[1] = buttons_for(all[i].key, 1), b[2] = buttons_for(all[i].key, 2);
        settings.control_style = 0, input_defaults(), b[3] = buttons_for(all[i].key, 1);
        plat_log("pad %-12s menu %04X robot %04X plane %04X original %04X", all[i].name, b[0], b[1], b[2], b[3]);
    }
    settings.control_style = was;
    memcpy(bound, kept, sizeof kept);
}
#endif

u16 plat_buttons(int state)
{
    const u32 now = held(), keys = (now & ~not_yet) | tapped;

#ifdef PILOT
    static int told;
    if (state && !told++)
        say_buttons();
#endif
    not_yet &= now;
    tapped = 0;
    return buttons_for(keys, state);
}
