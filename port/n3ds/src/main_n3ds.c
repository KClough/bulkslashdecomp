/* In place of src/main.c: starts the game's own main, and takes its pictures, sound and buttons to the 3DS.
 * The game stands still while a picture is made and its sound, on another core: so all comes out as on a computer, and the
 * tests can prove it (port/n3ds/README.md) */
#include <stdarg.h>
#include "main.h"
#include "plat.h"
#include "english.h"
#include "sound_n3ds.h"
#include "render_n3ds.h"
#include "main_n3ds.h"
#include "state.h"
#include "../gen/addresses.h"

enum { RIGHT = 0x8000, LEFT = 0x4000, DOWN = 0x2000, UP = 0x1000, START = 0x0800, A = 0x0400, C = 0x0200, B = 0x0100,
       R = 0x0080, X = 0x0040, Y = 0x0020, Z = 0x0010, L = 0x0008 };

Options options = { .frames = -1 };
Times times;
u64 library_ns;
static int shown;
static Worker *sound_worker;
static int sound_going;

#ifdef PILOT
extern int pilot_stage, pilot_hit, pilot_every, pilot_navigator;
int pilot_frame(void);
u16 pilot_buttons(void);
#endif

void log_line(const char *format, ...)
{
    char text[512];
    va_list args;

    va_start(args, format);
    vsnprintf(text, sizeof text, format, args);
    va_end(args);
    plat_log("%s", text);
}

void fail(const char *format, ...)
{
    char text[512];
    va_list args;

    va_start(args, format);
    vsnprintf(text, sizeof text, format, args);
    va_end(args);
    plat_fail(text);
}

const char *save_folder(void) { return options.folder; }
void quit_game(void) { state_leave(LEFT_QUIT); }
int as_the_saturn(void) { return options.saturn || !settings.shape; }
int frame_number(void) { return shown; }

u32 host_call(u32 which, u32 a, u32 b, u32 c, u32 d)
{
    if (which == HOST_NOTHING)
        return 0;
    if (which == HOST_EXIT)
        quit_game();
    return backup_call(which - HOST_BUP_INIT, a, b, c, d);
}

/* ---- the pad ---- */

/* FRAME:BUTTONS,... presses them for 4 frames, for tests */
static u16 scripted(void)
{
    static const struct { char name; u16 bit; } names[] = { { 's', START }, { 'a', A }, { 'b', B }, { 'c', C },
        { 'x', X }, { 'y', Y }, { 'z', Z }, { 'l', L }, { 'r', R }, { '^', UP }, { 'v', DOWN }, { '<', LEFT }, { '>', RIGHT } };
    const char *p = options.keys;
    u16 pressed = 0;

    while (p && *p) {
        char *end;
        const long from = strtol(p, &end, 10);
        long to = from + 4;
        size_t i;
        if (end == p)
            break;
        if (*end == '-')
            to = strtol(end + 1, &end, 10);
        for (p = *end ? end + 1 : end; *p && *p != ','; p++)
            for (i = 0; i < SDL_arraysize(names); i++)
                if (*p == names[i].name && shown >= from && shown < to)
                    pressed |= names[i].bit;
        if (*p)
            p++;
    }
    return pressed;
}

u16 pad_buttons(void)
{
    u16 pressed = scripted() | plat_buttons(play_state());

#ifdef PILOT
    pressed |= pilot_buttons();
#endif
    return (u16)~pressed;
}

/* ---- frames ---- */

static void make_sound(void *blanks)
{
    const u64 from = plat_ns();

    sound_frame((int)(intptr_t)blanks);
    times.sound += plat_ns() - from;
}

static void sound_begin(int blanks)
{
    if (sound_worker) {
        plat_work(sound_worker, (void *)(intptr_t)blanks);
        sound_going = 1;
    } else
        make_sound((void *)(intptr_t)blanks);
}

static void sound_wait(void)
{
    const u64 from = plat_ns();

    if (sound_going)
        plat_wait(sound_worker);
    sound_going = 0;
    times.sound_wait += plat_ns() - from;
}

static u64 game_from, next_frame;           /* game_from: since when the game itself works */

/* The menu stops the game. The sound's core has nothing to do whenever this is called */
void events(void)
{
    if (!plat_events())
        quit_game();
    if (!menu_shown())
        return;
    pad_lower();
    plat_audio_pause(1);
    while (menu_shown())
        if (!plat_menu())
            quit_game();
    plat_audio_pause(0);
    game_from = next_frame = plat_ns();
    if (menu_quits())
        quit_game();
    if (menu_restarts())
        state_leave(LEFT_RESTART);
}

/* When the next frame is due, after so many blanks: 59.94 a second */
static u64 due(int blanks)
{
    const u64 now = plat_ns();

    next_frame += (u64)blanks * 1001000000ull / 60;
    if (next_frame + 100000000ull < now)            /* far behind: don't rush after it */
        next_frame = now;
    return next_frame;
}

extern u64 scsp_ns[3] __attribute__((weak));
static double scsp_part(int i, int frames)
{
    static u64 was[3];
    const u64 now = scsp_ns ? scsp_ns[i] : 0, d = now - was[i];

    was[i] = now;
    return (double)d / 1e6 / frames;
}

static void tell_times(int blanks)
{
    static Times before;
    static int frames, late, late_was;
    static u64 from;
    const u64 now = plat_ns();

    if (!from)
        from = now;
    late = blanks_late - late_was;
#ifdef PILOT
    if (options.tell) {                     /* each late one, and all that a stage begins with */
        static int stage_was, since, total;
        static u64 game_was, sound_was, last;
        const char *const parts = render_last();
        if (stage_was != stage_number)
            stage_was = stage_number, since = 0;
        if (stage_number >= 0 && (since++ < 40 || blanks_late != total) && blanks > 1)
            plat_log("%s %d (%d) %.1f ms: game %.1f sound %.1f %s", blanks_late != total ? "LATE" : "  ok", shown, since, (double)(now - last) / 1e6,
                (double)(times.game - game_was) / 1e6, (double)(times.sound - sound_was) / 1e6, parts);
        total = blanks_late, game_was = times.game, sound_was = times.sound, last = now;
    }
#endif
    if (++frames < options.tell || !options.tell)
        return;
    times.library = library_ns;
#define MS(x) ((double)(times.x - before.x) / 1e6 / frames)
    plat_log("%d stage %d blanks %d: %.2f ms a frame, late %d; game %.2f max %.2f (library %.2f sgl %.2f) picture %.2f sound %.2f (cpu %.2f voices %.2f effects %.2f) waits %.2f disc %.2f quads %d %s",
        shown, stage_number + 1, blanks, (double)(now - from) / 1e6 / frames, late, MS(game), (double)times.game_most / 1e6,
        MS(library), MS(sgl), MS(picture), MS(sound), scsp_part(0, frames), scsp_part(1, frames), scsp_part(2, frames), MS(sound_wait), (double)(disc_ns - before.disc) / 1e6 / frames,
        quad_count, render_says());
    times.game_most = 0;
    before = times;
    before.disc = disc_ns;
    frames = 0, late_was = blanks_late;
    from = now;
}

/* For tests: --states */
static void scripted_state(void)
{
    char *end;
    const char *p = options.states;

    if (!p || !*p || strtol(p + 1, &end, 10) != shown || *end != ':')
        return;
    state_ask(*p == 's', (int)strtol(end + 1, &end, 10));
    options.states = *end ? end + 1 : end;
}

static int frame_blanks;                    /* the game's frame takes so many of the Saturn's 60 pictures a second */

/* All that isn't the game itself, on the program's own stack: in between a save state can be made or loaded (state_n3ds.c) */
static void frame_work(int number)
{
    u64 from = plat_ns();
    int save = 0, blanks;

    (void)number;

    if (game_from) {
        times.game += from - game_from;
        times.game_most = SDL_max(times.game_most, from - game_from);
    }
    cheats_frame();
    events();
    scripted_state();
    while (state_point()) {                 /* it was saved, or couldn't be loaded: the menu says so */
        log_line("state: %s", state_said());
        menu_after_state();
        events();
    }
    blanks = frame_blanks;                  /* after loading it is another frame */
#ifdef PILOT
    save = pilot_frame() || (options.pictures && shown % options.pictures == 0);
#endif
    if (options.hash && shown % options.hash == 0) {        /* is the game the same as on a computer? */
        u32 h = 2166136261u, a;
        for (a = 0x06022000u; a < 0x06094000u; a += 4)
            h = (h ^ r32u(a)) * 16777619u;
        plat_log("hash %d %08X", shown, (unsigned)h);
    }
    if (options.dump && shown == options.dump) {
        char path[300];
        FILE *f;
        snprintf(path, sizeof path, "%sdump.bin", options.folder);
        if ((f = fopen(path, "wb")))
            fwrite(at(0x06022000u), 1, 0x72000, f), fclose(f);
    }
    if (options.select && shown == options.select)
        pad_select();
    if (shown == options.frames)
        quit_game();
    shown++;
    sound_begin(blanks);
    from = plat_ns();
    render_picture(blanks);
    times.picture += plat_ns() - from;
#ifdef PILOT
    if (save) {
        char name[20];
        render_save(options.folder, shown - 1);
        snprintf(name, sizeof name, "%06dl", shown - 1);
        pad_save(name);
    }
#else
    (void)save;
#endif
    sound_wait();
    if (!options.fast)
        plat_show_at(due(blanks), blanks);
    else
        next_frame = plat_ns();
    tell_times(blanks);
    events();                               /* what is pressed now, not what was before that picture */
    game_from = plat_ns();
}

void frame_shown(int blanks)
{
    frame_blanks = blanks;
    state_host(frame_work, 0);
}

void main_state(void)
{
    KEEP(shown), KEEP(frame_blanks);
    if (state_loads())
        next_frame = plat_ns(), game_from = 0;
}

static void blank_work(int number)
{
    const u64 from = plat_ns();

    (void)number;
    events();
    sound_frame(1);
    if (!options.fast)
        plat_show_at(due(1), 1);
    game_from += plat_ns() - from;
}

void wait_blank(void) { state_host(blank_work, 0); }

/* ---- the start ---- */

static void load_main(void)
{
    static const u32 bios[] = { A_BIOS_SYS_SETSINT, A_BIOS_SYS_GETSINT, A_BIOS_SYS_SETUINT, A_BIOS_SYS_GETUINT,
        A_BIOS_SYS_CHGSYSCK, A_BIOS_SYS_CHGSCUIM, A_BIOS_SYS_SETSCUIM, A_BIOS_SYS_TASSEM, A_BIOS_SYS_CLRSEM };
    u8 d[2048];
    u32 i, s, where = 0x06004000u;

    for (i = 0; i < (u32)disc_file_count; i++)
        if (!strcmp(disc_files[i].name, "1ST.BIN"))
            for (s = 0; s * 2048 < disc_files[i].size; s++, where += 2048) {
                if (!disc_read(disc_files[i].first + s, d))
                    fail("The disc image is damaged");
                memcpy(at(where), d, 2048);
            }
    state_disc(at(0x06004000u), where - 0x06004000u);
    english_look();
    /* the BIOS's tables: interrupts and clocks are of no use here */
    for (i = 0; i < SDL_arraysize(bios); i++)
        w32u(bios[i], HOST_CALLS);
    w32u(A_BIOS_EXIT_TO_CDPLAYER, HOST_CALLS + HOST_EXIT * 4);
    w32u(A_BIOS_BUP_LIB_ADDRESS, HOST_CALLS + HOST_BUP_INIT * 4);
    w32u(A_BIOS_BUP_VECTOR_ADDRESS, HOST_CALLS + 0x800);
    for (i = 1; i < 11; i++)
        w32u(HOST_CALLS + 0x800 + i * 4, HOST_CALLS + (HOST_BUP_INIT + i) * 4);
}

/* For a new game */
static void forget_all(void)
{
    log_line("the game starts again");
    sound_wait();
    game_from = 0;
    sound_forget();
    movie_forget();
    gfs_forget();
    motion_forget();
    sgl_forget();
    wide_forget();
    cheats_forget();
    sh2_forget();
    memory_forget();
    load_main();
}

static void start_game(void)
{
    static int started;

    if (started)
        forget_all();
    started = 1;
    call_at(A_main, 0, 0, 0, 0, 0, 0, 0, 0);
}

/* Words apart by spaces: --NAME VALUE. The 3DS reads them from a file */
void options_read(int count, char **args)
{
    int i;

    for (i = 0; i < count; i++) {
        const char *a = args[i], *next = i + 1 < count ? args[i + 1] : "";
        if (!strcmp(a, "--fast")) { options.fast = 1; continue; }
        if (!strcmp(a, "--no-worker")) { options.no_worker = 1; continue; }
        if (!strcmp(a, "--saturn")) { options.saturn = options.one_screen = 1; continue; }
        if (!strcmp(a, "--one-screen")) { options.one_screen = 1; continue; }
        i++;
        if (!strcmp(a, "--select")) options.select = atoi(next);
        else if (!strcmp(a, "--menu")) options.menu = next;
        else if (!strcmp(a, "--states")) options.states = next;
        else if (!strcmp(a, "--frames")) options.frames = atoi(next);
        else if (!strcmp(a, "--hash")) options.hash = atoi(next);
        else if (!strcmp(a, "--dump")) options.dump = atoi(next);
        else if (!strcmp(a, "--pictures")) options.pictures = atoi(next);
        else if (!strcmp(a, "--tell")) options.tell = atoi(next);
        else if (!strcmp(a, "--keys")) options.keys = next;
        else if (!strcmp(a, "--folder")) options.folder = next;
        else if (!strcmp(a, "--disc")) options.disc = next;
        else if (!strcmp(a, "--wav")) options.wav = next;
#ifdef PILOT
        else if (!strcmp(a, "--pilot")) pilot_stage = atoi(next) - 1;
        else if (!strcmp(a, "--pilot-every")) pilot_every = atoi(next);
        else if (!strcmp(a, "--navigator")) pilot_navigator = atoi(next);
#endif
        else plat_log("there is no option %s", a);
    }
}

void run_game(void)
{
    char why[300];

    if (!disc_open(options.disc, why, sizeof why))
        fail("%s", why);
    if (options.wav && !sound_record(options.wav))
        fail("%s can't be written", options.wav);
    memory_init();
    load_main();
    plat_log("the %s game starts", english ? "English" : "Japanese");
    render_start();
    if (!options.no_worker)
        sound_worker = plat_worker(2, make_sound, 0x8000);
    while (state_run(start_game) == LEFT_RESTART)
        ;
    sound_wait();
    movie_forget();
    sound_close();
    disc_close();
    render_end();
}
