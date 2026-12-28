/* The films: Sega's FILM files, Cinepak pictures and sound in turn, in place of its stream and Cinepak libraries.
 * The game shows a picture when it is told that its time has come. The sound is the clock. */
#include <stdlib.h>
#include "main.h"
#include "between.h"
#include "cinepak.h"
#include "scsp.h"
#include "state.h"

enum { HEAD = 64, SOUND = -1, OPEN = 1, PLAYING = 4, OVER = 5 };

typedef struct {
    u32 at, size;
    s32 time;                               /* in parts of a second (scale); SOUND */
    u32 lasts;
    int whole;                              /* a picture that needs none before it */
} Part;

static struct {
    int file, state, scale, count, stereo;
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
enum { AHEAD = 8 };
typedef struct {
    s32 time;                               /* when the film has it */
    int asked;                              /* way was begun */
    Between way;                            /* from the one before to this one */
    u32 dots[BETWEEN_WIDTH * BETWEEN_HEIGHT];
} Seen;
static struct {
    Cinepak picture;
    Seen seen[AHEAD];                       /* only those that look different; a ring */
    int first, count;                       /* first is shown, or what is between it and the next */
    int before;                             /* how long before it the last one was; 0: not of the same movement */
    u32 shown[BETWEEN_WIDTH * BETWEEN_HEIGHT];
    SDL_Thread *finds;                      /* what moved, for */
    Seen *sought;                           /* this one; the film doesn't wait for it */
    int number, moves, lasts;               /* number: of the part that is decoded next; lasts: a picture, as a rule */
    int planned, good, smooth;              /* planned: from, to are known. good: so many had something between them. smooth: now */
    float from, to;                         /* when it goes on to the next */
    u64 clock;                              /* film.clock when the frame began: the sound's thread changes that one */
    float part;                             /* what is in shown */
    int changed, works;
} ahead;

static Seen *seen(int i) { return &ahead.seen[(ahead.first + i) % AHEAD]; }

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

static void stop_finding(void)
{
    if (!ahead.finds)
        return;
    SDL_SetAtomicInt(&ahead.sought->way.stop, 1);
    SDL_WaitThread(ahead.finds, NULL);
    ahead.finds = NULL;
    ahead.sought = NULL;
}

static void close_film(void)
{
    stop_finding();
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
static int open_film(int file, u32 head)
{
    u32 data_at, i;

    close_film();
    film.file = file;
    film.head = head;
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
        q->whole = q->time != SOUND && !(be32(p + 8) >> 31);
        if (q->time != SOUND)
            film.over = q->time + (s32)q->lasts;
    }
    film.state = OPEN;
    ahead.works = film.picture.width <= BETWEEN_WIDTH && film.picture.height <= BETWEEN_HEIGHT &&
        cinepak_open(&ahead.picture, film.picture.width, film.picture.height);
    ahead.good = 2;
    ahead.part = -1;
    return 1;
}

u32 CPK_CreateStmMovie(u32 setup, u32 stream) { return (u32)open_film((int)stream - 1, r32u(setup)); }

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

    if (ahead.finds && !SDL_GetAtomicInt(&ahead.sought->way.done))
        return;
    SDL_WaitThread(ahead.finds, NULL);
    ahead.finds = NULL;
    for (i = 1; i < ahead.count; i++) {
        Seen *s = seen(i);
        if (s->asked)
            continue;
        s->asked = 1;
        s->way.first = seen(i - 1)->dots;
        s->way.second = s->dots;
        s->way.width = film.picture.width;
        s->way.height = film.picture.height;
        SDL_SetAtomicInt(&s->way.stop, 0);
        SDL_SetAtomicInt(&s->way.done, 0);
        ahead.sought = s;
        ahead.finds = SDL_CreateThread(find, "film", &s->way);
        return;
    }
}

/* The two belong to one movement: no other scene, and it didn't stand still */
static int goes_on(int i)
{
    const Seen *s = seen(i);

    return i < ahead.count && s->asked && SDL_GetAtomicInt((SDL_AtomicInt *)&s->way.done) && s->way.apart != OTHER_SCENE &&
        s->time - seen(i - 1)->time <= ahead.lasts * 2;
}

/* When the next one is reached. The films were drawn at 12 or 8 pictures a second and brought to 15 by repeating some, so
 * even movement has uneven steps. Taking the middle of the neighbours evens that out. */
static void plan(void)
{
    const float is = (float)seen(1)->time;
    const int joined = goes_on(1), ahead1 = joined && goes_on(2), ahead2 = ahead1 && goes_on(3);
    const float gap = is - (float)seen(0)->time;
    float to = is;

    if (ahead1) {
        const float one = ((float)seen(0)->time + (float)seen(2)->time) / 2;
        to = ahead2 && ahead.before ? (is * 2 + one * 4 + ((float)(seen(0)->time - ahead.before) + (float)seen(3)->time)) / 8 :
            (is + one) / 2;
    }
    if (!joined)                            /* it stood still: it moves only at the end */
        ahead.from = SDL_max(ahead.to, is - (float)ahead.lasts);
    else
        ahead.from = ahead.to;
    ahead.to = SDL_max(to, ahead.from + (float)ahead.lasts / 4);
    if (gap > (float)ahead.lasts * 2)
        ahead.from = SDL_max(ahead.from, ahead.to - (float)ahead.lasts);
    /* A scene is smooth or it is not: not one after the other */
    if (!seen(1)->asked || !SDL_GetAtomicInt(&seen(1)->way.done))
        ahead.smooth = 0;
    else if (seen(1)->way.apart == OTHER_SCENE) {
        ahead.smooth = 0;
        ahead.good = 2;
        ahead.from = ahead.to = SDL_max(is, ahead.from);
    } else {
        ahead.good = seen(1)->way.apart ? 0 : ahead.good + 1;
        ahead.smooth = ahead.good > 2 && !(ahead.count > 2 && seen(2)->asked && SDL_GetAtomicInt(&seen(2)->way.done) && seen(2)->way.apart == TORN);
    }
    ahead.planned = 1;
}

/* The next one is first */
static void go_on(void)
{
    ahead.before = goes_on(1) ? seen(1)->time - seen(0)->time : 0;
    if (ahead.finds && ahead.sought == seen(1))
        stop_finding();
    ahead.first = (ahead.first + 1) % AHEAD;
    ahead.count--;
    ahead.planned = 0;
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
    if (ahead.moves != (settings.film_motion != 0)) {
        ahead.moves = settings.film_motion != 0;
        ahead.planned = ahead.smooth = 0;
        ahead.part = -1;
        if (ahead.count)
            ahead.from = ahead.to = (float)seen(0)->time;
    }
    while (ahead.count < AHEAD) {
        const Part *p;
        Seen *s = seen(ahead.count);
        while (ahead.number < film.count && film.parts[ahead.number].time == SOUND)
            ahead.number++;
        if (ahead.number == film.count || (left-- <= 0 && film.parts[ahead.number].time > time))
            break;
        p = &film.parts[ahead.number++];
        if (!ahead.lasts)
            ahead.lasts = SDL_max((int)p->lasts, 1);
        if (!load(p->at, p->size) || !cinepak_decode(&ahead.picture, film.data, p->size))
            continue;
        if (ahead.count && ahead.moves && !looks_different(seen(ahead.count - 1)->dots, ahead.picture.full, (int)size))
            continue;
        memcpy(s->dots, ahead.picture.full, size * 4);
        s->time = p->time;
        s->asked = 0;
        SDL_SetAtomicInt(&s->way.done, 0);
        if (!ahead.count++)
            ahead.from = ahead.to = (float)p->time;
    }
    if (ahead.moves)
        look_for_next();
}

int movie_moves(void) { return film.state >= OPEN && ahead.works && settings.film_motion; }

/* So many blanks after movie_begin() */
void movie_at(float blanks)
{
    float time, part = 0;

    if (film.state < OPEN || !ahead.works || !ahead.count)
        return;
    if (ahead.moves) {
        /* 60 or 30 a second. A picture later than the film has it: half of that because a movement now ends when its picture
         * comes, not only begins to be seen; and the sound is heard a little later than it is made */
        const int step = settings.film_motion == 2 ? 2 : 1;
        const int blank = (int)((double)ahead.clock * 60 / (SCSP_RATE * 1.001) + blanks + 0.05);
        time = (float)((double)(blank / step * step) * 1.001 / 60 * film.scale) - (float)ahead.lasts;
    } else
        time = (float)((double)ahead.clock * film.scale / SCSP_RATE);
    while (ahead.count > 1) {
        if (!ahead.moves) {
            if (time < (float)seen(1)->time)
                break;
        } else {
            if (!ahead.planned && time < (float)seen(1)->time - (float)ahead.lasts * 2)
                break;                      /* there is time: the next ones may still be found */
            if (!ahead.planned)
                plan();
            if (time < ahead.to)
                break;
        }
        go_on();
    }
    if (ahead.count > 1 && ahead.planned && ahead.to > ahead.from && time > ahead.from)
        part = (time - ahead.from) / (ahead.to - ahead.from);
    if (!ahead.smooth && part > 0)
        part = part < 0.5f ? 0 : 1;
    if (part == ahead.part)
        return;
    ahead.part = part;
    ahead.changed = 1;
    if (part > 0 && part < 1)
        between_make(&seen(1)->way, part, ahead.shown);
    else
        memcpy(ahead.shown, seen(part >= 1)->dots, sizeof ahead.shown);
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
    if (load(film.parts[film.next_picture].at, film.parts[film.next_picture].size))        /* damaged: the picture before stays */
        cinepak_decode(&film.picture, film.data, film.parts[film.next_picture].size);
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
    film.sound_left = film.sound_size = 0;
    free(film.sound);
    film.sound = malloc(p->size + 1);
    if (!film.sound || !file_read(film.file, p->at, film.sound, p->size))
        return 0;
    film.sound_left = film.sound_size = (int)(film.stereo ? p->size / 2 : p->size);
    return film.sound_size > 0;
}

/* The two pictures a decoder has are what all of the film's until then made of them, since the last whole one */
static void decode_until(Cinepak *c, int count)
{
    int i = count - 1;

    while (i > 0 && !film.parts[i].whole)
        i--;
    for (i = SDL_max(i, 0); i < count; i++)
        if (film.parts[i].time != SOUND && load(film.parts[i].at, film.parts[i].size))
            cinepak_decode(c, film.data, film.parts[i].size);
}

/* Of a film only the places in it are kept. The rest is read from the disc again */
void movie_state(void)
{
    struct { int file, state, next_picture, ready, next_sound, sound_left; u32 head, to, line; u64 clock; } is;

    memset(&is, 0, sizeof is);
    is.file = film.file, is.state = film.state, is.next_picture = film.next_picture, is.ready = film.ready;
    is.next_sound = film.next_sound, is.sound_left = film.sound_left;
    is.head = film.head, is.to = film.to, is.line = film.line, is.clock = film.clock;
    KEEP(is);
    if (!state_loads())
        return;
    close_film();
    if (is.state >= OPEN) {
        u8 head[HEAD];
        int shown;
        memcpy(head, at(is.head), HEAD);
        if (!open_film(is.file, is.head))
            fail("The disc image is damaged (a film)");
        memcpy(at(is.head), head, HEAD);
        film.state = is.state;
        film.to = is.to, film.line = is.line;
        film.next_picture = is.next_picture, film.ready = is.ready;
        film.clock = is.clock;
        shown = SDL_min(is.next_picture + is.ready, film.count);        /* so many parts were looked at */
        decode_until(&film.picture, shown);
        while (shown > 0 && (film.parts[shown - 1].time == SOUND || (shown > 1 && film.parts[shown - 1].time > now())))
            shown--;                        /* the one that is seen now; movie_begin() goes on from there */
        if (shown > 0 && ahead.works) {
            ahead.number = shown - 1;
            decode_until(&ahead.picture, ahead.number);
        }
        if (is.next_sound > 0) {
            film.next_sound = is.next_sound - 1;
            next_sound();
            film.sound_left = SDL_min(is.sound_left, film.sound_size);
        }
    }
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
