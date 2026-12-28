/* How many pictures the card is asked for, and how fine they are.
 *
 * A thread waits for the card to be done with each picture and takes the time; the game never waits for that. When a picture
 * takes longer than the monitor shows one, some would be seen for one of its turns and some for two, which looks like
 * stutter. So first the picture is drawn with fewer lines, but never fewer than the window has, and if that isn't enough
 * each picture stays for two turns (or three), always as many. */
#include <math.h>
#include "main.h"
#include "phone.h"

enum { WORKS = 16, RECENT = 64, ENOUGH = 16, MOST_TURNS = 4 };
#define SECOND 1000000000ull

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

static float recent[RECENT];            /* the last ones since the last change */
static int recent_count, skip;
static int first_turns = 1;             /* a phone of 90 Hz and more begins with half as many, and shows all if it can */
static int turns = 1, tries, trying;    /* how often it tried to go back to fewer; it does now */
static float ease = PHONE ? 0 : 1;      /* so many of the lines that the settings say; a phone begins with the fewest */
static float held;                      /* so many lines it could do for sure */
static int probing;                     /* it draws more lines than what it took said for sure */
static Uint64 since;                    /* it has too much to do for one picture each time, without a break */
static Uint64 changed, patience, wait, settle = SECOND / 2;  /* patience: before more lines; wait: before fewer turns */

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

/* What the card's own clock says a picture took. Where there is one the fences don't count: on Android the card's work also
 * waits for the display to give a picture back, and that looks as if the card were slow */
static int own_clock;
#define BESIDES (PHONE && own_clock ? 1.6f : 0)     /* what else the card does for each picture: that clock doesn't see it */
static float chip[WORKS];
static int chip_count;

void pace_chip(float ms)
{
    if (ms < 0.2f)                          /* a clock that doesn't work */
        return;
    if (!own_clock)
        recent_count = 0;
    own_clock = 1;
    if (chip_count < WORKS)
        chip[chip_count++] = ms;
}

float pace_ease(void) { return settings.auto_resolution ? ease : 1; }

static void change(int leave_out)
{
    changed = SDL_GetTicksNS();
    recent_count = 0;
    since = 0;
    skip = leave_out + (own_clock ? 8 : 0); /* those come some pictures later */
    settle = SECOND / 2;
}

/* The pictures are of another size now, or the menu was open: it is drawn less often, and the card was slow meanwhile */
void pace_rest(int menu)
{
    if (!thread)
        return;
    SDL_LockMutex(lock);
    took_count = 0;
    SDL_UnlockMutex(lock);
    change(24);
    if (menu) {
        settle = SECOND * 3 / 2;            /* it takes a while to get faster */
        probing = 0;                        /* and what it takes then says nothing about the last lines */
    }
}

/* The settings ask for so many times the lines there were: a phone goes on with as many as before, and then tries more */
void pace_size(float by)
{
    if (PHONE)
        ease = SDL_min(ease / by, 1.0f);
}

/* Another size is asked for: what was measured is of no use */
void pace_forget(void)
{
    turns = first_turns;
    tries = trying = 0;
    patience = 0;
    change(4);
}

static int SDLCALL larger(const void *a, const void *b)
{
    const float x = *(const float *)a, y = *(const float *)b;
    return (x > y) - (x < y);
}

/* What three of four pictures don't take longer than: a single late one says nothing */
static float usual(void)
{
    float sorted[RECENT];
    const int n = SDL_min(recent_count, RECENT);

    SDL_memcpy(sorted, recent, sizeof sorted);
    SDL_qsort(sorted, (size_t)n, sizeof *sorted, larger);
    return sorted[n * 3 / 4];
}

/* A stage begins as the last one was, menus are easy, but not for a phone. 1: it is another size then */
int pace_stage(void)
{
    static int in_stage;
    static float menu_ease = PHONE ? 0 : 1;
    static float stage_ease;                /* the first one begins with few lines: more come soon, if the card can */
    static int stage_turns;
    const float was = ease;

    if (!thread || in_stage == (stage_number >= 0))
        return 0;
    in_stage = !in_stage;
    if (!in_stage) {
        stage_ease = ease;
        stage_turns = turns;
    } else if (PHONE)
        menu_ease = ease;
#if PHONE
    phone_full_speed(0);
#endif
    ease = in_stage ? SDL_max(stage_ease, render_least()) : SDL_max(menu_ease, PHONE ? render_least() : 1);
    pace_forget();
    if (PHONE && in_stage && stage_turns && settings.auto_resolution)
        turns = stage_turns;
    return settings.auto_resolution && ease != was;
}

/* For how many of the monitor's turns each picture stays; refresh: how long one is */
int pace_turns(Uint64 refresh)
{
    const float budget = (float)((double)refresh / 1e6), least = render_least();
    const Uint64 now = SDL_GetTicksNS();
    float here[WORKS], card, time, all;     /* time: what a picture may take; all: until it is late */
    int i, n, sure, quick = 0;
    static Uint64 last;

    if (!thread)
        return 1;
    if (PHONE && last != refresh) {
        first_turns = refresh < 12000000 ? 2 : 1;
        if (!last)
            turns = first_turns;
    }
    if (last && SDL_max(last, refresh) > SDL_min(last, refresh) / 4 * 5)
        pace_forget();                      /* "Smooth motion" was changed: it has more time, or less */
    last = refresh;
    SDL_LockMutex(lock);
    n = took_count;
    SDL_memcpy(here, took, sizeof here);
    took_count = 0;
    SDL_UnlockMutex(lock);
    for (i = 0; i < n; i++) {
        perf_card(here[i]);
        if (own_clock)
            continue;
        if (skip)                           /* the first ones may still be as before */
            skip--;
        else
            recent[recent_count++ % RECENT] = here[i];
    }
    for (i = 0; i < chip_count; i++)
        if (skip)
            skip--;
        else
            recent[recent_count++ % RECENT] = chip[i];
    chip_count = 0;
    if (trying && now - changed > 10 * SECOND)
        tries = trying = 0;                          /* it can do as many now */
    if (recent_count < (PHONE ? 4 : ENOUGH))
        return turns;
    card = usual();
    if (recent_count < ENOUGH && card < budget * (float)turns * 2.2f)
        return turns;                       /* a few say enough where it is far too slow */
    all = budget * (float)turns - BESIDES;
#if PHONE
    /* Full speed only where it is of use. What it takes then says what it can do */
    if (!settings.full_speed || !settings.auto_resolution)
        phone_full_speed(settings.full_speed && (card > budget * 0.8f || phone_at_full_speed()));
    else if ((ease < 1 || card > budget * 0.8f) && stage_number >= 0 && phone_full_speed(1)) {
        change(24);
        return turns;
    }
    quick = phone_at_full_speed();
#endif
    /* The card saves power where it can: it gets slower until a picture takes nearly as long as it may. So that says nothing.
     * Only when it takes too long for half a second, and the card doesn't get faster, it can't do as many */
    /* A phone that can't show as many with the fewest lines shows half as many, evenly, and then those with more lines */
    time = PHONE ? all : budget;
    sure = now - changed > settle || card > budget * (float)turns * 2.2f;
    ease = settings.auto_resolution ? SDL_clamp(ease, least, 1.0f) : 1;
    if (card + 0.2f <= all)
        since = 0;
    if (!sure)
        ;
    else if (settings.auto_resolution && card + 0.2f > time && ease > least) {
        if (probing) {                      /* what it did before is the most then */
            ease = SDL_max(held, least);
            patience = SDL_clamp(patience * 2, 30 * SECOND, 240 * SECOND);
        } else {
            ease = SDL_max(floorf(ease * sqrtf(time * 0.7f / card) * 32) / 32, least);
            patience = SDL_clamp(patience * 2, 4 * SECOND, 60 * SECOND);
        }
        probing = 0;
        change(4);
    } else if (turns < MOST_TURNS && card + 0.2f > all) {
        /* The last resort: with fewer pictures the card has less to do and gets slower still, and may stay so for long. While
         * it has too much to do it gets as fast as it can, but that may take seconds */
        if (!since)
            since = now;
        if (now - since < (card > budget * (float)turns * 2.2f || quick ? SECOND : 4 * SECOND))
            return turns;
        turns++;
        trying = 0;
        change(4);
        wait = SDL_min((3 * SECOND) << tries, 60 * SECOND);
    } else if (PHONE && settings.auto_resolution && turns > 1) {
        const float fits = (all - budget) * 0.85f, same = SDL_min(card, 1.5f);      /* same: with any lines */
        const float fewest = same + (card - same) * least * least / (ease * ease);
        if (now - changed > wait && (fewest < fits || (!quick && now - changed > 60 * SECOND))) {
            ease = SDL_clamp(ease * sqrtf(fits / card), least, ease);
            turns--;
            trying = 1;
            probing = 0;
            tries = SDL_min(tries + 1, 5);
            change(24);
        } else if (ease < 1 && card < time * 0.75f && now - changed > SDL_max(patience, 2 * SECOND)) {
            held = ease;
            ease = SDL_min(ceilf(ease * SDL_clamp(sqrtf(time * 0.8f / SDL_max(card, 0.1f)), 1.05f, 1.6f) * 64) / 64, 1.0f);
            probing = 1;
            change(4);
        }
    } else if (turns > 1 && now - changed > (card < budget * (float)(turns - 1) * 1.6f ? wait : SDL_max(wait, 10 * SECOND))) {
        /* With less to do the card runs slower to save power, up to about twice as slow. So what it takes now doesn't say
         * what it can do: this tries it, and gives the card time to get faster */
        turns--;
        trying = 1;
        tries = SDL_min(tries + 1, 5);
        change(48);
    } else if (turns == 1 && ease < 1 && card + 0.5f < all && now - changed > SDL_max(patience, quick ? SECOND : (card < budget * 0.6f ? 4 : 8) * SECOND)) {
        /* The same with the lines: a card that could draw more slows down until it is busy for 7 to 9 parts of 10. So a few
         * more are tried, until it takes longer in earnest */
        const float by = SDL_clamp(sqrtf(all * 0.75f / SDL_max(card, 0.1f)), 1.1f, quick ? 1.6f : 1.25f), before = ease;
        ease = SDL_min(ceilf(ease * by * 64) / 64, 1.0f);
        if (probing)                        /* it could do the last ones as well */
            patience /= 2;
        held = before;
        probing = 1;
        change(4);
        settle = SECOND / 4;                /* it is busy already */
    } else if (probing && now - changed > 60 * SECOND) {
        patience /= 2;                      /* it can do as many */
        probing = 0;
    }
    return turns;
}
