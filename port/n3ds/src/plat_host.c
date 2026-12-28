/* The 3DS's core on a computer, for tests: only the memory the 3DS has is there, the rest ends the program */
#include <signal.h>
#include <stdarg.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#include <execinfo.h>
#include "main.h"
#include "plat.h"
#include "regions.h"
#include "main_n3ds.h"

u8 *plat_memory(void)
{
    static u8 *m;
    size_t i;

    if (m)
        return m;
    m = mmap(0, MEMORY_SIZE, PROT_NONE, MAP_PRIVATE | MAP_ANON, -1, 0);
    for (i = 0; i < SDL_arraysize(regions); i++) {     /* pages of 16 KB here */
        const u32 a = regions[i].at & (MEMORY_SIZE - 1);
        if (mprotect(m + (a & ~0x3FFFu), (regions[i].size + 0x3FFFu + (a & 0x3FFFu)) & ~0x3FFFu, PROT_READ | PROT_WRITE))
            perror("mprotect");
    }
    return m;
}

static void stray(int sig, siginfo_t *info, void *c)
{
    void *b[30];
    const intptr_t a = (u8 *)info->si_addr - plat_memory();

    (void)c;
    fprintf(stderr, "signal %d at %p, the Saturn's %08lX\n", sig, info->si_addr, (long)a);
    backtrace_symbols_fd(b, backtrace(b, 30), 2);
    if (getenv("STRAY") && a >= 0 && a < (intptr_t)MEMORY_SIZE)         /* STRAY=1: find all of them in one run */
        mprotect(plat_memory() + (a & ~0x3FFF), 0x4000, PROT_READ | PROT_WRITE);
    else
        _exit(3);
}

u64 plat_ns(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (u64)t.tv_sec * 1000000000ull + (u64)t.tv_nsec; }
Worker *plat_worker(int core, void (*job)(void *), size_t stack) { (void)core; (void)job; (void)stack; return NULL; }
void plat_work(Worker *w, void *what) { (void)w; (void)what; }
void plat_wait(Worker *w) { (void)w; }
int plat_busy(Worker *w) { (void)w; return 0; }
s16 *plat_audio_buffer(int samples) { (void)samples; return NULL; }
void plat_audio_send(int samples) { (void)samples; }
u16 plat_buttons(int state) { (void)state; return 0; }
int plat_events(void) { return 1; }
Settings settings = { .fov = 60, .shape = 1, .panels_out = 2, .volume = 10, .music_volume = 10, .effects_volume = 10, .voice_volume = 10 };
void pad_select(void) { }
int plat_menu(void) { return 0; }
int menu_shown(void) { return 0; }
int menu_quits(void) { return 0; }
int menu_restarts(void) { return 0; }
void plat_audio_pause(int on) { (void)on; }
void plat_audio_clear(void) { }
void pad_lower(void) { }
void menu_after_state(void) { }
void plat_show_at(u64 time, int blanks) { (void)time; (void)blanks; }
void plat_fail(const char *text) { fprintf(stderr, "failed: %s\n", text); exit(1); }
void plat_log(const char *format, ...)
{
    va_list a;
    va_start(a, format); vprintf(format, a); va_end(a);
    putchar('\n');
}

void *SDL_LoadFile(const char *path, size_t *size)
{
    FILE *f = fopen(path, "rb");
    char *all = NULL;
    long n;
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
    return (!f || fclose(f) == 0) && ok;
}
bool SDL_RenamePath(const char *from, const char *to) { remove(to); return rename(from, to) == 0; }
bool SDL_GetPathInfo(const char *path, SDL_PathInfo *info) { struct stat s; (void)info; return stat(path, &s) == 0; }

int main(int count, char **args)
{
    struct sigaction s = { .sa_sigaction = stray, .sa_flags = SA_SIGINFO };
    sigaction(SIGSEGV, &s, 0); sigaction(SIGBUS, &s, 0);
    options.folder = "/tmp/";
    options_read(count - 1, args + 1);
    run_game();
    return 0;
}

int blanks_late;
void plat_hold(int blanks, u64 drawing, int later) { (void)blanks; (void)drawing; (void)later; }
void *plat_linear(size_t size);
void plat_flush(const void *what, size_t size);
void *plat_linear(size_t size) { return calloc(1, size); }
void plat_flush(const void *what, size_t size) { (void)what; (void)size; }
