/* Performance log: where the time goes, in performance.txt beside the settings, for finding out what is slow. It has the
 * machine's parts, the settings and times, but no names of folders or people. */
#include "main.h"
#include "phone.h"
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

enum { MOST = 4096, EVERY = 5 };            /* pictures in a period; seconds of one */
static const char *const names[TIMES] = { "game", "far", "motion", "sound", "picture", "wait", "hand over", "card" };
static struct { double sum, most; int count; } times[TIMES];
static double here[TIMES];                  /* in this frame */
static SDL_IOStream *file;
static float gaps[MOST];                    /* between pictures, ms */
static int gap_count, pictures, frames, slow_told, slow_now, shown_width, shown_height, quads_most;
static Uint64 since, last_picture, last_frame;
static Settings told;

static void line(const char *format, ...)
{
    char text[600];
    va_list args;

    va_start(args, format);
    SDL_vsnprintf(text, sizeof text, format, args);
    va_end(args);
    SDL_IOprintf(file, "%s\r\n", text);
}

static void again(void)
{
    SDL_zeroa(times);
    SDL_zeroa(here);
    gap_count = pictures = frames = quads_most = slow_now = 0;
    since = SDL_GetTicksNS();
    last_picture = last_frame = 0;
}

static void machine(void)
{
    const SDL_DisplayMode *mode = SDL_GetCurrentDisplayMode(SDL_GetPrimaryDisplay());
    const char *cpu = SDL_getenv("PROCESSOR_IDENTIFIER");

    line("Bulk Slash " BULKSLASH_VERSION " performance log, built %s", __DATE__);
    line("system %s, processor %s, %d threads, %d MB", SDL_GetPlatform(), cpu ? cpu : "?", SDL_GetNumLogicalCPUCores(), SDL_GetSystemRAM());
#ifdef _WIN32
    {
        DISPLAY_DEVICEA d;
        DWORD i;
        for (i = 0; d.cb = sizeof d, EnumDisplayDevicesA(NULL, i, &d, 0); i++)
            if (d.StateFlags & DISPLAY_DEVICE_ATTACHED_TO_DESKTOP)
                line("graphics card %s", d.DeviceString);
    }
#endif
    if (mode)
        line("monitor %d x %d, %.2f Hz", mode->w, mode->h, mode->refresh_rate);
    line("Times are milliseconds, average/most. game: the game itself, with far and motion in it; picture: preparing one;");
    line("wait and hand over: for the monitor or the card; card: drawing one.");
}

int perf_on(void)
{
    if (!settings.performance_log) {
        if (file)
            SDL_CloseIO(file);
        file = NULL;
        return 0;
    }
    if (!file) {
        char path[2100];
        SDL_snprintf(path, sizeof path, "%sperformance.txt", save_folder());
        file = SDL_IOFromFile(path, "wb");
        if (!file) {
            settings.performance_log = 0;
            return 0;
        }
        SDL_zero(told);
        slow_told = 0;
        machine();
        again();
    }
    return 1;
}

void perf_add(int what, Uint64 from)
{
    const double ms = (double)(SDL_GetTicksNS() - from) / 1e6;

    if (!file)
        return;
    times[what].sum += ms;
    times[what].count++;
    times[what].most = SDL_max(times[what].most, ms);
    here[what] += ms;
}

/* One was given to the monitor */
void perf_picture(int width, int height)
{
    const Uint64 now = SDL_GetTicksNS();

    if (!file)
        return;
    if (last_picture && gap_count < MOST)
        gaps[gap_count++] = (float)((double)(now - last_picture) / 1e6);
    pictures++;
    last_picture = now;
    shown_width = width;
    shown_height = height;
}

void perf_card(float ms)
{
    if (!file)
        return;
    times[TIME_CARD].sum += ms;
    times[TIME_CARD].count++;
    times[TIME_CARD].most = SDL_max(times[TIME_CARD].most, ms);
    here[TIME_CARD] = ms;
}

static int SDLCALL larger(const void *a, const void *b)
{
    const float x = *(const float *)a, y = *(const float *)b;
    return (x > y) - (x < y);
}

/* The game made a frame that lasts so long, and it was shown */
void perf_frame(int blanks)
{
    const Uint64 now = SDL_GetTicksNS();
    const double seconds = (double)(now - since) / 1e9, due = blanks * 1001.0 / 60;
    const double took = last_frame ? (double)(now - last_frame) / 1e6 : 0;
    char text[600] = "";
    int i;

    if (!perf_on())
        return;
    if (SDL_memcmp(&told, &settings, sizeof told)) {
        char all[4096], *p, *end;
        told = settings;
        settings_text(all, sizeof all);
        line("settings:");
        for (p = all; *p; p = end + 1) {        /* a few on each line; the buttons are of no use here */
            end = SDL_strchr(p, '\n');
            *end = 0;
            if (!SDL_strncmp(p, "button_", 7))
                continue;
            if (SDL_strlen(text) > 100)
                line("  %s", text), text[0] = 0;
            SDL_strlcat(text, p, sizeof text);
            SDL_strlcat(text, ", ", sizeof text);
        }
        line("  %s", text);
        text[0] = 0;
    }
    frames++;
    quads_most = SDL_max(quads_most, quad_count);
    if (stage_number >= 0 && took > due * 1.4 && slow_now < 8 && slow_told < 400) {
        slow_told++;
        slow_now++;
        for (i = 0; i < TIMES; i++)
            SDL_snprintf(text + SDL_strlen(text), sizeof text - SDL_strlen(text), " %s %.1f", names[i], here[i]);
        line("%8.1f s  slow frame %d, stage %d: %.1f instead of %.1f;%s", (double)now / 1e9, frame_number(), stage_number + 1, took, due, text);
        text[0] = 0;
    }
    SDL_zeroa(here);
    last_frame = now;
    if (seconds < EVERY)
        return;
    SDL_qsort(gaps, (size_t)gap_count, sizeof *gaps, larger);
    for (i = 0; i < TIMES; i++)
        SDL_snprintf(text + SDL_strlen(text), sizeof text - SDL_strlen(text), "  %s %.2f/%.2f", names[i],
                     times[i].count ? times[i].sum / times[i].count : 0, times[i].most);
    line("%8.1f s  stage %d, %.1f frames and %.1f pictures a second, %d x %d, %d polygons", (double)now / 1e9, stage_number + 1,
         frames / seconds, pictures / seconds, shown_width, shown_height, quads_most);
    line("          %s", text);
#if PHONE
    phone_say(text, sizeof text);
    line("            %s", text);
#endif
    if (gap_count)
        line("            between pictures: half %.2f, 99%% %.2f, longest %.2f", gaps[gap_count / 2], gaps[gap_count * 99 / 100],
             gaps[gap_count - 1]);
    SDL_FlushIO(file);
    again();
    last_picture = last_frame = now;
}

void perf_pause(void) { again(); }          /* the menu was open */
