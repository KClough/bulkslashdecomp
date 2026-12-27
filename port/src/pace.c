/* How many pictures the card is asked for, and how fine they are.
 *
 * A thread waits for the card to be done with each picture and takes the time; the game never waits for that. When a picture
 * takes longer than the monitor shows one, some would be seen for one of its turns and some for two, which looks like
 * stutter. So first the picture is drawn with fewer lines, but never fewer than the window has, and if that isn't enough
 * each picture stays for two turns (or three), always as many. */
#include <math.h>
#include "main.h"

enum { WORKS = 16, ENOUGH = 12, MOST_TURNS = 4 };

typedef struct {
    Uint64 from;
    SDL_GPUFence *drawn, *shown;
} Work;

static SDL_GPUDevice *gpu;
static SDL_Thread *thread;
static SDL_Mutex *lock;
static SDL_Condition *more;
static Work works[WORKS];
static float took[WORKS];               /* milliseconds, not looked at yet */
static int first, count, took_count, stop;

static float card;                      /* one picture, about as long as the longer ones */
static int seen;                        /* pictures since the last change */
static int turns = 1;
static float ease = 1;                  /* so many of the lines that the settings say */
static Uint64 changed, patience;

static void drop(SDL_GPUFence *fence)
{
    if (fence)
        SDL_ReleaseGPUFence(gpu, fence);
}

static int SDLCALL watch(void *data)
{
    Uint64 free_since = 0;

    (void)data;
    SDL_LockMutex(lock);
    for (;;) {
        Work w;
        Uint64 done = 0;
        while (!count && !stop)
            SDL_WaitCondition(more, lock);
        if (!count)
            break;
        w = works[first];
        first = (first + 1) % WORKS;
        count--;
        SDL_UnlockMutex(lock);
        if (w.drawn) {
            SDL_WaitForGPUFences(gpu, true, &w.drawn, 1);
            done = SDL_GetTicksNS();
        }
        if (w.shown)
            SDL_WaitForGPUFences(gpu, true, &w.shown, 1);
        SDL_LockMutex(lock);
        if (w.drawn && took_count < WORKS)
            took[took_count++] = (float)((double)(done - SDL_min(done, SDL_max(w.from, free_since))) / 1e6);
        free_since = SDL_GetTicksNS();
        drop(w.drawn);
        drop(w.shown);
    }
    SDL_UnlockMutex(lock);
    return 0;
}

void pace_begin(SDL_GPUDevice *device)
{
    gpu = device;
    lock = SDL_CreateMutex();
    more = SDL_CreateCondition();
    stop = 0;
    thread = lock && more ? SDL_CreateThread(watch, "card", NULL) : NULL;
}

void pace_end(void)
{
    if (!thread)
        return;
    SDL_LockMutex(lock);
    stop = 1;
    SDL_SignalCondition(more);
    SDL_UnlockMutex(lock);
    SDL_WaitThread(thread, NULL);
    thread = NULL;
}

/* The card got work at that time. drawn: done with a picture, or NULL; shown: with putting it into the window */
void pace_work(Uint64 from, SDL_GPUFence *drawn, SDL_GPUFence *shown)
{
    int full = !thread;

    if (thread) {
        SDL_LockMutex(lock);
        full = count == WORKS;
        if (!full) {
            Work *w = &works[(first + count++) % WORKS];
            w->from = from;
            w->drawn = drawn;
            w->shown = shown;
            SDL_SignalCondition(more);
        }
        SDL_UnlockMutex(lock);
    }
    if (full) {
        drop(drawn);
        drop(shown);
    }
}

float pace_ease(void) { return settings.auto_resolution ? ease : 1; }

static void change(void)
{
    changed = SDL_GetTicksNS();
    seen = 0;
}

/* For how many of the monitor's turns each picture stays; refresh: how long one is */
int pace_turns(Uint64 refresh)
{
    const float budget = (float)((double)refresh / 1e6), least = render_least();
    const Uint64 now = SDL_GetTicksNS();
    float here[WORKS], by;
    int i, n;

    if (!thread)
        return 1;
    SDL_LockMutex(lock);
    n = took_count;
    SDL_memcpy(here, took, sizeof here);
    took_count = 0;
    SDL_UnlockMutex(lock);
    for (i = 0; i < n; i++) {
        perf_card(here[i]);
        if (++seen > 3)                     /* the first ones may still be as before */
            card += (here[i] - card) / (here[i] > card ? 8 : 32);
    }
    if (seen < ENOUGH)
        return turns;
    if (!settings.auto_resolution)
        ease = 1;
    ease = SDL_clamp(ease, least, 1.0f);
    if (settings.auto_resolution && card > budget * 0.86f && ease > least) {
        by = SDL_max(floorf(ease * sqrtf(budget * 0.7f / card) * 32) / 32, least);
        card *= by * by / (ease * ease);
        patience = SDL_min(changed && now - changed < patience * 2 ? patience * 2 : 4000000000ull, 60000000000ull);
        ease = by;
        change();
    } else if (ease < 1 && card < budget * 0.45f && now - changed > SDL_max(patience, 4000000000ull)) {
        by = SDL_min(ease * SDL_min(sqrtf(budget * 0.65f / SDL_max(card, 0.1f)), 1.25f), 1.0f);
        card *= by * by / (ease * ease);
        ease = by;
        change();
    } else if (turns < MOST_TURNS && card + 0.5f > budget * (float)turns * 0.97f) {
        turns++;
        change();
    } else if (turns > 1 && card + 0.5f < budget * (float)(turns - 1) * 0.85f && now - changed > 2000000000ull) {
        turns--;
        change();
    }
    return turns;
}
