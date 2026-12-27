/* The films: Sega's FILM files, Cinepak pictures and sound in turn, in place of its stream and Cinepak libraries.
 * The game shows a picture when it is told that its time has come. The sound is the clock. */
#include <stdlib.h>
#include "main.h"
#include "between.h"
#include "cinepak.h"
#include "scsp.h"

enum { HEAD = 64, SOUND = -1, OPEN = 1, PLAYING = 4, OVER = 5 };

typedef struct {
    u32 at, size;
    s32 time;                               /* in parts of a second (scale); SOUND */
    u32 lasts;
} Part;

static struct {
    int file, state, scale, count, stereo, damaged;
    Part *parts;
    Cinepak picture;
    u8 *data;
    u32 room;
    u32 head, to, line;                     /* in the game's memory: a copy of the header, where pictures go */
    int next_picture, ready;                /* ready: it is decoded and waits for its time */
    s32 over;                               /* when the last one ends */
    u64 clock;                              /* samples played since the start */
    int next_sound;
    s8 *sound;
    int sound_left, sound_size;             /* samples of the part that is playing */
} film;

/* What is shown: other than the game's own picture it has all colors, and can move between two of the film. A second
 * decoder goes ahead for that; the game doesn't know */
static struct {
    Cinepak picture;
    u32 dots[4][BETWEEN_WIDTH * BETWEEN_HEIGHT];
    u32 *is, *next, *after, *shown;         /* now; the next two that look different; what was made of them */
    Between ways[2], *way, *later;          /* from now to next, from next to after */
    SDL_Thread *finds;                      /* what moved, for */
    Between *sought;                        /* this one; the film doesn't wait for it */
    int asked[2];                           /* for each of ways: it was begun */
    int number, found, moves;               /* number: of the part that is decoded next; found: so many of next, after are there */
    s32 from, to, end, still;               /* when each one's time comes; still: how long a movement can last */
    u64 clock;                              /* film.clock when the frame began: the sound's thread changes that one */
    float part;                             /* what is in shown */
    int changed, works;
} ahead;

static u32 be32(const u8 *p) { return (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3]; }

/* ---- the stream library: only says which file ---- */

u32 STM_Init(u32 a, u32 b, u32 work) { (void)a; (void)b; (void)work; return 1; }
u32 STM_Reset(void) { return 0; }
u32 STM_SetErrFunc(u32 routine, u32 object) { (void)routine; (void)object; return 0; }
u32 STM_OpenGrp(void) { return 1; }
u32 STM_OpenFid(u32 group, u32 file, u32 range, u32 mode) { (void)group; (void)range; (void)mode; return file + 1; }
u32 STM_Close(u32 stream) { (void)stream; return 0; }
u32 STM_SetExecGrp(u32 group) { (void)group; return 0; }
u32 STM_SetLoop(u32 group, u32 from, u32 times) { (void)group; (void)from; (void)times; return 0; }

/* ---- the films ---- */

static int load(u32 at, u32 size)
{
    if (size > film.room) {
        u8 *more = realloc(film.data, size);
        if (!more)
            return 0;
        film.data = more;
        film.room = size;
    }
    return file_read(film.file, at, film.data, size);
}

static void stop_finding(Between *way)
{
    if (!ahead.finds || way != ahead.sought)
        return;
    SDL_SetAtomicInt(&way->stop, 1);
    SDL_WaitThread(ahead.finds, NULL);
    ahead.finds = NULL;
    ahead.sought = NULL;
}

static void close_film(void)
{
    stop_finding(ahead.sought);
    cinepak_close(&ahead.picture);
    memset(&ahead, 0, sizeof ahead);
    cinepak_close(&film.picture);
    free(film.parts);
    free(film.data);
    free(film.sound);
    memset(&film, 0, sizeof film);
}

void movie_forget(void) { close_film(); }

u32 CPK_Init(void) { return 1; }
u32 CPK_SetErrFunc(u32 routine, u32 object) { (void)routine; (void)object; return 0; }
u32 CPK_VblIn(void) { return 0; }

/* setup: work, its size, ... ; the header is kept in the work, where the game looks at it */
u32 CPK_CreateStmMovie(u32 setup, u32 stream)
{
    u32 data_at, i;

    close_film();
    film.file = (int)stream - 1;
    film.head = r32u(setup);
    if (!file_read(film.file, 0, at(film.head), HEAD) || memcmp(at(film.head), "FILM", 4) ||
        memcmp(at(film.head + 24), "cvid", 4))
        return 0;
    data_at = r32u(film.head + 4);
    film.stereo = r8u(film.head + 37) == 2;
    film.scale = r32s(film.head + 56);
    film.count = r32s(film.head + 60);
    if (r8u(film.head + 38) != 8 || r16u(film.head + 40) != SCSP_RATE || film.scale < 1 || film.count < 1 ||
        film.count > 100000 || !cinepak_open(&film.picture, r32s(film.head + 32), r32s(film.head + 28)) ||
        !load(HEAD, (u32)film.count * 16))
        return 0;
    film.parts = malloc((size_t)film.count * sizeof *film.parts);
    if (!film.parts)
        return 0;
    for (i = 0; i < (u32)film.count; i++) {
        const u8 *p = film.data + i * 16;
        Part *q = &film.parts[i];
        q->at = data_at + be32(p);
        q->size = be32(p + 4);
        q->time = be32(p + 8) == 0xFFFFFFFFu ? SOUND : (s32)(be32(p + 8) & 0x7FFFFFFF);
        q->lasts = be32(p + 12);
        if (q->time != SOUND)
            film.over = q->time + (s32)q->lasts;
    }
    film.state = OPEN;
    ahead.works = film.picture.width <= BETWEEN_WIDTH && film.picture.height <= BETWEEN_HEIGHT &&
        cinepak_open(&ahead.picture, film.picture.width, film.picture.height);
    ahead.is = ahead.dots[0];
    ahead.next = ahead.dots[1];
    ahead.after = ahead.dots[2];
    ahead.shown = ahead.dots[3];
    ahead.way = &ahead.ways[0];
    ahead.later = &ahead.ways[1];
    ahead.part = -1;
    return 1;
}

u32 CPK_DestroyStmMovie(u32 movie) { (void)movie; close_film(); return 0; }
u32 CPK_SetColor(u32 movie, u32 bits) { (void)movie; (void)bits; return 0; }
u32 CPK_SetDecodeAddr(u32 movie, u32 to, u32 line) { (void)movie; film.to = to; film.line = line; return 0; }
u32 CPK_SetStartTrgSize(u32 movie, u32 size) { (void)movie; (void)size; return 0; }
u32 CPK_PreloadHeader(u32 movie) { (void)movie; return 0; }
u32 CPK_GetHeader(u32 movie) { (void)movie; return film.head; }
u32 CPK_Start(u32 movie) { (void)movie; film.state = PLAYING; return 0; }
u32 CPK_GetPlayStatus(u32 movie) { (void)movie; return (u32)film.state; }

static s32 now(void) { return (s32)(film.clock * (u64)film.scale / SCSP_RATE); }

/* ---- what is shown ---- */

static int looks_different(const u32 *a, const u32 *b, int count)
{
    int i, n = 0;

    for (i = 0; i < count; i++)
        n += (((a[i] ^ b[i]) & 0xF8F8F8) != 0);
    return n > 30;
}

static int SDLCALL find(void *way)
{
    Between *w = way;

    between_find(w, w->first, w->second, w->width, w->height);
    SDL_SetAtomicInt(&w->done, 1);
    return 0;
}

/* One search at a time, the one that is needed first */
static void look_for_next(void)
{
    int i;

    if (ahead.finds && !SDL_GetAtomicInt(&ahead.sought->done))
        return;
    SDL_WaitThread(ahead.finds, NULL);
    ahead.finds = NULL;
    for (i = 0; i < ahead.found; i++) {
        Between *way = i ? ahead.later : ahead.way;
        if (ahead.asked[way - ahead.ways])
            continue;
        ahead.asked[way - ahead.ways] = 1;
        way->first = i ? ahead.next : ahead.is;
        way->second = i ? ahead.after : ahead.next;
        way->width = film.picture.width;
        way->height = film.picture.height;
        SDL_SetAtomicInt(&way->stop, 0);
        SDL_SetAtomicInt(&way->done, 0);
        ahead.sought = way;
        ahead.finds = SDL_CreateThread(find, "film", way);
        return;
    }
}

/* The next one is now, the one after it next */
static void go_on(void)
{
    u32 *was = ahead.is;
    Between *way = ahead.way;

    stop_finding(way);
    ahead.asked[way - ahead.ways] = 0;
    SDL_SetAtomicInt(&way->done, 0);
    ahead.is = ahead.next;
    ahead.next = ahead.after;
    ahead.after = was;
    ahead.way = ahead.later;
    ahead.later = way;
    ahead.from = ahead.to;
    ahead.to = ahead.end;
    ahead.found--;
    ahead.part = -1;
}

/* A frame or a blank begins: gets the pictures for it. Not while the sound's thread works, which reads the disc too */
void movie_begin(void)
{
    enum { MOST = 4 };                      /* are decoded at once, so it doesn't take long */
    const size_t size = (size_t)(film.picture.width * film.picture.height);
    s32 time;
    int left = MOST;

    if (film.state < OPEN || !ahead.works)
        return;
    ahead.clock = film.clock;
    time = now();
    ahead.moves = settings.film_motion;
    while (ahead.found && time >= ahead.to)
        go_on();
    while (ahead.found < 2) {
        const Part *p;
        const u32 *before = ahead.found ? ahead.next : ahead.is;
        u32 *to = ahead.found ? ahead.after : ahead.next;
        while (ahead.number < film.count && film.parts[ahead.number].time == SOUND)
            ahead.number++;
        if (ahead.number == film.count || (left-- <= 0 && film.parts[ahead.number].time > time))
            break;
        p = &film.parts[ahead.number++];
        ahead.still = (s32)p->lasts * 3;
        if (!load(p->at, p->size) || !cinepak_decode(&ahead.picture, film.data, p->size))
            continue;
        if (!ahead.found && p->time <= time) {
            memcpy(ahead.is, ahead.picture.full, size * 4);
            ahead.from = p->time;
            ahead.part = -1;
        } else if (!ahead.moves || looks_different(before, ahead.picture.full, (int)size)) {
            memcpy(to, ahead.picture.full, size * 4);
            *(ahead.found ? &ahead.end : &ahead.to) = p->time;
            ahead.found++;
        }
    }
    if (ahead.moves)
        look_for_next();
}

int movie_moves(void) { return film.state >= OPEN && ahead.works && settings.film_motion; }

/* So many blanks after movie_begin() */
void movie_at(float blanks)
{
    const float time = (float)((double)ahead.clock * film.scale / SCSP_RATE + blanks * film.scale * 1.001 / 60);
    float from, part = 0;

    if (film.state < OPEN || !ahead.works)
        return;
    from = (float)SDL_max(ahead.from, ahead.to - ahead.still);      /* it stood still for long: it moves only at the end */
    if (ahead.found && time > from)
        part = time >= (float)ahead.to ? 1 : ahead.moves && SDL_GetAtomicInt(&ahead.way->done) ? (time - from) / ((float)ahead.to - from) : 0;
    if (part == ahead.part)
        return;
    ahead.part = part;
    ahead.changed = 1;
    if (part > 0 && part < 1)
        between_make(ahead.way, part, ahead.shown);
    else
        memcpy(ahead.shown, part >= 1 ? ahead.next : ahead.is, sizeof ahead.dots[0]);
}

/* 0x00BBGGRR; NULL: nothing to show, or the player wants the game's own */
const u32 *movie_picture(int *width, int *height, int *changed)
{
    if (film.state < OPEN || !ahead.works || ahead.part < 0 || !(settings.film_motion || settings.smooth_films))
        return NULL;
    *width = film.picture.width;
    *height = film.picture.height;
    *changed = ahead.changed;
    ahead.changed = 0;
    return ahead.shown;
}

/* Decodes the next picture */
u32 CPK_Task(u32 movie)
{
    const Cinepak *c = &film.picture;
    int i, y;

    (void)movie;
    if (film.state != PLAYING || film.ready)
        return 0;
    while (film.next_picture < film.count && film.parts[film.next_picture].time == SOUND)
        film.next_picture++;
    if (film.next_picture == film.count) {
        if (now() >= film.over)
            film.state = OVER;
        else
            wait_blank();
        return 0;
    }
    if (!load(film.parts[film.next_picture].at, film.parts[film.next_picture].size) ||
        !cinepak_decode(&film.picture, film.data, film.parts[film.next_picture].size))
        film.damaged++;                     /* the picture before stays */
    for (y = 0; y < c->height; y++)
        for (i = 0; i < c->width; i++)
            w16u(film.to + (u32)y * film.line + (u32)i * 2, c->dots[y * c->width + i]);
    film.ready = 1;
    return 0;
}

/* On the Saturn the game asks again and again until it is time; here time goes on while it asks */
u32 CPK_IsDispTime(u32 movie)
{
    (void)movie;
    if (film.state != PLAYING || !film.ready)
        return 0;
    if (now() >= film.parts[film.next_picture].time)
        return 1;
    wait_blank();
    return 0;
}

u32 CPK_CompleteDisp(u32 movie)
{
    (void)movie;
    film.ready = 0;
    film.next_picture++;
    return 0;
}

/* ---- its sound: 8 bits, first all of the left side, then all of the right ---- */

static int next_sound(void)
{
    Part *p;

    while (film.next_sound < film.count && film.parts[film.next_sound].time != SOUND)
        film.next_sound++;
    if (film.next_sound == film.count)
        return 0;
    p = &film.parts[film.next_sound++];
    free(film.sound);
    film.sound = malloc(p->size + 1);
    if (!film.sound || !file_read(film.file, p->at, film.sound, p->size))
        return 0;
    film.sound_left = film.sound_size = (int)(film.stereo ? p->size / 2 : p->size);
    return film.sound_size > 0;
}

void movie_sound(s16 *to, int samples)
{
    const float level = scsp_level() * 256;
    int i, k;

    if (film.state != PLAYING)
        return;
    film.clock += (u64)samples;
    for (i = 0; i < samples; i++) {
        if (!film.sound_left && !next_sound())
            return;
        for (k = 0; k < 2; k++) {
            const int from = film.sound_size - film.sound_left + (k && film.stereo ? film.sound_size : 0);
            const s32 v = to[i * 2 + k] + (s32)((float)film.sound[from] * level);
            to[i * 2 + k] = (s16)SDL_clamp(v, -32768, 32767);
        }
        film.sound_left--;
    }
}
