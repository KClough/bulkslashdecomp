/* Android: see phone.h. The Java side is android/app/src/main/java. The drivers' part is as in Orta Recomp */
#include <jni.h>
#include <stdio.h>
#include <string.h>
#include <adrenotools/driver.h>
#include "../phone.h"
#include "../main.h"
#include "gpu_driver.h"

/* from android/sdl/, changes to SDL */
void PDO_SetAndroidVulkanLibrary(void *handle);
bool PDO_SetGPUVulkanPipelineCache(SDL_GPUDevice *device, const void *data, size_t size);
size_t PDO_GetGPUVulkanPipelineCacheData(SDL_GPUDevice *device, void *data, size_t size);
bool PDO_GPUVulkanTime(SDL_GPUDevice *device, SDL_GPUCommandBuffer *commands, int which, int fresh);
float PDO_GPUVulkanTimeTaken(SDL_GPUDevice *device, int from, int to);

/* A static method of the activity with a text or none, that gives one back. 0: it can't be called */
static int ask_java(const char *method, const char *arg, char *answer, size_t size)
{
    JNIEnv *env = (JNIEnv *)SDL_GetAndroidJNIEnv();
    jobject activity = (jobject)SDL_GetAndroidActivity();
    jclass class = activity ? (*env)->GetObjectClass(env, activity) : NULL;
    jmethodID id = class ? (*env)->GetStaticMethodID(env, class, method, arg ? "(Ljava/lang/String;)Ljava/lang/String;" :
                                                    "()Ljava/lang/String;") : NULL;
    jstring text = NULL, back = NULL;
    int ok = 0;

    answer[0] = 0;
    if (id && arg)
        text = (*env)->NewStringUTF(env, arg);
    if (id)
        back = arg ? (jstring)(*env)->CallStaticObjectMethod(env, class, id, text) :
                     (jstring)(*env)->CallStaticObjectMethod(env, class, id);
    if ((*env)->ExceptionCheck(env)) {
        (*env)->ExceptionClear(env);
        back = NULL;
    }
    if (back) {
        const char *s = (*env)->GetStringUTFChars(env, back, NULL);
        if (s) {
            SDL_strlcpy(answer, s, size);
            (*env)->ReleaseStringUTFChars(env, back, s);
            ok = 1;
        }
        (*env)->DeleteLocalRef(env, back);
    }
    if (text)
        (*env)->DeleteLocalRef(env, text);
    if (class)
        (*env)->DeleteLocalRef(env, class);
    if (activity)
        (*env)->DeleteLocalRef(env, activity);
    return ok;
}

/* ---- the disc ---- */

const char *phone_disc(const char *chosen)
{
    static char answer[2048];

    if (!ask_java("copyDisc", chosen, answer, sizeof answer))
        SDL_SetError("The files can't be copied");
    else if (!SDL_strncmp(answer, "ok:", 3))
        return answer + 3;
    else
        SDL_SetError("%s", SDL_strncmp(answer, "error:", 6) ? answer : answer + 6);
    return NULL;
}

void phone_forget_disc(void)
{
    char path[2100];

    SDL_snprintf(path, sizeof path, "%sdisc.txt", save_folder());
    SDL_RemovePath(path);
}

/* ---- Vulkan drivers: gpu_drivers/NAME/ has the files, and library.txt says which of them it is ---- */

static char wanted[DRIVER_NAME], in_use[DRIVER_NAME];
static int wanted_read, tried, starts_again, replaced;    /* replaced: the one in use was installed anew */
static SDL_Mutex *lock;
static char picked[2048], said[200];        /* picked: by the system's window, on its own thread */

static void file_of(char *path, size_t size, const char *name) { SDL_snprintf(path, size, "%s%s", save_folder(), name); }

const char *phone_driver(void)
{
    if (!wanted_read) {
        char path[2100], *text;
        file_of(path, sizeof path, "gpu_driver.txt");
        text = SDL_LoadFile(path, NULL);
        SDL_strlcpy(wanted, text ? text : "", sizeof wanted);
        SDL_free(text);
        wanted_read = 1;
    }
    return wanted;
}

void phone_driver_choose(const char *name)
{
    char path[2100];

    said[0] = 0;
    SDL_strlcpy(wanted, name, sizeof wanted);
    wanted_read = 1;
    file_of(path, sizeof path, "gpu_driver.txt");
    SDL_SaveFile(path, wanted, SDL_strlen(wanted));
}

int phone_drivers(char names[DRIVERS][DRIVER_NAME])
{
    char path[2100], **all;
    int i, count = 0, n = 0;

    file_of(path, sizeof path, "gpu_drivers");
    all = SDL_GlobDirectory(path, "*/library.txt", 0, &count);
    for (i = 0; all && i < count && n < DRIVERS; i++)
        if (all[i][0] != '.') {
            SDL_strlcpy(names[n], all[i], DRIVER_NAME);
            names[n][strcspn(names[n], "/")] = 0;
            n++;
        }
    SDL_free(all);
    return n;
}

static void SDLCALL driver_picked(void *unused, const char *const *files, int filter)
{
    (void)unused;
    (void)filter;
    SDL_LockMutex(lock);
    if (files && files[0])
        SDL_strlcpy(picked, files[0], sizeof picked);
    else if (!files)
        SDL_strlcpy(said, "No window for choosing a file can be opened", sizeof said);
    SDL_UnlockMutex(lock);
}

static char card[200];
static bool SDLCALL leaves(void *unused, SDL_Event *e);

const char *phone_card(const char *name)
{
    SDL_strlcpy(card, name, sizeof card);
    if (SDL_strcasestr(card, "adreno") || SDL_strcasestr(card, "turnip"))
        adrenotools_set_turbo(false);       /* the last run may have ended without */
    SDL_AddEventWatch(leaves, NULL);
    return card;
}

void phone_driver_install(void)
{
    if (!SDL_strcasestr(card, "adreno") && !SDL_strcasestr(card, "turnip") && !phone_driver()[0]) {
        SDL_snprintf(said, sizeof said, "Only for Adreno, this is %s", card);
        return;
    }
    if (!lock)
        lock = SDL_CreateMutex();
    said[0] = 0;
    SDL_ShowOpenFileDialog(driver_picked, NULL, NULL, NULL, 0, NULL, false);
}

const char *phone_driver_said(void) { return said[0] ? said : NULL; }

void phone_events(void)
{
    char from[2048], answer[600];

    if (!lock)
        return;
    SDL_LockMutex(lock);
    SDL_strlcpy(from, picked, sizeof from);
    picked[0] = 0;
    SDL_UnlockMutex(lock);
    if (!from[0])
        return;
    if (!ask_java("installDriver", from, answer, sizeof answer))
        SDL_strlcpy(said, "It can't be installed", sizeof said);
    else if (!SDL_strncmp(answer, "ok:", 3)) {
        phone_driver_choose(answer + 3);
        replaced = 1;
        SDL_strlcpy(said, "Installed. Restart the game to use it", sizeof said);
    } else
        SDL_snprintf(said, sizeof said, "Not installed: %s", SDL_strncmp(answer, "error:", 6) ? answer : answer + 6);
    log_line("driver: %s (%s)", said, answer);
}

int phone_driver_waits(void) { return SDL_strcmp(phone_driver(), in_use) || (replaced && in_use[0]); }

void phone_start_again(void) { starts_again = 1; }

void phone_end(void)
{
    char answer[200];

    phone_driver_works();
    if (starts_again && (!ask_java("startAgain", NULL, answer, sizeof answer) || SDL_strncmp(answer, "ok:", 3)))
        log_line("the app can't start again by itself: %s", answer);
}

static void guard(char *path, size_t size) { file_of(path, size, "gpu_driver_trying"); }

void phone_driver_load(void)
{
    char trying[2100], in[2100], other[2200], hooks[1024], why[1200], *library;
    void *vulkan = NULL;

    if (!phone_driver()[0])
        return;
    guard(trying, sizeof trying);
    if (!gpu_driver_guard_begin(trying)) {
        log_line("driver %s: the last start with it did not come through", wanted);
        gpu_driver_guard_end(trying);
        phone_driver_choose("");
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_WARNING, "Bulk Slash", "The graphics driver you chose did not work at the last "
            "start. The phone's own one is used again.\n\nYou can choose another one in the settings, page Android.", NULL);
        return;
    }
    SDL_snprintf(in, sizeof in, "%sgpu_drivers/%s/", save_folder(), wanted);
    SDL_snprintf(other, sizeof other, "%slibrary.txt", in);
    library = SDL_LoadFile(other, NULL);
    file_of(other, sizeof other, "gpu_drivers/tmp/");
    SDL_CreateDirectory(other);
    if (!library)
        SDL_strlcpy(why, "it is not installed", sizeof why);
    else if (!ask_java("nativeLibraryDir", NULL, hooks, sizeof hooks - 1) || !hooks[0])
        SDL_strlcpy(why, "where the app's libraries are isn't known", sizeof why);
    else {
        library[strcspn(library, "\r\n")] = 0;
        SDL_strlcat(hooks, "/", sizeof hooks);
        vulkan = gpu_driver_open(in, library, hooks, other, why, sizeof why);
    }
    SDL_free(library);
    if (vulkan) {
        PDO_SetAndroidVulkanLibrary(vulkan);
        tried = 1;
        SDL_strlcpy(in_use, wanted, sizeof in_use);
        log_line("driver %s is used", wanted);
    } else {
        log_line("driver %s: %s. The phone's own one is used", wanted, why);
        SDL_snprintf(said, sizeof said, "%s is not used, see the log", wanted);
    }
    gpu_driver_guard_end(trying);           /* it was opened; the pictures follow */
}

void phone_driver_device(void)
{
    char trying[2100];

    guard(trying, sizeof trying);
    if (tried)
        gpu_driver_guard_begin(trying);
}

void phone_driver_pauses(void)
{
    char trying[2100];

    guard(trying, sizeof trying);
    if (tried)
        gpu_driver_guard_end(trying);
}

void phone_driver_works(void)
{
    phone_driver_pauses();
    tried = 0;
}

/* ---- how fast the card is ---- */

static int full_speed;

int phone_at_full_speed(void) { return full_speed; }

int phone_full_speed(int on)
{
    if (on == full_speed || (!SDL_strcasestr(card, "adreno") && !SDL_strcasestr(card, "turnip")))
        return 0;
    full_speed = on;
    adrenotools_set_turbo(on);
    log_line("GPU at full speed: %s", on ? "asked for" : "no more");
    return 1;
}

/* The app isn't seen any more. This comes at once, also while the game stands still */
static bool SDLCALL leaves(void *unused, SDL_Event *e)
{
    (void)unused;
    if (e->type == SDL_EVENT_WILL_ENTER_BACKGROUND || e->type == SDL_EVENT_TERMINATING)
        phone_full_speed(0);
    if (e->type == SDL_EVENT_WILL_ENTER_BACKGROUND && menu_shown())
        settings_write();                   /* the app may be swiped away */
    return true;
}

enum { TIMES_KEPT = 8, PLACES = 8 };
static const char *const part_names[PARTS] = { "", "sprites", "screen", "sky", "light", "effects", "rest" };
static double chip_sum, part_sums[PARTS];
static float chip_most;
static int chip_count, parts_count;

void phone_time(SDL_GPUDevice *gpu, SDL_GPUCommandBuffer *commands, int part)
{
    static int now, asked[TIMES_KEPT], off;     /* 1: the whole picture, 2: its parts too */
    static int all;
    char unused[8];
    int i;

    if (off || (part != PART_START && part != PART_END && !all))
        return;
    if (part != PART_START) {
        PDO_GPUVulkanTime(gpu, commands, now * PLACES + part, 0);
        if (part == PART_END) {
            asked[now] = 1 + all;
            now = (now + 1) % TIMES_KEPT;
        }
        return;
    }
    if (asked[now]) {                       /* it was some pictures ago: done long since */
        const float ms = PDO_GPUVulkanTimeTaken(gpu, now * PLACES, now * PLACES + PART_END);
        if (ms >= 0) {
            chip_sum += ms;
            chip_count++;
            chip_most = SDL_max(chip_most, ms);
            pace_chip(ms);
            for (i = 1; i < PARTS && asked[now] == 2; i++)
                part_sums[i] += SDL_max(PDO_GPUVulkanTimeTaken(gpu, now * PLACES + i - 1, now * PLACES + i), 0);
            parts_count += asked[now] == 2;
        }
    }
    all = settings.performance_log || phone_test(unused, sizeof unused);
    off = !PDO_GPUVulkanTime(gpu, commands, now * PLACES, PLACES);
}

/* A number from a file of the system; -1: it doesn't tell */
static int number_in(const char *name)
{
    char path[200];
    FILE *f;
    long n;

    SDL_snprintf(path, sizeof path, "/sys/class/kgsl/kgsl-3d0/%s", name);
    f = fopen(path, "r");
    if (!f || fscanf(f, "%ld", &n) != 1)
        n = -1;
    if (f)
        fclose(f);
    return (int)n;
}

void phone_say(char *text, size_t size)
{
    int i;

    SDL_snprintf(text, size, "chip %.2f/%.2f, full speed %s, MHz %d of %d, busy %d, degrees %d", chip_count ? chip_sum / chip_count : 0,
                 chip_most, full_speed ? "asked for" : "no", number_in("clock_mhz"), number_in("max_clock_mhz"),
                 number_in("gpu_busy_percentage"), number_in("temp"));
    for (i = 1; i < PARTS && parts_count; i++) {
        const size_t n = SDL_strlen(text);
        SDL_snprintf(text + n, size - n, "%s %s %.2f", i == 1 ? "; of it" : ",", part_names[i], part_sums[i] / parts_count);
    }
    SDL_zeroa(part_sums);
    parts_count = 0;
    chip_sum = 0;
    chip_most = 0;
    chip_count = 0;
}

/* ---- the speed test ---- */

enum { TEST_REST = 24, TEST_FOR = 72 };     /* pictures: the first ones are still as before, or the card is still getting faster */
static const char *const tests[] = {
    "as set, 720 lines", "1080 lines", "480 lines", "textures: Smooth", "textures: Off", "distant ground: Original", "no reflections", "no glow",
    "no ambient occlusion", "no effects at all", "no effects, textures: Off", "as set, 720 lines, again"
};
static int test = -1, test_pictures, was_full;
static Settings test_was;

static void test_set(int which)
{
    settings = test_was;
    settings.auto_resolution = 0;
    settings.sampling = 1;
    settings.resolution = which == 1 ? 4 : which == 2 ? 2 : 3;
    settings.performance_log = 0;
    if (which == 3)
        settings.smooth_textures = 1;
    if (which == 4 || which == 10)
        settings.smooth_textures = 0;
    if (which == 5)
        settings.calm_ground = 0;
    if (which == 6 || which == 9 || which == 10)
        settings.water = settings.floors = 0;
    if (which == 7 || which == 9 || which == 10)
        settings.glow = settings.explosion_light = 0;
    if (which == 8 || which == 9 || which == 10)
        settings.corners = 0;
    if (which == 9 || which == 10)
        settings.motion_blur = 0;
}

void phone_test_start(void)
{
    said[0] = 0;
    if (stage_number < 0) {
        SDL_strlcpy(said, "Only in a stage: play a little first", sizeof said);
        return;
    }
    test_was = settings;
    test = test_pictures = 0;
    was_full = full_speed;
    log_line("speed test, stage %d, driver %s, textures %d, reflections %d %d, glow %d %d, corners %d", stage_number + 1,
             in_use[0] ? in_use : "of the phone", settings.smooth_textures, settings.water, settings.floors, settings.glow,
             settings.explosion_light, settings.corners);
}

int phone_test(char *text, size_t size)
{
    if (test < 0)
        return 0;
    SDL_snprintf(text, size, "%d of %d: %s", test + 1, (int)SDL_arraysize(tests), tests[test]);
    return 1;
}

void phone_test_stop(void)
{
    if (test < 0)
        return;
    test = -1;
    settings = test_was;
    if (!was_full)
        phone_full_speed(0);
}

void phone_test_step(void)
{
    char text[400];

    if (test < 0)
        return;
    if (!test_pictures)
        test_set(test);
    phone_full_speed(1);
    if (test_pictures == TEST_REST)
        phone_say(text, sizeof text);       /* forgets what was */
    if (++test_pictures < TEST_FOR)
        return;
    phone_say(text, sizeof text);
    log_line("  %s: %s", tests[test], text);
    test_pictures = 0;
    if (++test < (int)SDL_arraysize(tests))
        return;
    phone_test_stop();
    log_line("speed test done");
    SDL_strlcpy(said, "Done, it is in the log: long press the app's icon, Share log", sizeof said);
}

/* ---- what the driver made of the shaders: it takes long, and most phones don't keep it ---- */

static int kept;                            /* there is a cache */
static size_t kept_size;

void phone_shaders_load(SDL_GPUDevice *gpu)
{
    char path[2100];
    void *data;

    file_of(path, sizeof path, "shaders.cache");
    data = SDL_LoadFile(path, &kept_size);
    if (!data)
        kept_size = 0;
    kept = PDO_SetGPUVulkanPipelineCache(gpu, data, kept_size);
    log_line("shaders kept from before: %d KB", (int)(kept_size / 1024));
    SDL_free(data);
}

void phone_shaders_save(SDL_GPUDevice *gpu)
{
    char path[2100], next[2110];
    size_t size = kept ? PDO_GetGPUVulkanPipelineCacheData(gpu, NULL, 0) : 0;
    void *data = size && size != kept_size ? SDL_malloc(size) : NULL;

    if (!data)
        return;
    size = PDO_GetGPUVulkanPipelineCacheData(gpu, data, size);
    file_of(path, sizeof path, "shaders.cache");
    SDL_snprintf(next, sizeof next, "%s.new", path);
    if (size && SDL_SaveFile(next, data, size))
        SDL_RenamePath(next, path);
    log_line("shaders kept: %d KB", (int)(size / 1024));
    SDL_free(data);
}
