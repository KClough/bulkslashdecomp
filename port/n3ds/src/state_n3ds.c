/* src/state.c for the 3DS: save states (docs/STATES.md). The same idea, the game on a C stack of its own that is kept too.
 * What differs: the game's memory and the program are always at the same place here, so nothing has to be moved; a program at
 * another place counts as another version. The files are packed, as the SD card is slow: a head with a small picture, then blocks.
 * What is in them, in order: the stack, then what each source file keeps. */
#include <setjmp.h>
#include <stdlib.h>
#include <time.h>
#include "main.h"
#include "state.h"
#include "english.h"
#include "plat.h"
#include "regions.h"
#include "render_n3ds.h"
#include "main_n3ds.h"

enum { STACK_SIZE = 96 << 10, VERSION = 1, BLOCK = 0x10000, KEPT = 104, BACK = 100, UNUSED = 0xA5 };

/* ---- two stacks ---- */

/* Keeps what a call must keep, and where that is in *was; goes on where `to` was kept */
void state_switch(void **was, void *to);
__asm__(".text\n.arm\n.balign 4\n.global state_switch\n.type state_switch, %function\nstate_switch:\n"
        "push {r3-r11, lr}\nvpush {d8-d15}\nstr sp, [r0]\nmov sp, r1\nvpop {d8-d15}\npop {r3-r11, pc}\n.size state_switch, .-state_switch\n");

static u8 stack[STACK_SIZE] __attribute__((aligned(8)));
static void *game_sp, *main_sp;         /* where the one that waits was left */
static void (*game_starts)(void);
static void (*host_work)(int);
static int host_number, in_game, why_left;
static jmp_buf out;
static int wanted, wanted_slot, wanted_save;
static char said[80];

const char *state_said(void) { return said; }
int states_work(void) { return 1; }

static void state_first(void)
{
    game_starts();
    state_leave(LEFT_QUIT);
}

int state_run(void (*game)(void))
{
    u8 *const top = stack + STACK_SIZE - KEPT;

    why_left = in_game = 0;
    if (setjmp(out))
        return why_left;
    game_starts = game;
    memset(stack, UNUSED, sizeof stack);
    memset(top, 0, KEPT);
    *(u32 *)(void *)(top + BACK) = (u32)(uintptr_t)state_first;
    game_sp = top;
    for (;;) {                          /* the game goes on until it wants something of the system, again and again */
        in_game = 1;
        state_switch(&main_sp, game_sp);
        in_game = 0;
        if (why_left)
            return why_left;
        host_work(host_number);
    }
}

void state_host(void (*work)(int), int number)
{
    if (!in_game) {
        work(number);
        return;
    }
    host_work = work;
    host_number = number;
    state_switch(&game_sp, main_sp);
}

void state_leave(int why)
{
    why_left = why;
    if (in_game)
        state_switch(&game_sp, main_sp);
    longjmp(out, 1);
}

/* ---- packing: as LZ4 does it, in blocks of 64 KB ---- */

static u32 four(const u8 *p) { u32 v; memcpy(&v, p, 4); return v; }

static u8 *put_length(u8 *to, size_t n)
{
    for (; n >= 255; n -= 255)
        *to++ = 255;
    *to++ = (u8)n;
    return to;
}

/* 0: it wouldn't get smaller than `most` */
static size_t pack(const u8 *from, size_t size, u8 *to, size_t most)
{
    enum { BITS = 13, LEAST = 4 };
    static u16 seen[1 << BITS];
    u8 *const start = to, *const end = to + most;
    size_t i = 0, done = 0;

    memset(seen, 0, sizeof seen);
    for (;;) {
        size_t match = 0, before = 0, plain;
        while (i + 16 < size) {
            const u32 v = four(from + i), h = v * 2654435761u >> (32 - BITS);
            before = seen[h];
            seen[h] = (u16)i;
            if (before < i && four(from + before) == v) {
                match = LEAST;
                while (i + match + 4 <= size && four(from + before + match) == four(from + i + match))
                    match += 4;
                while (i + match < size && from[before + match] == from[i + match])
                    match++;
                break;
            }
            i += 1 + ((i - done) >> 6);
        }
        plain = (match ? i : size) - done;
        if ((size_t)(end - to) < plain + plain / 255 + match / 255 + 8)
            return 0;
        *to++ = (u8)(SDL_min(plain, 15u) << 4 | (match ? SDL_min(match - LEAST, 15u) : 0));
        if (plain >= 15)
            to = put_length(to, plain - 15);
        memcpy(to, from + done, plain);
        to += plain;
        if (!match)
            return (size_t)(to - start);
        *to++ = (u8)(i - before);
        *to++ = (u8)((i - before) >> 8);
        if (match - LEAST >= 15)
            to = put_length(to, match - LEAST - 15);
        done = i += match;
    }
}

/* 0: damaged */
static int unpack(const u8 *from, size_t size, u8 *to, size_t wanted_size)
{
    const u8 *const end = from + size;
    size_t at_byte = 0;

    while (from < end) {
        const u8 how = *from++;
        size_t n = how >> 4, back;
        u8 more;
        if (n == 15)
            do {
                if (from == end)
                    return 0;
                n += more = *from++;
            } while (more == 255);
        if (n > (size_t)(end - from) || n > wanted_size - at_byte)
            return 0;
        memcpy(to + at_byte, from, n);
        at_byte += n, from += n;
        if (from == end)
            break;
        if (end - from < 2)
            return 0;
        back = from[0] | (size_t)from[1] << 8;
        from += 2;
        n = how & 15;
        if (n == 15)
            do {
                if (from == end)
                    return 0;
                n += more = *from++;
            } while (more == 255);
        n += 4;
        if (!back || back > at_byte || n > wanted_size - at_byte)
            return 0;
        for (; n; n--, at_byte++)
            to[at_byte] = to[at_byte - back];
    }
    return at_byte == wanted_size;
}

static u32 crc(u32 is, const void *what, size_t size)
{
    static u32 table[256];
    const u8 *p = what;
    u32 i, k;

    if (!table[1])
        for (i = 0; i < 256; i++) {
            u32 v = i;
            for (k = 0; k < 8; k++)
                v = v >> 1 ^ (v & 1 ? 0xEDB88320u : 0);
            table[i] = v;
        }
    for (is = ~is; size; size--)
        is = is >> 8 ^ table[(is ^ *p++) & 255];
    return ~is;
}

/* ---- a file, in memory ---- */

typedef struct {
    char magic[8];
    u32 version, head, build, disc;     /* head: the size of this */
    u32 sum, size, raw;                 /* of all that follows this struct; how much that is unpacked */
    u32 sp;
    s64 time;                           /* seconds since 1970, as the 3DS's own clock has it */
    char where[16];
    s32 wide, high;
    u32 dots[STATE_WIDE * STATE_HIGH];
} Head;
static const char magic[8] = { 'B', 'S', '3', 'D', 'S', 'S', 'T', '\n' };

static u8 *bytes, block[BLOCK];
static size_t at_byte, room, in_block, block_size, raw_size;
static int loads, failed;

int state_loads(void) { return loads; }

static void write_block(void)
{
    u32 sizes[2] = { (u32)in_block, 0 };

    if (!in_block || failed)
        return;
    if (at_byte + sizeof sizes + BLOCK > room) {
        u8 *const b = realloc(bytes, room + (1 << 20));
        if (!b) {
            failed = 1;
            return;
        }
        bytes = b;
        room += 1 << 20;
    }
    sizes[1] = (u32)pack(block, in_block, bytes + at_byte + sizeof sizes, in_block);
    if (!sizes[1])
        memcpy(bytes + at_byte + sizeof sizes, block, sizes[1] = (u32)in_block);
    memcpy(bytes + at_byte, sizes, sizeof sizes);
    at_byte += sizeof sizes + sizes[1];
    raw_size += in_block;
    in_block = 0;
}

/* 0: there is none, or it is damaged */
static int read_block(size_t size)
{
    u32 sizes[2];

    in_block = block_size = 0;
    if (size - at_byte < sizeof sizes)
        return 0;
    memcpy(sizes, bytes + at_byte, sizeof sizes);
    at_byte += sizeof sizes;
    if (!sizes[0] || sizes[0] > BLOCK || sizes[1] > sizes[0] || sizes[1] > size - at_byte)
        return 0;
    if (sizes[1] == sizes[0])
        memcpy(block, bytes + at_byte, sizes[0]);
    else if (!unpack(bytes + at_byte, sizes[1], block, sizes[0]))
        return 0;
    at_byte += sizes[1];
    block_size = sizes[0];
    return 1;
}

static size_t file_size;

void state_keep(void *what, size_t size)
{
    u8 *p = what;

    while (size && !failed) {
        size_t n;
        if (!loads) {
            n = SDL_min(size, BLOCK - in_block);
            memcpy(block + in_block, p, n);
            in_block += n;
            if (in_block == BLOCK)
                write_block();
        } else {
            if (in_block == block_size && !read_block(file_size)) {
                failed = 1;
                return;
            }
            n = SDL_min(size, block_size - in_block);
            memcpy(p, block + in_block, n);
            in_block += n;
        }
        p += n;
        size -= n;
    }
}

static void memory_state(void)
{
    size_t i;

    for (i = 0; i < SDL_arraysize(regions); i++)
        state_keep(at(regions[i].at), regions[i].size);
}

/* In this order they are loaded: what is made again may need what comes before */
static const struct { char name[8]; void (*keep)(void); } pieces[] = {
    { "memory", memory_state }, { "base", base_state }, { "main", main_state }, { "sh2", sh2_state }, { "sgl", sgl_state },
    { "motion", motion_state }, { "wide", wide_state }, { "cheats", cheats_state }, { "gfs", gfs_state }, { "scsp", scsp_state },
    { "sound", sound_state }, { "movie", movie_state }, { "backup", backup_state }, { "render", render_state },
#ifdef PILOT
    { "pilot", pilot_state },
#endif
};

static const char *all_pieces(void)     /* NULL, or which one failed */
{
    size_t i;

    state_keep(game_sp, (size_t)(stack + STACK_SIZE - (u8 *)game_sp));
    for (i = 0; i < SDL_arraysize(pieces); i++) {
        char name[8];
        memcpy(name, pieces[i].name, sizeof name);
        KEEP(name);
        if (failed || memcmp(name, pieces[i].name, sizeof name))
            return pieces[i].name;
        pieces[i].keep();
        if (failed)
            return pieces[i].name;
    }
    return NULL;
}

/* A state holds places in the program, so it is only for the very same one at the same place. What the loader writes into its first
 * words is left out */
static u32 this_build(void)
{
    extern const u8 _start[], _init[], __exidx_start[];
    static u32 is;

    if (!is) {
        const u32 places[] = { (u32)(uintptr_t)_start, (u32)(uintptr_t)stack, (u32)(uintptr_t)__exidx_start };
        is = crc(crc(0, places, sizeof places), _init, (size_t)(__exidx_start - _init)) | 1;
    }
    return is;
}

static u32 disc_sum;
void state_disc(const void *first_program, u32 size)
{
    disc_sum = crc(crc((u32)english, disc_files, (size_t)disc_file_count * sizeof *disc_files), first_program, size);
}

/* ---- files ---- */

static void path_of(char *path, size_t size, int n) { snprintf(path, size, "%sslot%d.state", save_folder(), n + 1); }

static const char *place_name(void)
{
    static const struct { const char *is, *name; } names[] = { { "title", "Title" }, { "select", "Briefing" }, { "movie", "Film" },
        { "ending", "Ending" }, { "ranking", "Ranking" } };
    static char stage[16];
    int i;

    if (!overlay)
        return "Start";
    if (!strncmp(overlay->name, "stage", 5)) {
        snprintf(stage, sizeof stage, "Stage %c", overlay->name[5]);
        return stage;
    }
    for (i = 0; i < (int)SDL_arraysize(names); i++)
        if (!strcmp(overlay->name, names[i].is))
            return names[i].name;
    return "Start";
}

static const char *write_file(int n)
{
    char path[300], other[310];
    FILE *f;
    int ok;

    path_of(path, sizeof path, n);
    snprintf(other, sizeof other, "%s.new", path);
    f = fopen(other, "wb");
    if (!f)
        return "the SD card can't be written";
    setvbuf(f, NULL, _IONBF, 0);
    ok = fwrite(bytes, 1, at_byte, f) == at_byte;
    ok &= fclose(f) == 0;
    if (ok && SDL_RenamePath(other, path))
        return NULL;
    if (!ok)
        remove(other);
    return ok ? "the SD card can't be written" : "is the SD card full?";
}

static int deepest(void)                /* so much of the stack was ever used */
{
    int i = 0;

    while (i < STACK_SIZE && stack[i] == UNUSED)
        i++;
    return STACK_SIZE - i;
}

static int save(int n)
{
    const u64 from = plat_ns();
    u64 made;
    const char *wrong;
    static Head h;

    memset(&h, 0, sizeof h);
    memcpy(h.magic, magic, sizeof magic);
    h.version = VERSION;
    h.head = sizeof h;
    h.build = this_build();
    h.disc = disc_sum;
    h.sp = (u32)(uintptr_t)game_sp;
    h.time = time(NULL);
    strlcpy(h.where, place_name(), sizeof h.where);
    if (!render_small(h.dots, STATE_WIDE, STATE_HIGH, &h.wide, &h.high))
        h.wide = h.high = 0;
    failed = loads = 0;
    in_block = raw_size = 0;
    at_byte = sizeof h;
    room = 2 << 20;
    bytes = malloc(room);
    failed = !bytes;
    all_pieces();
    write_block();
    if (!failed) {
        h.size = (u32)(at_byte - sizeof h);
        h.raw = (u32)raw_size;
        h.sum = crc(crc(0, &h, sizeof h), bytes + sizeof h, h.size);
        memcpy(bytes, &h, sizeof h);
    }
    made = plat_ns();
    wrong = failed ? "not enough memory" : write_file(n);
    if (wrong)
        snprintf(said, sizeof said, "It can't be saved: %s", wrong);
    else
        snprintf(said, sizeof said, "Saved in slot %d", n + 1);
    log_line("state %d: %s, %s, frame %d, %d KB of %d, stack %d bytes, at most %d, made in %d ms, written in %d ms", n + 1, said, h.where, frame_number(),
             (int)(at_byte >> 10), (int)(raw_size >> 10), (int)(stack + STACK_SIZE - (u8 *)game_sp), deepest(), (int)((made - from) / 1000000),
             (int)((plat_ns() - made) / 1000000));
    free(bytes);
    bytes = NULL;
    state_look();
    return 1;
}

/* What is wrong with a file's head, or STATE_GOOD */
static int head_is(const Head *h, size_t size)
{
    if (size < sizeof *h || memcmp(h->magic, magic, sizeof magic))
        return STATE_BROKEN;
    if (h->version != VERSION || h->head != sizeof *h || h->build != this_build() || h->disc != disc_sum)
        return STATE_OTHER;
    return size == sizeof *h + (size_t)h->size && h->wide >= 0 && h->wide <= STATE_WIDE && h->high >= 0 && h->high <= STATE_HIGH ?
        STATE_GOOD : STATE_BROKEN;
}

/* Everything that can be wrong, before anything of the game is touched */
static const char *check_file(size_t size)
{
    static const char damaged[] = "This state is damaged";
    Head *const h = (Head *)(void *)bytes;
    const u32 low = (u32)(uintptr_t)stack + 4096, top = (u32)(uintptr_t)stack + STACK_SIZE;
    size_t raw = 0;
    u32 sum;

    switch (size < sizeof *h ? STATE_BROKEN : head_is(h, size)) {
    case STATE_BROKEN: return damaged;
    case STATE_OTHER: return h->version == VERSION && h->build == this_build() ? "This state is from another disc" :
        "This state is from another version of the program";
    }
    sum = h->sum;
    h->sum = 0;
    if (crc(0, bytes, size) != sum || h->sp & 7 || h->sp < low || h->sp > top - KEPT)
        return damaged;
    for (at_byte = sizeof *h; at_byte < size; raw += block_size)
        if (!read_block(size))
            return damaged;
    return raw == h->raw ? NULL : damaged;
}

static int load(int n)
{
    const u64 from = plat_ns();
    u64 read;
    const char *wrong, *piece;
    char path[300];

    path_of(path, sizeof path, n);
    file_size = 0;
    bytes = SDL_LoadFile(path, &file_size);
    read = plat_ns();
    wrong = bytes ? check_file(file_size) : "This state can't be read";
    if (wrong) {
        strlcpy(said, wrong, sizeof said);
        log_line("state %d: %s", n + 1, wrong);
        free(bytes);
        bytes = NULL;
        state_look();
        return 1;
    }
    movie_forget();
    game_sp = (void *)(uintptr_t)((Head *)(void *)bytes)->sp;
    loads = 1;
    failed = 0;
    in_block = block_size = 0;
    at_byte = sizeof(Head);
    piece = all_pieces();
    if (piece || at_byte != file_size || in_block != block_size)
        fail("The state can't be loaded (%.8s)", piece ? piece : "end");        /* never: the same program wrote as much */
    loads = 0;
    free(bytes);
    bytes = NULL;
    said[0] = 0;
    log_line("state %d: loaded, %s, frame %d, %d KB, read in %d ms, all %d ms", n + 1, place_name(), frame_number(), (int)(file_size >> 10),
             (int)((read - from) / 1000000), (int)((plat_ns() - from) / 1000000));
    return 0;
}

/* ---- the slots ---- */

static StateSlot slots[STATE_SLOTS];

const StateSlot *state_slot(int n) { return &slots[n]; }

static int look_at_file(const char *path, Head *h)      /* STATE_... */
{
    FILE *f = fopen(path, "rb");
    size_t got;
    long size;

    if (!f)
        return STATE_EMPTY;
    memset(h, 0, sizeof *h);
    setvbuf(f, NULL, _IONBF, 0);
    got = fread(h, 1, sizeof *h, f);
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    fclose(f);
    return got == sizeof *h && size > 0 ? head_is(h, (size_t)size) : STATE_BROKEN;
}

void state_look(void)
{
    static Head h;
    int n;

    for (n = 0; n < STATE_SLOTS; n++) {
        StateSlot *s = &slots[n];
        char path[300], other[310];
        time_t t;
        struct tm *d;
        path_of(path, sizeof path, n);
        memset(s, 0, sizeof *s);
        s->is = look_at_file(path, &h);
        if (s->is == STATE_EMPTY) {     /* switched off between the two halves of SDL_RenamePath? */
            snprintf(other, sizeof other, "%s.new", path);
            if (look_at_file(other, &h) == STATE_GOOD && rename(other, path) == 0)
                s->is = STATE_GOOD;
        }
        if (s->is != STATE_GOOD)
            continue;
        h.where[sizeof h.where - 1] = 0;
        strlcpy(s->where, h.where, sizeof s->where);
        t = (time_t)h.time;
        d = gmtime(&t);
        if (d)
            strftime(s->when, sizeof s->when, "%Y-%m-%d %H:%M", d);
        s->wide = h.wide;
        s->high = h.high;
        memcpy(s->dots, h.dots, sizeof s->dots);
    }
}

void state_ask(int is_save, int n)
{
    if (n < 0 || n >= STATE_SLOTS)
        return;
    said[0] = 0;
    wanted = 1;
    wanted_save = is_save;
    wanted_slot = n;
}

int state_point(void)
{
    int again;

    if (!wanted)
        return 0;
    wanted = 0;
    plat_audio_pause(1);
    pad_say(wanted_save ? "Saving..." : "Loading...");
    again = wanted_save ? save(wanted_slot) : load(wanted_slot);
    plat_audio_pause(0);
    return again;
}
