/* The player's settings: a menu over the picture (F1, or the pad's Back button), kept in settings.txt beside the saves */
#include <math.h>
#include <string.h>
#include "main.h"
#include "input.h"
#include "phone.h"
#include "touch.h"
#include "state.h"

#ifdef BULKSLASH_N3DS                       /* port/n3ds: what the 3DS can do of it */
enum { ON_3DS = 1 };
#define KEYS "keys 3\n"                      /* see input_new_defaults */
#define PC(page) NOWHERE
const Settings as_on_the_saturn = { .fov = 60, .right_stick = 1, .volume = 10, .music_volume = 10, .effects_volume = 10, .voice_volume = 10 };
const Settings modern = { .fov = 60, .shape = 1, .panels_out = 2, .far_view = 2, .right_stick = 1, .control_style = 1, .volume = 10, .music_volume = 10, .effects_volume = 10,
                          .voice_volume = 10 };
#else
enum { ON_3DS = 0 };
#define KEYS "keys 2\n"
#define PC(page) page
const Settings as_on_the_saturn = { .touch_size = 1, .touch_opacity = 4, .touch_steering = 5, .sampling = 1, .vsync = 1, .auto_resolution = 1, .full_speed = 1, .fov = 60, .mouse_speed = 5, .volume = 10, .music_volume = 10, .effects_volume = 10, .voice_volume = 10 };
const Settings modern = { .touch_size = 1, .touch_opacity = 4, .touch_steering = 5, .auto_resolution = 1, .full_speed = 1, .vsync = 1, .fov = 60, .shape = 5, .panels_out = 1, .sampling = MOBILE ? 1 : 2, .smooth_motion = 1, .mouse_speed = 5, .control_style = 1, .far_view = 1, .far_objects = 1, .smooth_mesh = 1, .smooth_films = 1, .film_motion = 1,
                          .glow = 1, .explosion_light = 1, .corners = !MOBILE, .water = 1, .calm_ground = 1, .speakers = 1, .clear = 1, .volume = 10, .music_volume = 10, .effects_volume = 10,
                          .voice_volume = 10, .more_effects = 1 };
#endif
Settings settings;

enum { WIDTH = 320, HEIGHT = 240 };
static const char *const off_on[] = { "Off", "On" };
static const char *const film_rates[] = { "Off", "60 FPS", "30 FPS" };
#ifdef BULKSLASH_N3DS
static const char *const shapes[] = { "4:3", "Wide" };
#else
static const char *const shapes[] = { "4:3", "16:10", "16:9", "21:9", "32:9", "The window's" };
#endif
static const char *const resolutions[] = { "The window's", "Saturn", "480 lines", "720 lines", "1080 lines", "1440 lines",
                                           "4K", "5K", "8K" };
static const char *const sizes[] = { "Off", "2 x 2", "3 x 3", "4 x 4" };
static const char *const views[] = { "Saturn", "Far", "Farthest" };
#ifdef BULKSLASH_N3DS
static const char *const places[] = { "Middle", "Sides", "Below" };
#else
static const char *const places[] = { "Middle", "Sides" };
#endif
static const char *const strengths[] = { "Off", "Light", "Strong" };
static const char *const textures[] = { "Off", "Soft", "Drawn" };
static const char *const calm[] = { "Saturn", "Calm" };
static const char *const many[] = { "Two", "All" };
static const char *const darks[] = { "Off", "Light", "Medium", "Dark" };

#ifdef BULKSLASH_N3DS
enum { ON_STATES, SCREEN, VOLUME, CONTROLS, ON_PAD, CHEATS, ABOUT, MAIN, PAGES, NOWHERE, PICTURE = NOWHERE, EFFECTS = NOWHERE, SOUND = NOWHERE };
#else
enum {
#if STATES
       ON_STATES,
#endif
       SCREEN, PICTURE, EFFECTS, SOUND, VOLUME, CONTROLS, ON_PAD, CHEATS,
#if PHONE
       ON_PHONE, ON_TOUCH,
#endif
       ABOUT, MAIN, PAGES, NOWHERE };
#endif
/* a phone's picture always fills the screen */
enum {
#if PHONE
       FINGERS = ON_TOUCH };
#else
       FINGERS = NOWHERE };
#endif
#if !STATES
enum { ON_STATES = NOWHERE + 1 };
#endif
#ifdef RENDERER_GLES                        /* what gles/render.c hasn't, and a handheld: the RG DS Plus' right stick rests far from its middle */
#define SMOOTH_HELP "60 FPS instead of 30, but uneven in busy places"
enum { SCREEN_OF_GPU = NOWHERE, PICTURE_OF_GPU = NOWHERE, EFFECTS_OF_GPU = NOWHERE, MOUSE_LINES = NOWHERE, RIGHT_STICK = NOWHERE };
#else
#define SMOOTH_HELP "Higher FPS: as many pictures as your monitor shows"
enum { SCREEN_OF_GPU = SCREEN, PICTURE_OF_GPU = PICTURE, EFFECTS_OF_GPU = EFFECTS, MOUSE_LINES = CONTROLS, RIGHT_STICK = CONTROLS };
#endif
static const char *const sticks[] = { "Off", "L and R", "Twin-Stick" };
static const char *const touches[] = { "Automatic", "Always", "Off" };
static const char *const touch_sticks[] = { "Floating", "Fixed" };
static const char *const touch_sides[] = { "Left", "Right" };
static const char *const touch_sizes[] = { "Small", "Normal", "Large", "Largest" };
static const char *const styles[] = { "Original", "Modern" };
static const char *const weapons[] = { "Found ones", "Flame", "Laser", "Napalm" };
static const char *const whens[] = { "Off", "In flight", "Always" };
static const char *const speakers[] = { "Stereo", "Automatic", "Headphones", "5.1", "7.1" };
#ifdef BULKSLASH_N3DS
static const char *const pages[] = { "SAVE STATES", "SCREEN", "VOLUME", "CONTROLS", "BUTTONS", "CHEATS", "ABOUT", "SETTINGS" };
static const char *const links[] = { "Save states", "Screen", "Volume", "Controls", "Buttons", "Cheats", "About" };
static const char *const link_helps[] = { "Keep the game as it is now, and go back to it", "Aspect ratio, HUD, view distance", "Music, effects, voices", "Style, C-Stick, invert",
    "Which button does what", "Energy, time, weapons", "" };
#else
static const char *const pages[] = {
#if STATES
    "SAVE STATES",
#endif
    "SCREEN", "PICTURE", "EFFECTS", "SOUND", "VOLUME", "CONTROLS", "BUTTONS", "CHEATS",
#if PHONE
    "ANDROID", "TOUCH",
#endif
    "ABOUT",
    "SETTINGS" };
static const char *const links[] = {
#if STATES
    "Save states",
#endif
    "Screen", "Picture", "Effects", "Sound", "Volume", "Controls", "Buttons", "Cheats",
#if PHONE
    "Android", "Touch",
#endif
    "About",
};
static const char *const link_helps[] = {
#if STATES
    "Keep the game as it is now, and go back to it",
#endif
#ifdef RENDERER_GLES
    "Field of view, smooth motion, distance, FPS", "Colors, movies, scan lines", "Transparency",
#else
    PHONE ? "Aspect ratio, resolution, FPS" : "Aspect ratio, resolution, full screen, FPS",
    "Colors, textures, scan lines", "Glow, shadows, water, floors, motion blur",
#endif
    "Speakers, echo, bass", "Music, effects, voices", "Rumble, sticks, invert Y", "Keys, mouse and pad", "Energy, time, weapons",
#if PHONE
    "Graphics driver, another disc", "Buttons on the screen: size, place, steering",
#endif
    "",
};
#endif
typedef struct {
    int page;
    const char *name, *key, *help;
    int *value, low, high;
    const char *const *words;       /* or numbers */
} Line;
static const Line lines[] = {
    { SCREEN_OF_GPU, "Aspect ratio", "shape", "Wider: you see more at the sides", &settings.shape, 0, (int)SDL_arraysize(shapes) - 1, shapes },
    { SCREEN_OF_GPU, "HUD", "panels_out", ON_3DS ? "Below: on the lower screen" : "Where it is in a wide picture", &settings.panels_out, 0, (int)SDL_arraysize(places) - 1, places },
    { PC(SCREEN_OF_GPU), "Resolution", "resolution", "More than your monitor has only smooths the edges", &settings.resolution, 0, 8, resolutions },
    { PC(SCREEN_OF_GPU), "Smooth edges", "sampling", "Needs a fast card at 4K and up", &settings.sampling, 1, 4, sizes },
#if PHONE
    { NOWHERE, "GPU at full speed", "full_speed", "", &settings.full_speed, 0, 1, off_on },
#endif
    { PC(SCREEN_OF_GPU), "Auto resolution", "auto_resolution", MOBILE ? "Lowers it to keep the FPS up" : "Lowers it to keep the FPS up, but not below your monitor's", &settings.auto_resolution, 0, 1, off_on },
    { PC(SCREEN), "Field of view", "fov", "Degrees in a 4:3 picture, more in a wide one; 60 is the game's", &settings.fov, 50, 100, NULL },
    { PC(SCREEN), "Smooth motion", "smooth_motion", SMOOTH_HELP, &settings.smooth_motion, 0, 1, off_on },
    { SCREEN, "View distance", "far_view", ON_3DS ? "Farther may slow the game down" : "How far away buildings show", &settings.far_view, 0, 2, views },
    { PC(SCREEN), "Object distance", "far_objects", "How far away enemies and objects show, but not flying ones", &settings.far_objects, 0, 2, views },
    { PC(SCREEN_OF_GPU), "Vsync", "vsync", "Off: less input lag, but the picture may tear", &settings.vsync, 0, 1, off_on },
    { PC(PHONE ? NOWHERE : SCREEN_OF_GPU), "Full screen", "full_screen", "Also F11", &settings.full_screen, 0, 1, off_on },
    { PC(SCREEN), "FPS counter", "show_fps", "Pictures shown each second", &settings.show_fps, 0, 1, off_on },
    { PC(SCREEN), "Performance log", "performance_log", PHONE ? "Send it: press long on the app's icon, Share log" : "Writes performance.txt in the folder data", &settings.performance_log, 0, 1, off_on },
    { PICTURE_OF_GPU, "Smooth textures", "smooth_textures", "Soft, or edges drawn anew", &settings.smooth_textures, 0, 2, textures },
    { PICTURE, "Smooth films", "smooth_films", "No square dots in the movies, and all of their colors", &settings.smooth_films, 0, 1, off_on },
    { PICTURE, "Film motion", "film_motion", "Adds pictures: the movies have 15 a second or fewer", &settings.film_motion, 0, 2, film_rates },
    { PICTURE_OF_GPU, "Sharper", "sharper", "Finer lines stand out more", &settings.sharper, 0, 2, strengths },
    { PICTURE, "TV colors", "tv_colors", "Deeper, as on a TV of 1997", &settings.tv_colors, 0, 1, off_on },
    { PICTURE, "Scan lines", "scan_lines", "Dark between a TV's lines", &settings.scan_lines, 0, 3, darks },
    { PICTURE, "Brightness", "brightness", "", &settings.brightness, -5, 5, NULL },
    { PICTURE, "Contrast", "contrast", "", &settings.contrast, -5, 5, NULL },
    { PICTURE, "Gamma", "gamma", "More: lighter in the middle", &settings.gamma, -5, 5, NULL },
    { PICTURE, "Saturation", "saturation", "How colorful it is", &settings.saturation, -5, 5, NULL },
    { EFFECTS_OF_GPU, "Glow", "glow", "Explosions, shots and engines", &settings.glow, 0, 2, strengths },
    { EFFECTS_OF_GPU, "Light of explosions", "explosion_light", "It falls on what is near", &settings.explosion_light, 0, 2, strengths },
    { EFFECTS_OF_GPU, "Ambient occlusion", "corners", "Soft shadows where things stand or meet", &settings.corners, 0, 2, strengths },
    { EFFECTS_OF_GPU, "Water reflection", "water", "Of the sky and buildings, in stages 1 and 6", &settings.water, 0, 2, strengths },
    { EFFECTS_OF_GPU, "Shiny floors", "floors", "Reflections on the floor in stages 2, 5 and 7", &settings.floors, 0, 2, strengths },
    { EFFECTS_OF_GPU, "Motion blur", "motion_blur", "Your machine stays sharp", &settings.motion_blur, 0, 2, strengths },
    { EFFECTS_OF_GPU, "Distant ground", "calm_ground", "Calm: it flickers less", &settings.calm_ground, 0, 1, calm },
    { EFFECTS, "Smooth transparency", "smooth_mesh", "Instead of every second dot", &settings.smooth_mesh, 0, 1, off_on },
    { VOLUME, "Volume", "volume", "Of everything", &settings.volume, 0, 10, NULL },
    { VOLUME, "Music", "music_volume", "", &settings.music_volume, 0, 10, NULL },
    { VOLUME, "Effects", "effects_volume", "", &settings.effects_volume, 0, 10, NULL },
    { VOLUME, "Voices", "voice_volume", "The navigators", &settings.voice_volume, 0, 10, NULL },
    { SOUND, "Effects at once", "more_effects", "The original game plays only two at a time", &settings.more_effects, 0, 1, many },
    { SOUND, "Speakers", "speakers", "All around: with all effects", &settings.speakers, 0, 4, speakers },
    { SOUND, "Echo", "echo", "Of streets, tunnels and halls", &settings.echo, 0, 2, strengths },
    { SOUND, "Deep bass", "bass", "Explosions and music", &settings.bass, 0, 2, strengths },
    { SOUND, "Clear sound", "clear", "Finer than the Saturn's chip", &settings.clear, 0, 1, off_on },
    { SOUND, "Night mode", "night", "Loud things are quieter, quiet things louder", &settings.night, 0, 1, off_on },
    { FINGERS, "Touch controls", "touch", "Automatic: hidden while a controller is connected", &settings.touch, 0, 2, touches },
    { FINGERS, "Touch size", "touch_size", "Of the buttons on the screen", &settings.touch_size, 0, 3, touch_sizes },
    { FINGERS, "Touch opacity", "touch_opacity", "Less: you see more of the game through them", &settings.touch_opacity, 1, 10, NULL },
    { FINGERS, "Steering speed", "touch_steering", "Draw a finger over the screen to turn or aim. 0: off", &settings.touch_steering, 0, 10, NULL },
    { FINGERS, "Stick", "touch_stick", "Floating: it is where your thumb comes down", &settings.touch_stick, 0, 1, touch_sticks },
    { FINGERS, "Stick side", "touch_swapped", "Right: the buttons are at the left", &settings.touch_swapped, 0, 1, touch_sides },
    { NOWHERE, "", "touch_fire_x", "", &settings.touch_moved[0][0], -4000, 4000, NULL },
    { NOWHERE, "", "touch_fire_y", "", &settings.touch_moved[0][1], -4000, 4000, NULL },
    { NOWHERE, "", "touch_jump_x", "", &settings.touch_moved[1][0], -4000, 4000, NULL },
    { NOWHERE, "", "touch_jump_y", "", &settings.touch_moved[1][1], -4000, 4000, NULL },
    { NOWHERE, "", "touch_form_x", "", &settings.touch_moved[2][0], -4000, 4000, NULL },
    { NOWHERE, "", "touch_form_y", "", &settings.touch_moved[2][1], -4000, 4000, NULL },
    { NOWHERE, "", "touch_navi_x", "", &settings.touch_moved[3][0], -4000, 4000, NULL },
    { NOWHERE, "", "touch_navi_y", "", &settings.touch_moved[3][1], -4000, 4000, NULL },
    { NOWHERE, "", "touch_l_x", "", &settings.touch_moved[4][0], -4000, 4000, NULL },
    { NOWHERE, "", "touch_l_y", "", &settings.touch_moved[4][1], -4000, 4000, NULL },
    { NOWHERE, "", "touch_r_x", "", &settings.touch_moved[5][0], -4000, 4000, NULL },
    { NOWHERE, "", "touch_r_y", "", &settings.touch_moved[5][1], -4000, 4000, NULL },
    { NOWHERE, "", "touch_pause_x", "", &settings.touch_moved[6][0], -4000, 4000, NULL },
    { NOWHERE, "", "touch_pause_y", "", &settings.touch_moved[6][1], -4000, 4000, NULL },
    { NOWHERE, "", "touch_menu_x", "", &settings.touch_moved[7][0], -4000, 4000, NULL },
    { NOWHERE, "", "touch_menu_y", "", &settings.touch_moved[7][1], -4000, 4000, NULL },
    { NOWHERE, "", "touch_stick_x", "", &settings.touch_moved[8][0], -4000, 4000, NULL },
    { NOWHERE, "", "touch_stick_y", "", &settings.touch_moved[8][1], -4000, 4000, NULL },
    { PC(CONTROLS), "Rumble", "rumble", "Hits, explosions, heavy weapons", &settings.rumble, 0, 2, strengths },
    { CONTROLS, "Control style", "control_style", "Modern: left and right turn the plane, L and R slide it", &settings.control_style, 0, 1, styles },
    { RIGHT_STICK, ON_3DS ? "C-Stick" : "Right stick", "right_stick", "In the original style. Twin-Stick: for controller type D", &settings.right_stick, 0, 2, sticks },
    { PC(RIGHT_STICK), "Swap sticks", "swap_sticks", "In flight: walk with the left stick, fly with the right one", &settings.swap_sticks, 0, 2, whens },
    { CONTROLS, ON_3DS ? "Invert Circle Pad" : "Invert left Y", "invert_left", ON_3DS ? "Up and down change places" : "Up and down change places on the left stick", &settings.invert_left, 0, 2, whens },
    { PC(RIGHT_STICK), "Invert right Y", "invert_right", "Up and down change places on the right stick", &settings.invert_right, 0, 2, whens },
    { PC(MOUSE_LINES), "Mouse steering", "mouse", "Turns the robot, points the plane. Its buttons: page Buttons", &settings.mouse, 0, 1, off_on },
    { PC(MOUSE_LINES), "Mouse speed", "mouse_speed", "How far you turn when you move it", &settings.mouse_speed, 1, 10, NULL },
    { PC(MOUSE_LINES), "Invert mouse Y", "invert_mouse", "Off: move it forward to point the plane up", &settings.invert_mouse, 0, 1, off_on },
    { CHEATS, "Infinite energy", "energy_stays", "Hits do no harm", &settings.energy_stays, 0, 1, off_on },
    { CHEATS, "Infinite time", "time_stays", "The clock of a stage stands still", &settings.time_stays, 0, 1, off_on },
    { CHEATS, "Infinite weapons", "weapon_stays", "A weapon you find never runs out", &settings.weapon_stays, 0, 1, off_on },
    { CHEATS, "Weapon", "weapon", "The robot always has this one, and it never runs out", &settings.weapon, 0, 3, weapons },
    { CHEATS, "Strong shots", "strong_shots", "Yours do four times the damage", &settings.strong_shots, 0, 1, off_on },
    { CHEATS, "All stages", "all_stages", "The stage menu goes on to all that aren't cleared", &settings.all_stages, 0, 1, off_on },
    { NOWHERE, "", "window_width", "", &settings.window_width, 0, 16384, NULL },
    { NOWHERE, "", "window_height", "", &settings.window_height, 0, 16384, NULL },
};
enum { LINES = SDL_arraysize(lines), LINKS = MAIN };
enum { SATURN = LINKS, MODERN, RESTART, QUIT, LEAVE, MAIN_ROWS };      /* what the first list has after the links */
/* The first list leads to a page for each subject */
static int shown, page = MAIN, line;
static int sure, restarts, quits;   /* sure: Restart or Quit was pressed once: that line */
static int slot, asking;            /* on the page of the buttons: which of a button's places; what is pressed next goes there */
                                    /* and on that of the save states: 0: save, 1: load */
static int state_line, said_at, state_asked;            /* the last slot used; which button the last message is for */
#define STATE_BUTTON (line * 2 + slot + 1)
static SDL_Surface *picture;
static SDL_Renderer *pen;

#if PHONE
/* The page Android: a driver to install, the phone's own one, those that are there, the disc */
static char drivers[DRIVERS][DRIVER_NAME];
static int driver_count;
enum { INSTALL, OWN, INSTALLED };
#define FULL_SPEED (INSTALLED + driver_count)
#define SPEED_TEST (FULL_SPEED + 1)
#define OTHER_DISC (FULL_SPEED + 2)
#define START_AGAIN (FULL_SPEED + 3)         /* only with another driver chosen than the one in use */

static void press_phone(void)
{
    if (line == INSTALL)
        phone_driver_install();
    else if (line == FULL_SPEED)
        settings.full_speed ^= 1;
    else if (line == SPEED_TEST)
        phone_test_start();
    else if (line == OTHER_DISC || line == START_AGAIN) {
        if (sure == line) {
            if (line == OTHER_DISC)
                phone_forget_disc();
            else
                phone_start_again();
            quits = 1;
        }
        sure = sure == line ? 0 : line;
    } else
        phone_driver_choose(line == OWN ? "" : drivers[line - INSTALLED]);
}

static const char *phone_row(int row)
{
    static char text[40];

    if (row == INSTALL)
        return "Install a driver...";
    if (row == FULL_SPEED)
        return settings.full_speed ? "GPU at full speed: On" : "GPU at full speed: Off";
    if (row == SPEED_TEST)
        return "Speed test";
    if (row == START_AGAIN)
        return sure == row ? "Restart: press again" : "Restart to use this driver";
    if (row == OTHER_DISC)
        return sure == row ? "Another disc: press again" : "Choose another disc";
    SDL_snprintf(text, sizeof text, "%s %.27s", !strcmp(phone_driver(), row == OWN ? "" : drivers[row - INSTALLED]) ? "*" : " ",
                 row == OWN ? "The phone's own driver" : drivers[row - INSTALLED]);
    return text;
}

static const char *phone_help(int row)
{
    if (row == FULL_SPEED)
        return "In stages that need it. Off: saves power. Adreno only";
    if (row == START_AGAIN)
        return "This run is lost, your saves stay";
    if (phone_driver_said() && row != OTHER_DISC)
        return phone_driver_said();
    if (row == SPEED_TEST)
        return "In a stage. Half a minute, then share the log";
    return row == INSTALL ? "For Adreno: Turnip, a .zip as it comes or a .so" : row == OTHER_DISC ?
        "Quits; the next start asks for it. Your saves stay" : phone_driver_waits() ? "The one with the * is used after a restart" :
        "The one with the * is in use";
}
#endif

static int rows(void)
{
    int i, n = 1;                           /* the way back */

#if PHONE
    if (page == ON_PHONE) {
        static Uint64 read;                 /* a new one may have come */
        if (!read || SDL_GetTicks() - read > 500) {
            driver_count = phone_drivers(drivers);
            read = SDL_GetTicks();
        }
        return OTHER_DISC + 2 + phone_driver_waits();
    }
#endif
    if (page == MAIN)
        return MAIN_ROWS;
    if (page == ABOUT)
        return 2;
    if (page == ON_STATES)
        return STATE_SLOTS + 1;
    if (page == ON_PAD)
        return BUTTONS + (ON_3DS ? 2 : 3);  /* and the first ones again, and those for modern pads */
    for (i = 0; i < LINES; i++)
        n += lines[i].page == page;
#if PHONE
    if (page == ON_TOUCH)
        n += 2;                             /* moves the buttons, and puts them back */
#endif
    return n;
}

/* The setting in a row of the page, or NULL */
static const Line *setting(int row)
{
    int i, n = 0;

    for (i = 0; i < LINES; i++)
        if (lines[i].page == page && n++ == row)
            return &lines[i];
    return NULL;
}

static void path_of(char *path, size_t size) { SDL_snprintf(path, size, "%ssettings.txt", save_folder()); }

void settings_set(const char *text)
{
    const char *p;
    int i;

    for (p = text; p && *p; p = SDL_strchr(p, '\n') ? SDL_strchr(p, '\n') + 1 : NULL) {
        for (i = 0; i < LINES; i++) {
            const size_t n = SDL_strlen(lines[i].key);
            if (!SDL_strncmp(p, lines[i].key, n) && p[n] == ' ')
                *lines[i].value = SDL_clamp(SDL_atoi(p + n), lines[i].low, lines[i].high);
        }
        for (i = 0; i < BUTTONS; i++) {     /* button_a 29 0 2002 */
            const size_t n = SDL_strlen(button_keys[i]);
            int b[SLOTS], k;
            if (!SDL_strncmp(p, "button_", 7) && !SDL_strncmp(p + 7, button_keys[i], n) && p[7 + n] == ' ' &&
                sscanf(p + 7 + n, "%d %d %d", &b[0], &b[1], &b[2]) == SLOTS)
                for (k = 0; k < SLOTS; k++)
                    bound[i][k] = b[k];
        }
    }
}

#ifndef BULKSLASH_N3DS                      /* it has no command line */
static int value_of(const Line *l, const char *text, int *value)
{
    char *end, word[40];
    long v;
    int i;

    for (i = 0; l->words && i <= l->high - l->low; i++) {
        SDL_snprintf(word, sizeof word, "%s lines", text);          /* 720 is 720 lines */
        if (same_word(text, l->words[i]) || same_word(word, l->words[i]) ||
            (same_word(text, "window") && !strcmp(l->words[i], "The window's"))) {
            *value = l->low + i;
            return 1;
        }
    }
    v = SDL_strtol(text, &end, 10);
    if (end == text || *end || v < l->low || v > l->high)
        return 0;
    *value = (int)v;
    return 1;
}

/* Z,Mouse 4,West: two keys or mouse buttons and one of the pad, in any order */
static void set_button(int button, const char *text)
{
    char name[64];
    int k, keys = 0, codes[SLOTS] = { 0 };

    while (*text) {
        const size_t n = strcspn(text + (*text == ','), ",") + (*text == ',');      /* a comma can be a key too */
        int code;
        SDL_strlcpy(name, text, SDL_min(n + 1, sizeof name));
        code = input_code_of(name);
        if (code < 0)
            fail("--button-%s: there is no key or button %s", button_keys[button], name);
        if (code >= 2000)
            codes[PAD_SLOT] = code;
        else if (code && keys < PAD_SLOT)
            codes[keys++] = code;
        text += n;
        text += *text == ',';
    }
    for (k = 0; k < SLOTS; k++)
        input_bind(button, k, codes[k]);
}

int settings_option(const char *name, const char *value)
{
    char words[400] = "";
    int i, k;

    for (i = 0; i < BUTTONS; i++)
        if (!SDL_strncasecmp(name, "button", 6) && same_word(name + 6, button_keys[i])) {
            set_button(i, value);
            return 2;
        }
    for (i = 0; i < LINES; i++) {
        const Line *l = &lines[i];
        if (l->page == NOWHERE || (!same_word(name, l->key) && !same_word(name, l->name)))      /* --hud is --panels-out */
            continue;
        if (value_of(l, value, l->value))
            return 2;
        if (l->words == off_on) {       /* --full-screen alone */
            *l->value = 1;
            return 1;
        }
        for (k = 0; l->words && k <= l->high - l->low; k++)
            SDL_snprintf(words + SDL_strlen(words), sizeof words - SDL_strlen(words), "%s%s", k ? ", " : "", l->words[k]);
        if (!l->words)
            SDL_snprintf(words, sizeof words, "%d to %d", l->low, l->high);
        fail("--%s can't be \"%s\", only: %s", name, value, words);
    }
    return 0;
}

void settings_help(void)
{
    int i, k, last = -1;

    for (i = 0; i < LINES; i++) {
        const Line *l = &lines[i];
        char name[40], *c;
        if (l->page == NOWHERE)
            continue;
        if (l->page != last)
            printf("\n%s\n", pages[last = l->page]);
        SDL_strlcpy(name, l->key, sizeof name);
        for (c = name; *c; c++)
            if (*c == '_')
                *c = '-';
        printf("  --%-18s ", name);
        for (k = 0; l->words && k <= l->high - l->low; k++)
            printf("%s%s", k ? " | " : "", strcmp(l->words[k], "The window's") ? l->words[k] : "Window");
        if (!l->words)
            printf("%d to %d", l->low, l->high);
        printf("\n");
    }
    printf("\nBUTTONS: --button-NAME KEY,KEY,PAD   for example --button-a \"Z,Mouse 4,West\"; none: nothing\n  names:");
    for (i = 0; i < BUTTONS; i++)
        printf(" %s", button_keys[i]);
    printf("\n  mouse: Mouse L, Mouse M, Mouse R, Mouse 4, Mouse 5, Wheel up, Wheel dn\n"
           "  pad: South, East, West, North, LB, RB, LT, RT, Start, L stick, R stick, D up, D down, D left, D right,\n"
           "       R up, R down, R left, R right (the right stick), Paddle 1 to Paddle 4\n");
}

#endif

void settings_read(void)
{
    char path[1024], *text;

    settings = ON_3DS ? modern : as_on_the_saturn;
    settings.control_style = 1;
#ifdef RENDERER_GLES
    settings.touch = 2;
    settings.far_view = settings.far_objects = 2;
    settings.more_effects = settings.speakers = settings.clear = settings.smooth_mesh = settings.smooth_films = 1;
    settings.film_motion = 2;           /* 60 is too much for it */
#endif
    input_defaults();
    path_of(path, sizeof path);
    text = SDL_LoadFile(path, NULL);
    settings_set(text);
    if (text && !SDL_strstr(text, "\n" KEYS))
        input_new_defaults();
    SDL_free(text);
}

void settings_text(char *text, size_t size)
{
    size_t n = 0;
    int i;

    for (i = 0; i < LINES; i++)
        n += (size_t)SDL_snprintf(text + n, size - n, "%s %d\n", lines[i].key, *lines[i].value);
    for (i = 0; i < BUTTONS; i++)
        n += (size_t)SDL_snprintf(text + n, size - n, "button_%s %d %d %d\n", button_keys[i], bound[i][0], bound[i][1], bound[i][2]);
    SDL_snprintf(text + n, size - n, KEYS);
}

void settings_write(void)
{
    char path[1024], text[4096];

    settings_text(text, sizeof text);
    path_of(path, sizeof path);
    if (!SDL_SaveFile(path, text, SDL_strlen(text)))
        fprintf(stderr, "bulkslash: the settings can't be kept: %s\n", SDL_GetError());
}

static int given_full_screen;

/* After the command line: what it says is only for this time */
void settings_given(void) { given_full_screen = settings.full_screen; }

/* --original, --modern: all but the window */
void settings_all(const Settings *s)
{
    const Settings was = settings;

    settings = *s;
    settings.full_screen = was.full_screen;
    settings.window_width = was.window_width;
    settings.window_height = was.window_height;
}

/* The window's size and full screen are kept at once, the rest when the menu closes */
void settings_write_window(void)
{
    const Settings now = settings;
    int keys[BUTTONS][SLOTS];

    SDL_memcpy(keys, bound, sizeof keys);
    settings_read();
    settings.window_width = now.window_width;
    settings.window_height = now.window_height;
    if (now.full_screen != given_full_screen)
        settings.full_screen = now.full_screen;
    settings_write();
    settings = now;
    SDL_memcpy(bound, keys, sizeof keys);
}

int menu_shown(void) { return shown; }

#if PHONE
static int moving;                          /* the player puts the buttons on the screen elsewhere */
#else
enum { moving = 0 };
#endif

static int fingered;                        /* a finger was the last to do something here */
static int padded;                          /* or a pad: the hints are for that */
static Uint64 seen_until;                   /* the controls on the screen, after something about them changed */

int menu_shows_touch(void)
{
#if PHONE
    if (shown && page == ON_TOUCH)
        return moving ? 2 : SDL_GetTicks() < seen_until;
#endif
    return 0;
}

int menu_quits(void) { return quits; }

int menu_restarts(void)
{
    const int yes = restarts;

    restarts = 0;
    return yes;
}

/* What a finger or the mouse holds in the menu */
static struct {
    SDL_FingerID id;
    int down, row, part;                    /* which finger, and what it came down on */
    int moves, slides, repeated;            /* the list; a number; the button is held */
    float x, y, scrolled;                   /* where it began */
    Uint64 since;
} touch;
static int crossed;                         /* the pad's cross went down, and that was seen to */
static Uint64 way_since;                    /* the pad points somewhere since then; 0: it has to let go first */

void menu_open(int by_finger)
{
    SDL_zero(touch);
    way_since = 0;
    fingered |= by_finger || (PHONE && !input_pad());
    touch_let_go();
    shown = 1;
    page = MAIN;
    line = asking = sure = 0;
}

void menu_after_state(void)
{
    if (!state_asked)
        return;
    state_asked = 0;
    menu_open(0);
    page = ON_STATES;
    line = state_line;
    slot = (said_at - 1) & 1;
}

static void close(void)
{
    shown = 0;
    settings_write();
}

static void preset(const Settings *s)
{
    const Settings was = settings;

    settings = *s;
    settings.volume = was.volume;
    settings.music_volume = was.music_volume;
    settings.effects_volume = was.effects_volume;
    settings.voice_volume = was.voice_volume;
    settings.night = was.night;
    settings.touch = was.touch;
    settings.touch_size = was.touch_size;
    settings.touch_opacity = was.touch_opacity;
    settings.touch_steering = was.touch_steering;
    settings.touch_stick = was.touch_stick;
    settings.touch_swapped = was.touch_swapped;
    SDL_memcpy(settings.touch_moved, was.touch_moved, sizeof was.touch_moved);
    settings.rumble = was.rumble;
    settings.right_stick = was.right_stick;
    settings.control_style = was.control_style;
    settings.swap_sticks = was.swap_sticks;
    settings.invert_left = was.invert_left;
    settings.invert_right = was.invert_right;
    settings.mouse = was.mouse;
    settings.mouse_speed = was.mouse_speed;
    settings.invert_mouse = was.invert_mouse;
    settings.energy_stays = was.energy_stays;
    settings.time_stays = was.time_stays;
    settings.weapon_stays = was.weapon_stays;
    settings.weapon = was.weapon;
    settings.strong_shots = was.strong_shots;
    settings.all_stages = was.all_stages;
    settings.full_screen = was.full_screen;
    settings.full_speed = was.full_speed;
    settings.show_fps = was.show_fps;
    settings.performance_log = was.performance_log;
    settings.window_width = was.window_width;
    settings.window_height = was.window_height;
}

static void change(int by)
{
    const Line *l = setting(line);

    if (page == ON_PAD)
        slot = (slot + by + SLOTS) % SLOTS;
    else if (page == ON_STATES)
        slot ^= 1;
    else if (l) {
        const int count = l->high - l->low + 1;
        if (l->value == &settings.fov)
            by *= 5;
        *l->value = l->words ? l->low + (*l->value - l->low + by + count) % count : SDL_clamp(*l->value + by, l->low, l->high);
#ifdef BULKSLASH_N3DS
        if (l->value == &settings.control_style)
            input_style();
#endif
        if (page == FINGERS)
            seen_until = SDL_GetTicks() + 1500;
    }
}

static void back(void)
{
    if (page == MAIN) {
        close();
        return;
    }
    line = page;                            /* on the link that led here */
    page = MAIN;
}

static int link_failed;

/* The menu closes for it: a state is made of the game between two frames */
static void press_state(void)
{
    const int is = state_slot(line)->is;

    if (!states_work() || (slot && is != STATE_GOOD))       /* help_now() says why */
        return;
    said_at = 0;
    if (is != STATE_EMPTY && sure != STATE_BUTTON) {
        sure = STATE_BUTTON;
        return;
    }
    sure = 0;
    state_line = line;
    said_at = STATE_BUTTON;
    state_asked = 1;
    state_ask(!slot, line);
    close();
}

static void press(void)
{
    if (page == ON_STATES) {
        press_state();
        return;
    }
    if (page == ABOUT) {
        link_failed = !SDL_OpenURL("https://github.com/wootbeer");
        if (link_failed)
            log_line("the link doesn't open: %s", SDL_GetError());
        return;
    }
#if PHONE
    if (page == ON_TOUCH && line == rows() - 3) {
        touch_let_go();
        moving = 1;
        return;
    }
    if (page == ON_TOUCH && line == rows() - 2) {
        if (sure == line) {
            SDL_zeroa(settings.touch_moved);
            settings.touch_size = as_on_the_saturn.touch_size;
            settings.touch_opacity = as_on_the_saturn.touch_opacity;
            settings.touch_steering = as_on_the_saturn.touch_steering;
            settings.touch_stick = settings.touch_swapped = 0;
        }
        sure = sure == line ? 0 : line;
        return;
    }
    if (page == ON_PHONE && line < rows() - 1) {
        press_phone();
        if (quits)
            close();
        return;
    }
#endif
    if (page == MAIN && line < LINKS) {
        page = line;
        line = slot = link_failed = 0;
        if (page == ON_STATES) {
            state_look();
            line = state_line;
            said_at = 0;
        }
    } else if (page == MAIN && (line == RESTART || line == QUIT)) {
        if (sure == line) {
            restarts = line == RESTART;
            quits = line == QUIT;
#if PHONE
            if (restarts && phone_driver_waits()) {     /* that needs the whole app to start again */
                phone_start_again();
                restarts = 0;
                quits = 1;
            }
#endif
            close();
        }
        sure = sure == line ? 0 : line;
    } else if (page == MAIN) {
        if (!fingered || sure == line)
            preset(line == SATURN ? &as_on_the_saturn : &modern);
        sure = fingered && sure != line ? line : 0;         /* a finger slips easily */
    }
    else if (page == ON_PAD && line == BUTTONS)
        input_defaults_all();
    else if (page == ON_PAD && line == BUTTONS + 1)
        input_modern_pad();
    else if (page == ON_PAD)
        asking = 1;
    else
        change(1);
}

/* ---- where all is ---- */

static float place_x, place_y, place_size = 1;      /* of the menu's 320 by 240 in the window */

void menu_place(float x, float y, float size)
{
    place_x = x;
    place_y = y;
    place_size = size;
}

enum { CELL = 72 };
static float cell_x(int k) { return (float)(96 + CELL * k - 4 * (k > 0)); }

/* The key, mouse button or button of the pad that was asked for. Those of the menu itself stay what they are, and so do
 * F11 for the full screen and Escape, which here means: nothing. */
static int answer(const SDL_Event *e)
{
    int pad, code;

    if (e->type == SDL_EVENT_FINGER_DOWN) {
        asking = 0;
        return 1;
    }
    if (e->type == SDL_EVENT_QUIT)
        return 0;
    if (e->type == SDL_EVENT_KEY_DOWN && (e->key.scancode == SDL_SCANCODE_ESCAPE || e->key.scancode == SDL_SCANCODE_F1)) {
        asking = 0;
        return 1;
    }
    if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && !ON_3DS && slot != PAD_SLOT) {         /* there may be no keyboard */
        asking = 0;
        return 1;
    }
    code = input_code(e, &pad);
    if (!code || code == SDL_SCANCODE_F11 || pad != (ON_3DS || slot == PAD_SLOT))
        return e->type == SDL_EVENT_KEY_DOWN && code != SDL_SCANCODE_F11;
    if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && e->gbutton.button == SDL_GAMEPAD_BUTTON_BACK) {
        asking = 0;
        return 1;
    }
    input_bind(line, slot, code);
    asking = 0;
    return 1;
}

/* ---- the lines: as large as a finger needs them, with buttons to change them. A finger or the wheel moves them up and down ---- */

enum { LIST = 30, LIST_END = 206, TALL = 24, STATE_SAVE = 214, STATE_LOAD = 265, LESS = 162, WORD = 190, MORE = 286, EDGE = 314, NOTHING = -1, TO_BACK = -2, TO_CLOSE = -3 };
enum { WHOLE, ON_LESS, ON_MORE, ON_WORD, ON_SLOT };                 /* the parts of a line */
static float scrolled;
static int scrolled_page = -1;

static int tall(void) { return page == ON_STATES ? STATE_HIGH + 4 : TALL; }
static int most_rows(void) { return (LIST_END - LIST) / tall(); }       /* that are seen at once */
static float list_top(void) { return page == ON_PAD ? LIST + 12 : LIST; }

/* The way back has a button of its own */
static int big_rows(void) { return rows() - 1; }

/* Where a line is; the first page has two rows of them */
static SDL_FRect big_row(int row)
{
    const int half = (big_rows() + 1) / 2;

    if (page == MAIN) {
        const int high = SDL_min((LIST_END - LIST) / half, TALL);
        return (SDL_FRect){ row < half ? 6 : 162, LIST + 2 + (float)(row % half * high), 152, (float)high - 2 };
    }
    if (page == ABOUT)
        return (SDL_FRect){ 40, 100, 240, TALL - 2 };
    return (SDL_FRect){ 6, list_top() + 2 + (float)(row * tall()) - scrolled, 308, (float)tall() - 2 };
}

static void scroll_to(float y)
{
    const float most = page == MAIN || page == ABOUT ? 0 : (float)(big_rows() * tall()) + 2 - (LIST_END - list_top());

    scrolled = SDL_clamp(y, 0.0f, SDL_max(most, 0.0f));
}

/* On another page it begins at the top, or where the chosen line can be seen */
static void right_scroll(void)
{
    if (scrolled_page == page)
        return;
    scrolled_page = page;
    scroll_to((float)((line - most_rows() + 2) * tall()));
}

static void find_part(float x, float y)
{
    int i;

    touch.row = NOTHING;
    touch.part = WHOLE;
    if (y < LIST - 2) {
        touch.row = x >= 252 ? TO_CLOSE : x < 72 && page != MAIN ? TO_BACK : NOTHING;
        return;
    }
    for (i = 0; i < big_rows() && y >= list_top() && y < LIST_END; i++) {
        const SDL_FRect r = big_row(i);
        if (x < r.x - 6 || x >= r.x + r.w + 6 || y < r.y - 1 || y >= r.y + r.h + 1)
            continue;
        touch.row = i;
        if (setting(i))
            touch.part = x < LESS - 10 ? WHOLE : x < WORD + 4 ? ON_LESS : x < MORE - 4 ? ON_WORD : ON_MORE;
        else if (page == ON_STATES)
            touch.part = x < STATE_SAVE - 2 ? WHOLE : x < STATE_LOAD - 1 ? ON_SLOT : ON_SLOT + 1;
        else if (page == ON_PAD && i < BUTTONS)
            touch.part = x < cell_x(0) - 4 ? WHOLE : x < cell_x(1) - 4 ? ON_SLOT : x < cell_x(2) - 4 ? ON_SLOT + 1 : ON_SLOT + 2;
    }
}

/* The speed test hides the menu */
static int testing(void)
{
#if PHONE
    char text[8];
    return phone_test(text, sizeof text);
#else
    return 0;
#endif
}

static void stop_test(void)
{
#if PHONE
    phone_test_stop();
#endif
}

/* A number has a bar for its values */
static void slide(float x)
{
    const Line *l = setting(line);
    const float part = SDL_clamp((x - WORD - 6) / (MORE - WORD - 12), 0.0f, 1.0f);
    const int step = l->value == &settings.fov ? 5 : 1;

    *l->value = SDL_clamp((int)lroundf(((float)l->low + part * (float)(l->high - l->low)) / (float)step) * step, l->low, l->high);
    if (page == FINGERS)
        seen_until = SDL_GetTicks() + 1500;
}

static void tap(void)
{
    if (touch.row == TO_CLOSE)
        close();
    else if (touch.row == TO_BACK)
        back();
    if (touch.row < 0 || touch.repeated)
        return;
    line = touch.row;
    if (touch.part == ON_LESS || touch.part == ON_MORE)
        change(touch.part == ON_LESS ? -1 : 1);
    else if (touch.part == ON_WORD && setting(line)->words)
        change(1);
    else if (touch.part == ON_WORD)
        slide(touch.x);
    else if (touch.part >= ON_SLOT) {
        slot = touch.part - ON_SLOT;
        press();
    } else if (!setting(line) && page != ON_STATES && !(page == ON_PAD && line < BUTTONS))
        press();                            /* else its help is shown */
}

/* < and > of a number go on while they are held */
static void repeat(void)
{
    const Uint64 now = SDL_GetTicks();

    if (!touch.down || touch.moves || touch.row < 0 || (touch.part != ON_LESS && touch.part != ON_MORE) || setting(touch.row)->words ||
        now - touch.since < (touch.repeated ? 110 : 400))
        return;
    touch.repeated = 1;
    touch.since = now;
    line = touch.row;
    change(touch.part == ON_LESS ? -1 : 1);
}

/* A finger or the mouse, in the screen's dots. type: as for a finger */
static void pointer(Uint32 type, SDL_FingerID id, float x, float y)
{
    x = (x - place_x) / place_size;
    y = (y - place_y) / place_size;
    if (type == SDL_EVENT_FINGER_DOWN) {
        if (touch.down && touch.id != id)
            return;
        SDL_zero(touch);
        touch.id = id;
        touch.down = 1;
        touch.x = x;
        touch.y = y;
        touch.since = SDL_GetTicks();
        touch.row = NOTHING;
        right_scroll();
        touch.scrolled = scrolled;
        find_part(x, y);
        return;
    }
    if (!touch.down || touch.id != id)
        return;
    if (!touch.moves && !touch.slides && !touch.repeated) {
        const float far_x = SDL_fabsf(x - touch.x), far_y = SDL_fabsf(y - touch.y);
        if (touch.part == ON_WORD && touch.row >= 0 && !setting(touch.row)->words && far_x > 4 && far_x > far_y) {
            touch.slides = 1;
            line = touch.row;
        } else if (far_y > 7 || far_x > 24)
            touch.moves = 1;
    }
    if (touch.slides)
        slide(x);
    else if (touch.moves)
        scroll_to(touch.scrolled + touch.y - y);
    if (type == SDL_EVENT_FINGER_UP || type == SDL_EVENT_FINGER_CANCELED) {
        touch.down = 0;
        if (type == SDL_EVENT_FINGER_UP && !touch.moves && !touch.slides)
            tap();
    }
}

static void finger(const SDL_Event *e)
{
    float x, y;

    fingered = 1;
    touch_at(e, &x, &y);
    pointer(e->type, e->tfinger.fingerID, x, y);
}

/* The line under it is the chosen one. 1: the right button, back */
static int mouse(const SDL_Event *e)
{
    const int moves = e->type == SDL_EVENT_MOUSE_MOTION;
    SDL_Window *w = SDL_GetWindowFromID(moves ? e->motion.windowID : e->button.windowID);
    const float dots = w ? SDL_GetWindowPixelDensity(w) : 1;
    const float x = (moves ? e->motion.x : e->button.x) * dots, y = (moves ? e->motion.y : e->button.y) * dots;

    if (e->type == SDL_EVENT_MOUSE_WHEEL) {
        scroll_to(scrolled - e->wheel.y * (float)tall());
        return 0;
    }
    if (!moves)
        fingered = padded = 0;
    if (moves && !touch.down) {
        right_scroll();
        find_part((x - place_x) / place_size, (y - place_y) / place_size);
        if (touch.row >= 0)
            line = touch.row;
        if (touch.row >= 0 && touch.part >= ON_SLOT)
            slot = touch.part - ON_SLOT;
    } else if (moves)
        pointer(SDL_EVENT_FINGER_MOTION, 0, x, y);
    else if (e->button.button == SDL_BUTTON_LEFT)
        pointer(e->type == SDL_EVENT_MOUSE_BUTTON_DOWN ? SDL_EVENT_FINGER_DOWN : SDL_EVENT_FINGER_UP, 0, x, y);
    return e->type == SDL_EVENT_MOUSE_BUTTON_DOWN && e->button.button == SDL_BUTTON_RIGHT;
}

/* By keys or a pad. 1: one that nobody sees was chosen, as after a finger: at first it is only shown */
static int is_hidden(int was_finger)
{
    const float y = (float)(line * tall() + tall() / 2) - scrolled;

    if (page == MAIN)
        return was_finger && line != sure;
    if (scrolled_page != page || (y >= 0 && y < LIST_END - list_top()))
        return 0;
    line = SDL_clamp((int)(scrolled / (float)tall()) + (y < 0 ? 1 : most_rows() - 2), 0, big_rows() - 1);
    return 1;
}

/* The chosen line can be seen */
static void show_line(void)
{
    const float y = (float)(line * tall()), high = LIST_END - list_top();

    right_scroll();
    if (y < scrolled)
        scroll_to(y);
    else if (y + (float)tall() + 2 > scrolled + high)
        scroll_to(y + (float)tall() + 2 - high);
}

/* "Press again" is only for the line that asked */
static void settle(void)
{
    if (page == ON_STATES ? sure != STATE_BUTTON : (page != MAIN && page <= CHEATS) || line != sure)
        sure = 0;
}

/* What the pad's cross, its stick and the arrow keys do */
static void go(int x, int y)
{
    const int count = big_rows();

    if (y)
        line = (line + count + y) % count;
    else if (x && page == MAIN)             /* the other row */
        line = SDL_min(line < (count + 1) / 2 ? line + (count + 1) / 2 : line - (count + 1) / 2, count - 1);
    else if (x)
        change(x);
    show_line();
    settle();
}

/* The cross goes on while it is held, and the stick does the same as the cross. Words don't go on: they would run by */
static void hold_way(void)
{
    static int was_x, was_y, again;
    const Uint64 now = SDL_GetTicks();
    const Line *l = setting(line);
    int x, y, first;

    input_pad_way(&x, &y);
    if (!x && !y) {
        way_since = now;
        was_x = was_y = again = crossed = 0;
        return;
    }
    if (!way_since || asking)
        return;
    first = x != was_x || y != was_y;
    was_x = x;
    was_y = y;
    if (first) {
        way_since = now;
        again = 0;
        if (crossed) {                      /* menu_event() did it */
            crossed = 0;
            return;
        }
    } else if (now - way_since < (again ? 110 : 400) || (x && (!l || l->words)))
        return;
    else {
        again = 1;
        way_since = now;
    }
    if (is_hidden(fingered))
        show_line();
    else
        go(x, y);
    fingered = 0;
    padded = 1;
    touch.down = 0;
}

int menu_event(const SDL_Event *e)
{
    const int was_finger = fingered;
    int up = 0, down = 0, left = 0, right = 0, yes = 0, no = 0, open = 0, clear = 0;

    if (shown && asking) {
        const int used = answer(e);
        if (!asking)
            way_since = 0;                  /* the cross that was chosen doesn't move the line too */
        return used;
    }
#if PHONE
    if (shown && moving) {
        if (e->type == SDL_EVENT_FINGER_DOWN || e->type == SDL_EVENT_FINGER_MOTION || e->type == SDL_EVENT_FINGER_UP ||
            e->type == SDL_EVENT_FINGER_CANCELED)
            moving = !touch_place(e);
        else if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN || e->type == SDL_EVENT_KEY_DOWN)
            moving = 0;
        else
            return 0;
        if (!moving)
            settings_write();
        return 1;
    }
#endif
    if (e->type == SDL_EVENT_KEY_DOWN) {
        const SDL_Scancode k = e->key.scancode;
        padded &= PHONE && k == SDL_SCANCODE_F1;
        fingered &= PHONE && k == SDL_SCANCODE_F1;          /* Android's Back is that too */
        open = k == SDL_SCANCODE_F1 && !e->key.repeat;
        up = k == SDL_SCANCODE_UP;
        down = k == SDL_SCANCODE_DOWN;
        left = k == SDL_SCANCODE_LEFT;
        right = k == SDL_SCANCODE_RIGHT;
        yes = (k == SDL_SCANCODE_RETURN || k == SDL_SCANCODE_Z || k == SDL_SCANCODE_SPACE) && !e->key.repeat;
        clear = k == SDL_SCANCODE_DELETE || (k == SDL_SCANCODE_BACKSPACE && page == ON_PAD);
        no = k == SDL_SCANCODE_ESCAPE || (k == SDL_SCANCODE_BACKSPACE && !clear);
        if (shown && (k == SDL_SCANCODE_F11 || (k == SDL_SCANCODE_RETURN && e->key.mod & SDL_KMOD_ALT)))
            return 0;                               /* full screen */
    } else if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) {
        const int b = e->gbutton.button;
        fingered = 0;
        padded = 1;
        open = b == SDL_GAMEPAD_BUTTON_BACK;
        up = b == SDL_GAMEPAD_BUTTON_DPAD_UP;
        down = b == SDL_GAMEPAD_BUTTON_DPAD_DOWN;
        left = b == SDL_GAMEPAD_BUTTON_DPAD_LEFT;
        right = b == SDL_GAMEPAD_BUTTON_DPAD_RIGHT;
        yes = b == SDL_GAMEPAD_BUTTON_SOUTH || b == SDL_GAMEPAD_BUTTON_START;
        no = b == SDL_GAMEPAD_BUTTON_EAST;
        clear = b == SDL_GAMEPAD_BUTTON_WEST;
    } else if (shown && testing() && (e->type == SDL_EVENT_MOUSE_MOTION || e->type == SDL_EVENT_MOUSE_BUTTON_DOWN))
        return 1;
    else if (shown && (e->type == SDL_EVENT_MOUSE_MOTION || e->type == SDL_EVENT_MOUSE_BUTTON_DOWN || e->type == SDL_EVENT_MOUSE_BUTTON_UP ||
                         e->type == SDL_EVENT_MOUSE_WHEEL)) {
        no = mouse(e);
        if (!no) {
            settle();
            return 1;
        }
    } else if (shown && (e->type == SDL_EVENT_FINGER_DOWN || e->type == SDL_EVENT_FINGER_MOTION || e->type == SDL_EVENT_FINGER_UP ||
                         e->type == SDL_EVENT_FINGER_CANCELED)) {
        if (testing()) {
            if (e->type == SDL_EVENT_FINGER_DOWN)
                stop_test();
            return 1;
        }
        finger(e);
        settle();
        return 1;
    } else
        return 0;
    if (!shown) {
        if (open)
            menu_open(0);
        return open;
    }
    if (testing()) {
        if (open || no)
            stop_test();
        return 1;
    }
    touch.down = 0;
    crossed = e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && (up || down || left || right);
    if (open)
        close();
    else if (no)
        back();
    else if ((up || down || left || right || yes || clear) && is_hidden(was_finger))
        ;
    else if (up || down || left || right)
        go(right - left, down - up);
    else if (yes)
        press();
    else if (clear && page == ON_PAD && line < BUTTONS)
        input_bind(line, slot, 0);
    show_line();
    settle();
    return 1;
}

static void write(float x, float y, int bright, const char *text)
{
    SDL_SetRenderDrawColor(pen, 0, 0, 0, 255);
    SDL_RenderDebugText(pen, x + 1, y + 1, text);
    if (bright)
        SDL_SetRenderDrawColor(pen, 255, 220, 60, 255);
    else
        SDL_SetRenderDrawColor(pen, 200, 220, 240, 255);
    SDL_RenderDebugText(pen, x, y, text);
}

static void fill(float x, float y, float w, float h, int r, int g, int b, int a)
{
    const SDL_FRect box = { x, y, w, h };

    SDL_SetRenderDrawColor(pen, (Uint8)r, (Uint8)g, (Uint8)b, (Uint8)a);
    SDL_RenderFillRect(pen, &box);
}

static float width_of(const char *text) { return (float)SDL_strlen(text) * 8; }

static void need_pen(void)
{
    if (pen)
        return;
    picture = SDL_CreateSurface(WIDTH, HEIGHT, SDL_PIXELFORMAT_RGBA32);
    pen = picture ? SDL_CreateSoftwareRenderer(picture) : NULL;
    if (!pen)
        fail("No menu: %s", SDL_GetError());
}

SDL_Surface *menu_fps(int count)
{
    char text[16];

    need_pen();
    SDL_snprintf(text, sizeof text, "%d FPS", count);
    SDL_SetRenderDrawBlendMode(pen, SDL_BLENDMODE_NONE);
    SDL_SetRenderDrawColor(pen, 0, 0, 0, 0);
    SDL_RenderClear(pen);
    fill(WIDTH - 8 - width_of(text), 2, width_of(text) + 6, 12, 0, 0, 0, 150);
    write(WIDTH - 5 - width_of(text), 4, 1, text);
    SDL_RenderPresent(pen);
    return picture;
}

SDL_Surface *menu_loading(float done)
{
    const SDL_FRect frame = { 70, 124, 180, 10 }, bar = { 72, 126, 176 * SDL_clamp(done, 0.0f, 1.0f), 6 };

    need_pen();
    SDL_SetRenderDrawBlendMode(pen, SDL_BLENDMODE_NONE);
    SDL_SetRenderDrawColor(pen, 8, 16, 48, 255);
    SDL_RenderClear(pen);
#ifdef RENDERER_GLES
    {                                           /* BULKSLASH_ACCENT, "#rrggbb": the color of the handheld's own menu */
        const char *given = SDL_getenv("BULKSLASH_ACCENT");
        const Uint32 c = given && given[0] == '#' && SDL_strlen(given) == 7 ? (Uint32)SDL_strtoul(given + 1, NULL, 16) : 0x4A9FE0;
        SDL_SetRenderDrawColor(pen, (Uint8)(c >> 16), (Uint8)(c >> 8), (Uint8)c, 255);
        SDL_RenderDebugText(pen, 120, 84, "BULK SLASH");
        SDL_RenderRect(pen, &frame);
        SDL_RenderFillRect(pen, &bar);
        write(120, 106, 0, "Loading...");
    }
#else
    write(120, 84, 1, "BULK SLASH");
    write(80, 106, 0, "Preparing graphics...");
    SDL_SetRenderDrawColor(pen, 120, 160, 220, 255);
    SDL_RenderRect(pen, &frame);
    SDL_SetRenderDrawColor(pen, 255, 220, 60, 255);
    SDL_RenderFillRect(pen, &bar);
    write(48, 146, 0, "The first start takes longer");
#endif
    SDL_RenderPresent(pen);
    return picture;
}

/* What a line is for, on two lines if it has to */
static void write_two(float x, float y, const char *text)
{
    enum { MOST = 32 };
    char first[MOST + 1];
    size_t n = SDL_strlen(text);

    if (n > MOST) {
        for (n = MOST; n && text[n] != ' '; n--)
            ;
        write(x, y + 10, 0, text + n + 1);
    }
    SDL_strlcpy(first, text, n + 1);
    write(x, y, 0, first);
}

static void button(SDL_FRect r, int here, int down)
{
    if (down)
        fill(r.x, r.y, r.w, r.h, 136, 112, 40, 255);
    else
        fill(r.x, r.y, r.w, r.h, here ? 56 : 32, here ? 100 : 60, here ? 200 : 128, 255);
    if (here)
        SDL_SetRenderDrawColor(pen, 255, 220, 60, 255);
    else
        SDL_SetRenderDrawColor(pen, 120, 160, 220, 255);
    SDL_RenderRect(pen, &r);
}

static void big_word(SDL_FRect r, int bright, const char *text)
{
    write(SDL_floorf(r.x + (r.w - width_of(text)) / 2), SDL_floorf(r.y + (r.h - 8) / 2), bright, text);
}

static void draw_state(SDL_FRect r, int row, int here, int held)
{
    const StateSlot *s = state_slot(row);
    const SDL_FRect picture_at = { r.x + 2, r.y + 1, STATE_WIDE, STATE_HIGH };
    char text[16];
    int k;

    if (here)
        fill(r.x, r.y, STATE_SAVE - 2 - r.x, r.h, 40, 72, 150, 255);
    fill(picture_at.x, picture_at.y, picture_at.w, picture_at.h, 4, 8, 24, 255);
#ifdef BULKSLASH_N3DS
    if (s->wide > 0)
        menu_dots(pen, picture_at.x + (picture_at.w - (float)s->wide) / 2, picture_at.y + (picture_at.h - (float)s->high) / 2, s->wide, s->high, s->dots);
#else
    if (s->wide > 0) {
        SDL_Surface *small = SDL_CreateSurfaceFrom(s->wide, s->high, SDL_PIXELFORMAT_RGBA32, (void *)(uintptr_t)s->dots, s->wide * 4);
        SDL_Texture *t = small ? SDL_CreateTextureFromSurface(pen, small) : NULL;
        const SDL_FRect to = { SDL_floorf(picture_at.x + (picture_at.w - (float)s->wide) / 2), SDL_floorf(picture_at.y + (picture_at.h - (float)s->high) / 2),
                               (float)s->wide, (float)s->high };
        if (t)
            SDL_RenderTexture(pen, t, NULL, &to);
        SDL_DestroyTexture(t);
        SDL_DestroySurface(small);
    }
#endif
    SDL_snprintf(text, sizeof text, "Slot %d", row + 1);
    write(82, r.y + 4, here, text);
    write(82, r.y + 17, here, s->is == STATE_EMPTY ? "Empty" : s->is == STATE_GOOD ? s->where : s->is == STATE_OTHER ? "Other version" : "Damaged");
    write(82, r.y + 30, 0, s->when);
    for (k = 0; k < 2; k++) {
        const SDL_FRect b = { k ? STATE_LOAD : STATE_SAVE, r.y + 8, 49, 26 };
        const int chosen = here && k == slot, again = chosen && sure == STATE_BUTTON;
        if (k && s->is != STATE_GOOD && !chosen)
            continue;                       /* nothing to load */
        button(b, chosen, held == ON_SLOT + k);
        big_word(b, chosen, again ? "Sure?" : k ? "Load" : "Save");
    }
}

static void draw_big_row(int row)
{
    const SDL_FRect r = big_row(row);
    const Line *l = setting(row);
    const int here = row == line, held = touch.down && !touch.moves && touch.row == row ? touch.part : -1;
    const float y = r.y + (r.h - 8) / 2;
    char text[40];
    int k;

    if (r.y + r.h < list_top() || r.y > LIST_END)
        return;
    if (l) {
        const SDL_FRect less = { LESS, r.y, WORD - LESS, r.h }, more = { MORE, r.y, EDGE - MORE, r.h };
        if (here)
            fill(r.x, r.y, LESS - r.x, r.h, 40, 72, 150, 255);
        write(8, y, here, l->name);
        button(less, 0, held == ON_LESS);
        big_word(less, 1, "<");
        button(more, 0, held == ON_MORE);
        big_word(more, 1, ">");
        SDL_snprintf(text, sizeof text, "%d", *l->value);
        if (l->words)
            SDL_strlcpy(text, l->words[*l->value - l->low], sizeof text);
        big_word((SDL_FRect){ WORD, l->words ? r.y : r.y - 3, MORE - WORD, r.h }, here, text);
        if (!l->words) {
            const float wide = MORE - WORD - 12, at = wide * (float)(*l->value - l->low) / (float)(l->high - l->low);
            fill(WORD + 6, r.y + 16, wide, 2, 90, 120, 180, 255);
            fill(WORD + 4 + at, r.y + 14, 4, 6, 255, 220, 60, 255);
        }
        return;
    }
    if (page == ON_STATES) {
        draw_state(r, row, here, held);
        return;
    }
    if (page == ON_PAD && row < BUTTONS) {
        write(8, y, here, button_names[row]);
        for (k = 0; k < SLOTS; k++) {
            const SDL_FRect cell = { cell_x(k) - 4, r.y, (k < SLOTS - 1 ? cell_x(k + 1) - 4 : EDGE) - cell_x(k) + 2, r.h };
            const int chosen = here && k == slot;
            button(cell, chosen, held == ON_SLOT + k);
            big_word(cell, chosen, chosen && asking ? "press..." : input_name(bound[row][k]));
        }
        return;
    }
    button(r, here && (page != MAIN || !fingered || sure == row), held == WHOLE);
    if (page == MAIN)
        SDL_strlcpy(text, sure == row && row >= LINKS ? (fingered ? "Tap again" : "Press again") : row < LINKS ? links[row] : row == SATURN ? "Original preset" :
                    row == MODERN ? "Modern preset" : row == RESTART ? "Restart the game" : "Quit", sizeof text);
    else if (page == ABOUT)
        SDL_strlcpy(text, "github.com/wootbeer", sizeof text);
#if PHONE
    else if (page == ON_PHONE)
        SDL_strlcpy(text, phone_row(row), sizeof text);
    else if (page == ON_TOUCH)
        SDL_strlcpy(text, row == rows() - 3 ? "Move the buttons..." : sure == row ? fingered ? "Default: tap again" : "Default: press again" : "Default", sizeof text);
#endif
    else
        SDL_strlcpy(text, row == BUTTONS ? "Default" : "Modern pad", sizeof text);
    big_word(r, here || (page == MAIN && sure == row && row >= LINKS), text);
}

static const char *state_help(void)
{
    const int is = state_slot(line)->is;

    if (!states_work())
        return "They can't be used here: see log.txt";
    if (sure)
        return slot ? fingered ? "Tap again: what you play now is lost" : "Press again: what you play now is lost" :
            fingered ? "Tap again: the state in this slot is lost" : "Press again: the state in this slot is lost";
    if (said_at == STATE_BUTTON && state_said()[0])
        return state_said();
    if (slot)
        return is == STATE_GOOD ? "Go on from there" : is == STATE_EMPTY ? "This slot is empty" : is == STATE_OTHER ?
            "It is from another version of the program, or from another disc" : "This state is damaged";
    return "Your normal saves aren't touched";
}

/* What the chosen line is for */
static const char *help_now(void)
{
    const char *help;

    if (asking)
        help = ON_3DS ? fingered ? "Press a button. Tap: cancel" : "Press a button. SELECT: cancel" : slot == PAD_SLOT ? fingered ? "A button of the pad. Tap: cancel" : padded ? "A button of the pad. Back: cancel" : "A button of the pad, or Escape" :
            fingered ? "A key or a mouse button. Tap: cancel" : padded ? "Key, mouse, wheel. Any pad button: cancel" : "Key, mouse, wheel, or Escape";
    else if (page == MAIN)
        help = line < LINKS ? link_helps[line] : line == SATURN ? (ON_3DS ? "A 4:3 picture, with the HUD in it" : "Picture and sound as on the Saturn") : line == MODERN ?
            (ON_3DS ? "Wide, with the HUD on the lower screen" : "Widescreen, smooth motion, effects, better sound") : sure ? fingered ? "Tap something else to cancel" : PHONE || ON_3DS ? "Move away to cancel" : "Move away or press Esc to cancel" :
            line == RESTART ? "From the title. This run is lost, your saves stay" : line == QUIT ? "This run is lost, your saves stay" : "";
    else if (page == ABOUT)
        help = link_failed ? "It doesn't open here: github.com/wootbeer" : "A fan project, not affiliated with the rights holders";
#if PHONE
    else if (page == ON_PHONE)
        help = phone_help(line);
    else if (page == ON_TOUCH && line >= rows() - 3)
        help = line == rows() - 3 ? "Each one, and the stick" : "Places, size, opacity and steering as at first";
#endif
    else if (page == ON_STATES)
        help = state_help();
    else if (page == ON_PAD)
        help = line < BUTTONS ? button_helps[line] : line == BUTTONS + 1 ?
            "Triggers fire and jump, LB and RB turn or slide. Keys stay" : "Sets all buttons back to how they were at first";
    else
        help = setting(line)->help;
    return help;
}

static void draw_about(void)
{
    big_word((SDL_FRect){ 0, 60, 320, 8 }, 1, "Bulk Slash port by wootbeer");
    big_word((SDL_FRect){ 0, 76, 320, 8 }, 0, "Version " BULKSLASH_VERSION);
}

static void write_hint(void)
{
    const char *const yes = padded ? input_name(PAD + SDL_GAMEPAD_BUTTON_SOUTH) : "Enter", *const no = padded ? input_name(PAD + SDL_GAMEPAD_BUTTON_EAST) : "Esc";
    char text[64];

    if (page == MAIN)
        SDL_snprintf(text, sizeof text, "%s: open     %s: close", yes, no);
    else if (page == ON_STATES)
        SDL_snprintf(text, sizeof text, "< >: pick  %s: press  %s: back", yes, no);
    else if (page == ON_PAD)
        SDL_snprintf(text, sizeof text, "%s: set  %s: none  %s: back", yes, padded ? input_name(PAD + SDL_GAMEPAD_BUTTON_WEST) : "Del", no);
    else
        SDL_snprintf(text, sizeof text, "< >: change     %s: back", no);
    write(12, LIST_END + 21, 0, text);
}

static void draw_menu(void)
{
    static const char *const heads[SLOTS] = { ON_3DS ? "" : "Key", ON_3DS ? "Buttons" : "/ mouse", ON_3DS ? "" : "Pad" };
    const SDL_FRect box = { 0, 0, WIDTH, HEIGHT }, to_back = { 4, 4, 64, 20 }, to_close = { 260, 4, 56, 20 };
    const SDL_Rect list = { 0, (int)list_top(), WIDTH, LIST_END - (int)list_top() };
    const float all = (float)(big_rows() * tall()) + 2;
    const char *help;
    int i;

    right_scroll();
    scroll_to(scrolled);
    if (line >= big_rows())
        line = 0;
    hold_way();
    repeat();
    fill(0, 0, WIDTH, HEIGHT, 8, 16, 48, 236);
    fill(0, 0, WIDTH, LIST - 2, 24, 48, 112, 245);
    fill(0, LIST - 2, WIDTH, 1, 255, 220, 60, 255);
    SDL_SetRenderDrawColor(pen, 120, 160, 220, 255);
    SDL_RenderRect(pen, &box);
    if (page == MAIN)
        write(12, 10, 0, "BULK SLASH");
    else {
        button(to_back, 0, touch.down && touch.row == TO_BACK);
        big_word(to_back, 1, "< Back");
    }
    button(to_close, 0, touch.down && touch.row == TO_CLOSE);
    big_word(to_close, 1, "Close");
    big_word((SDL_FRect){ 0, 4, WIDTH, 20 }, 0, pages[page]);
    for (i = 0; page == ON_PAD && i < SLOTS; i++)
        write(cell_x(i), LIST + 2, 0, heads[i]);
    if (page == ABOUT)
        draw_about();
    SDL_SetRenderClipRect(pen, &list);
    for (i = 0; i < big_rows(); i++)
        draw_big_row(i);
    SDL_SetRenderClipRect(pen, NULL);
    if (page != MAIN && all > (float)list.h)            /* there is more */
        fill(WIDTH - 4, (float)list.y + scrolled * (float)list.h / all, 2, (float)(list.h * list.h) / all, 255, 220, 60, 255);
    fill(6, LIST_END + 1, WIDTH - 12, 1, 60, 84, 140, 255);
    help = help_now();
    if (!fingered && !asking && SDL_strlen(help) <= 32)
        write_hint();
    write_two(12, LIST_END + 9, page == MAIN && line < LINKS && fingered ? "Tap what you want to change" : help);
}

SDL_Surface *menu_picture(void)
{
    need_pen();
    SDL_SetRenderDrawBlendMode(pen, SDL_BLENDMODE_NONE);
#if PHONE
    if (moving) {
        SDL_SetRenderDrawColor(pen, 0, 0, 0, 96);
        SDL_RenderClear(pen);
        fill(56, 96, 208, 36, 8, 16, 48, 236);
        write(64, 104, 1, "Drag them where you want");
        write(64, 118, 0, "Tap here when done");
        SDL_RenderPresent(pen);
        return picture;
    }
    {
        char text[80];
        if (phone_test(text, sizeof text)) {
            SDL_SetRenderDrawColor(pen, 0, 0, 0, 0);
            SDL_RenderClear(pen);
            fill(20, 4, 280, 28, 8, 16, 48, 236);
            write(28, 8, 1, "Speed test");
            write(28, 20, 0, text);
            SDL_RenderPresent(pen);
            return picture;
        }
    }
#endif
    SDL_SetRenderDrawColor(pen, 0, 0, 0, 96);               /* the game is darker behind it */
    SDL_RenderClear(pen);
    draw_menu();
    SDL_RenderPresent(pen);
    return picture;
}
