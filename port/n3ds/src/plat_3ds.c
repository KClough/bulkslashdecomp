/* The 3DS: its memory, cores, sound output, buttons, log */
#include <3ds.h>
#include <citro3d.h>
#include <malloc.h>
#include <stdarg.h>
#include <sys/stat.h>
#include <unistd.h>
#include "plat.h"
#include "regions.h"
#include "main_n3ds.h"
#include "plat_3ds.h"
#ifdef DEVLOOP                              /* a test build sent over Wi-Fi: Dev Loop starts again after it */
#include "devloop_return.h"
#endif

void settings_read(void);                   /* menu.c */
#define FOLDER "sdmc:/3ds/bulkslash/"

/* ---- memory ---- */

/* The game's memory is always at the same place, so that no access has to look where it is: at() in memory.h. libctru's own
 * heap would lie there; it comes after */
extern char *fake_heap_start, *fake_heap_end;
extern u32 __ctru_heap, __ctru_linear_heap, __ctru_heap_size, __ctru_linear_heap_size;
void mappableInit(u32 from, u32 to);
enum { HEAP_AT = 0x0C000000, HEAP = 20 << 20, LINEAR_MOST = 56 << 20, SPARE = 1 << 20 };
static Result memory_failed;

void __system_allocateHeaps(void)
{
    u32 free, a, i;

    for (i = 0; i < SDL_arraysize(regions); i++) {
        const Result r = svcControlMemory(&a, (regions[i].at & (MEMORY_SIZE - 1)) + GUEST_BASE, 0, (regions[i].size + 0xFFF) & ~0xFFFu, MEMOP_ALLOC,
                                          MEMPERM_READ | MEMPERM_WRITE);
        if (R_FAILED(r))
            memory_failed = r;
    }
    __ctru_heap_size = HEAP;
    if (R_FAILED(svcControlMemory(&__ctru_heap, HEAP_AT, 0, HEAP, MEMOP_ALLOC, MEMPERM_READ | MEMPERM_WRITE)))
        svcBreak(USERBREAK_PANIC);
    free = osGetMemRegionFree(MEMREGION_APPLICATION);
    free = free > SPARE ? (free - SPARE) & ~0xFFFu : 0;
    __ctru_linear_heap_size = free < LINEAR_MOST ? free : LINEAR_MOST;
    if (R_FAILED(svcControlMemory(&__ctru_linear_heap, 0, 0, __ctru_linear_heap_size, MEMOP_ALLOC_LINEAR, MEMPERM_READ | MEMPERM_WRITE)))
        svcBreak(USERBREAK_PANIC);
    mappableInit(OS_MAP_AREA_BEGIN, OS_MAP_AREA_END);
    fake_heap_start = (char *)__ctru_heap;
    fake_heap_end = fake_heap_start + __ctru_heap_size;
}

u8 *plat_memory(void)
{
    size_t i;

    if (memory_failed)
        return NULL;
    for (i = 0; i < SDL_arraysize(regions); i++)
        memset(at(regions[i].at), 0, regions[i].size);
    return (u8 *)GUEST_BASE;
}

/* ---- time, cores ---- */

Uint64 SDL_GetTicks(void) { return osGetTime(); }
u64 plat_ns(void) { return (u64)((double)svcGetSystemTick() * (1e9 / SYSCLOCK_ARM11)); }

static volatile int closing;
static Worker *the_worker;                  /* there is one: the sound's */
struct Worker { Thread thread; LightEvent asked, done; void (*job)(void *); void *what; volatile int busy; };

static void work(void *of)
{
    Worker *w = of;

    for (;;) {
        LightEvent_Wait(&w->asked);
        if (closing)
            return;
        w->job(w->what);
        w->busy = 0;
        LightEvent_Signal(&w->done);
    }
}

Worker *plat_worker(int core, void (*job)(void *), size_t stack)
{
    Worker *w = calloc(1, sizeof *w);

    if (!w)
        return NULL;
    w->job = job;
    LightEvent_Init(&w->asked, RESET_ONESHOT);
    LightEvent_Init(&w->done, RESET_ONESHOT);
    w->thread = threadCreate(work, w, stack, 0x18, core, false);
    if (!w->thread) {
        plat_log("no thread on core %d", core);
        free(w);
        return NULL;
    }
    return the_worker = w;
}

void plat_work(Worker *w, void *what)
{
    w->what = what;
    w->busy = 1;
    LightEvent_Clear(&w->done);
    LightEvent_Signal(&w->asked);
}
void plat_wait(Worker *w) { while (w->busy) LightEvent_Wait(&w->done); }
int plat_busy(Worker *w) { return w->busy; }

/* ---- the log: into memory; a thread of the lowest priority writes it about once a second ---- */

enum { LOG = 64 * 1024 };
static char log_text[LOG], log_out[LOG];
static size_t log_size;
static LightLock log_lock;
static FILE *log_file;
static LightLock log_file_lock;

static void log_write(void)
{
    size_t n;

    LightLock_Lock(&log_file_lock);
    LightLock_Lock(&log_lock);
    memcpy(log_out, log_text, n = log_size);
    log_size = 0;
    LightLock_Unlock(&log_lock);
    if (n && log_file) {
        fwrite(log_out, 1, n, log_file);
        fflush(log_file);
    }
    LightLock_Unlock(&log_file_lock);
}

static void log_writer(void *a)
{
    int i;

    (void)a;
    for (i = 1; !closing; i++) {
        svcSleepThread(50000000);
        if (i % 20 == 0 && !closing)
            log_write();
    }
}

void plat_log(const char *format, ...)
{
    char text[512];
    va_list a;
    int n;

    va_start(a, format);
    n = vsnprintf(text, sizeof text - 1, format, a);
    va_end(a);
    n = SDL_clamp(n, 0, (int)sizeof text - 2);
    text[n++] = '\n';
    LightLock_Lock(&log_lock);
    if (log_size + (size_t)n <= LOG) {
        memcpy(log_text + log_size, text, (size_t)n);
        log_size += (size_t)n;
    }
    LightLock_Unlock(&log_lock);
}

/* ---- sound ---- */

enum { BUFFERS = 12, ROOM = 1024 };
static ndspWaveBuf buffers[BUFFERS];
static s16 *sound_memory;
static int sound_on, sound_next;
int blanks_late;                            /* frames that came too late */
int audio_empty;                            /* how often it had nothing to play */

int plat_audio_open(int rate)
{
    float mix[12] = { 1, 1 };
    int i;

    if (R_FAILED(ndspInit())) {
        plat_log("no sound: is sdmc:/3ds/dspfirm.cdc there?");
        return 0;
    }
    sound_memory = linearAlloc(BUFFERS * ROOM * 4);
    if (!sound_memory)
        return 0;
    ndspSetOutputMode(NDSP_OUTPUT_STEREO);
    ndspChnReset(0);
    ndspChnSetInterp(0, NDSP_INTERP_LINEAR);
    ndspChnSetRate(0, (float)rate);
    ndspChnSetFormat(0, NDSP_FORMAT_STEREO_PCM16);
    ndspChnSetMix(0, mix);
    for (i = 0; i < BUFFERS; i++)
        buffers[i].data_pcm16 = sound_memory + i * ROOM * 2, buffers[i].status = NDSP_WBUF_FREE;
    return sound_on = 1;
}

s16 *plat_audio_buffer(int samples)
{
    ndspWaveBuf *b = &buffers[sound_next];

    if (!sound_on || samples > ROOM || b->status == NDSP_WBUF_QUEUED || b->status == NDSP_WBUF_PLAYING)
        return NULL;
    return b->data_pcm16;
}

int plat_audio_waiting(void)
{
    int i, n = 0;

    for (i = 0; i < BUFFERS; i++)
        n += buffers[i].status == NDSP_WBUF_QUEUED || buffers[i].status == NDSP_WBUF_PLAYING;
    return n;
}

static void queue(int samples)
{
    ndspWaveBuf *b = &buffers[sound_next];

    b->nsamples = (u32)samples;
    DSP_FlushDataCache(b->data_pcm16, (u32)samples * 4);
    ndspChnWaveBufAdd(0, b);
    sound_next = (sound_next + 1) % BUFFERS;
}

/* The console's clocks are never quite the same: a little faster or slower, which can't be heard */
void plat_audio_send(int samples)
{
    enum { WANTED = 6 };                    /* 60ths of a second ahead */
    static float level = WANTED;
    int waiting = plat_audio_waiting(), i;

    if (!waiting) {                         /* the start, or the game was too slow: some silence first */
        static s16 kept[ROOM * 2];
        audio_empty++;
        memcpy(kept, buffers[sound_next].data_pcm16, (size_t)samples * 4);
        for (i = 0; i < 4; i++) {
            memset(buffers[sound_next].data_pcm16, 0, 735 * 4);
            queue(735);
        }
        memcpy(buffers[sound_next].data_pcm16, kept, (size_t)samples * 4);
        level = WANTED;
    }
    level += ((float)waiting - level) * 0.02f;
    ndspChnSetRate(0, 44100 * (1 + SDL_clamp((level - WANTED) / WANTED, -1.0f, 1.0f) * 0.005f));
    queue(samples);
}

void plat_audio_clear(void)
{
    int i;

    if (!sound_on)
        return;
    ndspChnWaveBufClear(0);
    for (i = 0; i < BUFFERS; i++)
        buffers[i].status = NDSP_WBUF_FREE;
}

void plat_audio_pause(int on) { if (sound_on) ndspChnSetPaused(0, on); }

/* ---- files ---- */

void *SDL_LoadFile(const char *path, size_t *size)
{
    FILE *f = fopen(path, "rb");
    char *all = NULL, other[300];
    long n;

    if (!f) {                               /* switched off between the two halves of SDL_RenamePath? */
        snprintf(other, sizeof other, "%s.new", path);
        if (rename(other, path) == 0)
            f = fopen(path, "rb");
    }
    if (!f)
        return NULL;
    fseek(f, 0, SEEK_END), n = ftell(f), fseek(f, 0, SEEK_SET);
    if (n >= 0 && (all = malloc((size_t)n + 1)) && fread(all, 1, (size_t)n, f) != (size_t)n)
        free(all), all = NULL;
    fclose(f);
    if (all) all[n] = 0;                    /* as SDL does */
    if (size) *size = (size_t)n;
    return all;
}
bool SDL_SaveFile(const char *path, const void *data, size_t size)
{
    FILE *f = fopen(path, "wb");
    const bool ok = f && fwrite(data, 1, size, f) == size;
    return f && fclose(f) == 0 && ok;
}
bool SDL_RenamePath(const char *from, const char *to)
{
    remove(to);
    return rename(from, to) == 0;
}
bool SDL_GetPathInfo(const char *path, SDL_PathInfo *info) { struct stat s; (void)info; return stat(path, &s) == 0; }

/* ---- buttons, the end ---- */

static u64 shown_ns;                        /* when that was */
static u32 shown_at;                        /* the blank at which the last frame's time began */

/* Citro3D counts the blanks: it has the only callback there is for them */
static void wait_for(u32 blank)
{
    while ((s32)(blank - C3D_FrameCounter(0)) > 0)
        gspWaitForEvent(GSPGPU_EVENT_VBlank0, false);
}

/* A picture that is handed over is seen from the next blank on: not before it is the last of its frame, else some would be seen
 * for one blank and others for three */
/* The next blank after its drawing ends shows a picture. That is to be the third one after its frame began, always: so it isn't
 * given to the PICA so early that it would be the second */
void plat_hold(int blanks, u64 drawing, int later)       /* later: the fourth. The game never waits for that */
{
    const u64 blank = 16713600, early = 3500000;        /* 59.83 a second */

    if (options.fast)
        return;
    if (!drawing) {
        wait_for(shown_at + (u32)blanks - 1);
        return;
    }
    {
        u64 from = shown_ns + (u64)(blanks + later) * blank + early - SDL_min(drawing, 28000000), now;
        const u64 last = shown_ns + (u64)blanks * blank - 2500000;
        if (from > last)
            from = SDL_max(last, from - (later ? blank : 0));
        now = plat_ns();
        if (from > now)
            svcSleepThread((s64)(from - now));
    }
}

double plat_since_shown(u64 time) { return ((double)time - (double)shown_ns) / 1e6; }

void plat_show_at(u64 time, int blanks)
{
    (void)time;
    if ((s32)(shown_at + (u32)blanks - C3D_FrameCounter(0)) > 0) {
        wait_for(shown_at + (u32)blanks);
        shown_ns = plat_ns();
    } else
        shown_ns = SDL_max(plat_ns() - 16713600, shown_ns + (u64)(C3D_FrameCounter(0) - shown_at) * 16713600);     /* that blank is past */
    if (C3D_FrameCounter(0) != shown_at + (u32)blanks && blanks > 1)
        blanks_late++;
    shown_at = C3D_FrameCounter(0);
}

void plat_fail(const char *text)
{
    plat_log("failed: %s", text);
    log_write();
    gfxExit();
    gfxInitDefault();
    consoleInit(GFX_BOTTOM, NULL);
    printf("\n  Bulk Slash\n\n%s\n\n  START: back\n", text);
    while (aptMainLoop()) {
        hidScanInput();
        if (hidKeysDown() & KEY_START)
            break;
        gfxFlushBuffers();
        gfxSwapBuffers();
        gspWaitForVBlank();
    }
    fclose(log_file);
    svcExitProcess();
}

int main(void)
{
    static char *words[64];
    char *text, *w;
    size_t size;
    int count = 0;
    Thread writer;
    bool new3ds = false;

    LightLock_Init(&log_lock);
    LightLock_Init(&log_file_lock);
    mkdir("sdmc:/3ds", 0777);
    mkdir("sdmc:/3ds/bulkslash", 0777);
    log_file = fopen(FOLDER "log.txt", "w");
    gfxInitDefault();
    gfxSet3D(true);
    APT_CheckNew3DS(&new3ds);
    osSetSpeedupEnable(true);
    writer = threadCreate(log_writer, NULL, 0x2000, 0x3F, new3ds ? 2 : 0, false);
    plat_log("Bulk Slash for the 3DS, built " __DATE__ " " __TIME__ ", new %d, linear %lu KB", new3ds, linearSpaceFree() / 1024);
#ifdef DEVLOOP
    plat_log("back to Dev Loop: %08lx", devloop_return());
#endif
    options.folder = FOLDER;
    options.disc = FOLDER "bulkslash.bin";
    text = SDL_LoadFile(FOLDER "test.txt", &size);      /* for tests: options, apart by spaces */
    if (text) {
        text[size] = 0;
        for (w = strtok(text, " \r\n"); w && count < 64; w = strtok(NULL, " \r\n"))
            words[count++] = w;
        options_read(count, words);
    }
    settings_read();
    pad_start();
    if (!options.fast)
        plat_audio_open(44100);
    run_game();
    plat_log("the end; sound was empty %d times", audio_empty);
    log_write();
    closing = 1;                            /* with limits: closed from the HOME menu, nothing here may wait for long */
    if (the_worker) {
        LightEvent_Signal(&the_worker->asked);
        threadJoin(the_worker->thread, 500000000ull);
    }
    if (writer)
        threadJoin(writer, 500000000ull);
#ifdef DEVLOOP
    if (log_file)                           /* Dev Loop loses the last bytes of what it sends */
        fprintf(log_file, "%16384s\n", "");
#endif
    if (log_file)
        fclose(log_file);
    if (sound_on)
        ndspExit();
    irrstExit();
    gfxExit();
    return 0;
}
