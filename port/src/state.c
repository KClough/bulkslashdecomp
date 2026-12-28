/* Save states.
 *
 * The game is C that calls itself deeper and deeper and never comes back: where it is, is on its stack. So the game runs on
 * a stack of its own, at a fixed place, and at state_point() it can be left like a coroutine. Then nobody is on that stack,
 * and it is copied like any other memory. The program is linked to a fixed place, so what the stack points to is there in
 * the next process too. That only holds for the very same program, which is checked.
 *
 * A file: Head, the small picture, then pieces, each a name, a size and so many bytes: first the stack, then what each source
 * file keeps. All of it is checked before anything is changed. */
#include <setjmp.h>
#include <stdlib.h>
#include "main.h"
#include "state.h"
#include "english.h"

static int why_left;
static int again;
static char said[80];

const char *state_said(void) { return said; }

#if STATES
#include <sys/mman.h>
#ifndef MAP_FIXED_NOREPLACE
#define MAP_FIXED_NOREPLACE 0x100000
#endif

#define STACK_AT 0x1000000000ull        /* 64 GB: far from the program and from what the system puts anywhere */
#define MEMORY_AT 0x1100000000ull
enum { STACK_SIZE = 16 << 20, VERSION = 1, MOST = 64 << 20 };

/* ---- two stacks ---- */

/* Keeps what a call must keep, and where that is in *was; goes on where `to` was kept */
void state_switch(void **was, void *to);
void state_first(void);
#if defined __aarch64__
__asm__(".text\n.balign 16\n.global state_switch\n.type state_switch, %function\nstate_switch:\n"
        "sub sp, sp, #160\nstp x19, x20, [sp]\nstp x21, x22, [sp, #16]\nstp x23, x24, [sp, #32]\nstp x25, x26, [sp, #48]\n"
        "stp x27, x28, [sp, #64]\nstp x29, x30, [sp, #80]\nstp d8, d9, [sp, #96]\nstp d10, d11, [sp, #112]\n"
        "stp d12, d13, [sp, #128]\nstp d14, d15, [sp, #144]\nmov x9, sp\nstr x9, [x0]\nmov sp, x1\n"
        "ldp x19, x20, [sp]\nldp x21, x22, [sp, #16]\nldp x23, x24, [sp, #32]\nldp x25, x26, [sp, #48]\n"
        "ldp x27, x28, [sp, #64]\nldp x29, x30, [sp, #80]\nldp d8, d9, [sp, #96]\nldp d10, d11, [sp, #112]\n"
        "ldp d12, d13, [sp, #128]\nldp d14, d15, [sp, #144]\nadd sp, sp, #160\nret\n.size state_switch, .-state_switch\n");
enum { KEPT = 160, BACK = 88 };
#else
__asm__(".text\n.balign 16\n.global state_switch\n.type state_switch, @function\nstate_switch:\n"
        "pushq %rbp\npushq %rbx\npushq %r12\npushq %r13\npushq %r14\npushq %r15\nmovq %rsp, (%rdi)\nmovq %rsi, %rsp\n"
        "popq %r15\npopq %r14\npopq %r13\npopq %r12\npopq %rbx\npopq %rbp\nretq\n.size state_switch, .-state_switch\n");
enum { KEPT = 64, BACK = 48 };          /* 8 more: at the start of a routine the stack is 8 off from 16 */
#endif

static u8 *stack;
static void *game_sp, *main_sp;         /* where the one that waits was left */
static void (*game_starts)(void);
static int works, wanted, wanted_slot, wanted_save;

int states_work(void) { return works; }

void *state_memory(size_t size)
{
    void *p;

    if (!stack) {
        p = mmap((void *)STACK_AT, STACK_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | MAP_FIXED_NOREPLACE, -1, 0);
        stack = p == MAP_FAILED ? NULL : p;
    }
    p = mmap((void *)MEMORY_AT, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | MAP_FIXED_NOREPLACE, -1, 0);
    works = stack == (u8 *)STACK_AT && p == (void *)MEMORY_AT;
    if (works)
        return p;
    log_line("no save states: their place in memory is taken");
    if (p != MAP_FAILED)
        munmap(p, size);
    return NULL;
}

void state_first(void)
{
    game_starts();
    state_leave(LEFT_QUIT);
}

static jmp_buf out;                     /* without states the game is on the program's own stack */

static int do_it(void);

int state_run(void (*game)(void))
{
    u8 *top = stack + STACK_SIZE - KEPT;

    if (!works) {
        const int why = setjmp(out);
        if (why)
            return why;
        game();
        return LEFT_QUIT;
    }
    game_starts = game;
    memset(top, 0, KEPT);
    *(u64 *)(void *)(top + BACK) = (u64)(uintptr_t)state_first;
    game_sp = top;
    why_left = 0;
    for (;;) {
        state_switch(&main_sp, game_sp);
        if (why_left)
            return why_left;
        again = do_it();
    }
}

void state_leave(int why)
{
    if (!works)
        longjmp(out, why);
    why_left = why;
    state_switch(&game_sp, main_sp);
}

int state_point(void)
{
    if (!wanted || !works)
        return 0;
    state_switch(&game_sp, main_sp);
    return again;
}

/* ---- pieces ---- */

typedef struct {
    char magic[8];
    u32 version, head;                  /* head: the size of this and the picture */
    u64 build, disc;
    u32 sum, size;                      /* of all that follows this struct */
    u64 sp;
    s64 time;                           /* nanoseconds since 1970 */
    char where[16];
    s32 wide, high;
    u32 dots[STATE_WIDE * STATE_HIGH];
} Head;
static const char magic[8] = { 'B', 'S', 'S', 'T', 'A', 'T', 'E', '\n' };

static u8 *bytes;                       /* a file in the making, or one that is read */
static size_t at_byte, room, end;
static int loads, failed;

int state_loads(void) { return loads; }

static void put(const void *what, size_t size)
{
    if (at_byte + size > room) {
        size_t more = SDL_max(room * 2, at_byte + size + (1 << 20));
        u8 *b = failed ? NULL : realloc(bytes, more);
        if (!b) {
            failed = 1;
            return;
        }
        bytes = b;
        room = more;
    }
    memcpy(bytes + at_byte, what, size);
    at_byte += size;
}

void state_keep(void *what, size_t size)
{
    if (!loads)
        put(what, size);
    else if (failed || size > end - at_byte)
        failed = 1;
    else {
        memcpy(what, bytes + at_byte, size);
        at_byte += size;
    }
}

/* Of the game's memory only what isn't 0. The two places of effects.c are no part of the game: what is there is made again */
static int is_ours(u32 a) { return (a >= 0x05A80000u && a < 0x05B00000u) || (a >= 0x05D80000u && a < 0x05E00000u); }

static int is_zero(const u8 *p, u32 size)
{
    u64 a[8];
    u32 i;

    for (i = 0; i < size; i += sizeof a) {
        memcpy(a, p + i, sizeof a);
        if (a[0] | a[1] | a[2] | a[3] | a[4] | a[5] | a[6] | a[7])
            return 0;
    }
    return 1;
}

static void memory_state(void)
{
    enum { PAGE = 4096 };
    u32 a, next = 0;

    if (!loads) {
        for (a = 0; a < MEMORY_SIZE; a += PAGE)
            if (!is_ours(a) && !is_zero(memory + a, PAGE)) {
                put(&a, 4);
                put(memory + a, PAGE);
            }
        a = MEMORY_SIZE;
        put(&a, 4);
        return;
    }
    state_keep(&next, 4);
    for (a = 0; a < MEMORY_SIZE && !failed; a += PAGE)
        if (a == next) {
            state_keep(memory + a, PAGE);
            state_keep(&next, 4);
        } else if (!is_ours(a) && !is_zero(memory + a, PAGE))
            memset(memory + a, 0, PAGE);
    failed |= next != MEMORY_SIZE;
}

/* In this order they are loaded: what is made again may need what comes before */
static const struct { char name[8]; void (*keep)(void); } pieces[] = {
    { "memory", memory_state }, { "base", base_state }, { "main", main_state }, { "sh2", sh2_state }, { "sgl", sgl_state },
    { "motion", motion_state }, { "wide", wide_state }, { "far", far_state }, { "cheats", cheats_state }, { "gfs", gfs_state },
    { "scsp", scsp_state }, { "sound", sound_state }, { "effects", effects_state }, { "movie", movie_state },
    { "backup", backup_state }, { "rumble", rumble_state }, { "room", room_state }, { "mouse", mouse_state },
    { "render", render_state },
#ifdef PILOT
    { "pilot", pilot_state },
#endif
};
enum { PIECES = SDL_arraysize(pieces) };
typedef struct { char name[8]; u32 size; } Piece;

static u64 sum64(u64 h, const void *what, size_t size)
{
    const u8 *p = what;
    u64 v;

    for (; size >= 8; size -= 8, p += 8) {
        memcpy(&v, p, 8);
        h = (h ^ v) * 0x9E3779B97F4A7C15ull;
        h ^= h >> 32;
    }
    for (; size; size--)
        h = (h ^ *p++) * 0x100000001B3ull;
    return h;
}

/* The program's own code: any change of it moves something the stack points to */
static u64 this_build(void)
{
    extern const char __executable_start[], etext[];
    static u64 is;

    if (!is)
        is = sum64(sizeof(Head), __executable_start, (size_t)(etext - __executable_start));
    return is;
}

static u64 this_disc(void)
{
    static u64 is;
    int i;

    if (!is) {
        is = sum64((u64)english + 1, disc_files, (size_t)disc_file_count * sizeof *disc_files);
        for (i = 0; i < disc_file_count; i++)
            if (!strcmp(disc_files[i].name, "1ST.BIN")) {
                void *all = malloc(disc_files[i].size);
                if (all && file_read(i, 0, all, disc_files[i].size))
                    is = sum64(is, all, disc_files[i].size);
                free(all);
            }
    }
    return is;
}

/* ---- files ---- */

static void path_of(char *path, size_t size, int n) { SDL_snprintf(path, size, "%sslot%d.state", save_folder(), n + 1); }

static const char *place_name(void)
{
    static const struct { const char *is, *name; } names[] = { { "title", "Title" }, { "select", "Briefing" }, { "movie", "Film" },
        { "ending", "Ending" }, { "ranking", "Ranking" } };
    static char stage[16];
    int i;

    if (!overlay)
        return "Start";
    if (!strncmp(overlay->name, "stage", 5)) {
        SDL_snprintf(stage, sizeof stage, "Stage %c", overlay->name[5]);
        return stage;
    }
    for (i = 0; i < (int)SDL_arraysize(names); i++)
        if (!strcmp(overlay->name, names[i].is))
            return names[i].name;
    return "Start";
}

static const char *write_file(int n, const void *what, size_t size)
{
    char path[2100], other[2110];
    SDL_IOStream *f;
    int ok;

    path_of(path, sizeof path, n);
    SDL_snprintf(other, sizeof other, "%s.new", path);
    f = SDL_IOFromFile(other, "wb");
    if (!f)
        return SDL_GetError();
    ok = SDL_WriteIO(f, what, size) == size;
    ok &= SDL_FlushIO(f);                                   /* on the disk, before it takes the old one's place */
    ok &= SDL_CloseIO(f);
    if (ok && SDL_RenamePath(other, path))
        return NULL;
    SDL_RemovePath(other);
    return ok ? SDL_GetError() : "the disk is full?";
}

#ifdef PILOT
/* Tests: what on the stack looks like an address that means nothing in another process */
static void look_at_stack(void)
{
    extern const char __executable_start[], _end[];
    const u64 *p;
    char line[512];
    FILE *f = fopen("/proc/self/maps", "r");
    unsigned long long from, to;

    while (f && fgets(line, sizeof line, f))
        if (sscanf(line, "%llx-%llx", &from, &to) == 2 && from != STACK_AT && from != MEMORY_AT &&
            !(from >= (u64)(uintptr_t)__executable_start && from < (u64)(uintptr_t)_end))
            for (p = game_sp; (const u8 *)p < stack + STACK_SIZE; p++)
                if (*p >= from && *p < to) {
                    const u64 *f = game_sp;             /* aarch64: each frame begins with the address of the next one's */
                    u64 in = 0;
                    int far = 0;
                    for (f += 10; f[0] > (u64)(uintptr_t)f && f[0] <= (u64)(uintptr_t)p; f = (const u64 *)(uintptr_t)f[0])
                        in = f[1];
                    far = (int)((const u8 *)p - (const u8 *)f);
                    printf("stack: %llx at -%d is in %llx+%d in %s", (unsigned long long)*p, (int)(stack + STACK_SIZE - (const u8 *)p), (unsigned long long)in, far, line);
                }
    if (f)
        fclose(f);
}
#endif

static int save(int n)
{
    const u64 from = SDL_GetTicksNS();
    const char *wrong;
    static Head h;
    SDL_Time time = 0;
    int i;

#ifdef PILOT
    look_at_stack();
#endif
    SDL_zero(h);
    memcpy(h.magic, magic, sizeof magic);
    h.version = VERSION;
    h.head = sizeof h;
    h.build = this_build();
    h.disc = this_disc();
    h.sp = (u64)(uintptr_t)game_sp;
    SDL_GetCurrentTime(&time);
    h.time = time;
    SDL_strlcpy(h.where, place_name(), sizeof h.where);
    render_frame(1);                                        /* without the menu */
    if (!render_picture(h.dots, STATE_WIDE, STATE_HIGH, &h.wide, &h.high))
        h.wide = h.high = 0;
    at_byte = 0;
    failed = loads = 0;
    put(&h, sizeof h);
    for (i = -1; i < PIECES; i++) {
        Piece p = { "stack", 0 };
        const size_t start = at_byte;
        if (i >= 0)
            memcpy(p.name, pieces[i].name, sizeof p.name);
        put(&p, sizeof p);
        if (i < 0)
            put(game_sp, (size_t)(stack + STACK_SIZE - (u8 *)game_sp));
        else
            pieces[i].keep();
        if (failed)
            break;
        p.size = (u32)(at_byte - start - sizeof p);
        memcpy(bytes + start, &p, sizeof p);
    }
    if (!failed) {
        h.size = (u32)(at_byte - sizeof h);
        h.sum = 0;
        memcpy(bytes, &h, sizeof h);
        h.sum = SDL_crc32(0, bytes, at_byte);
        memcpy(bytes, &h, sizeof h);
    }
    wrong = failed ? "not enough memory" : write_file(n, bytes, at_byte);
    if (wrong)
        SDL_snprintf(said, sizeof said, "It can't be saved: %s", wrong);
    else
        SDL_snprintf(said, sizeof said, "Saved in slot %d", n + 1);
    log_line("state %d: %s, %s, frame %d, %d KB, stack %d bytes, %d ms", n + 1, said, h.where, frame_number(), (int)(at_byte >> 10),
             (int)(stack + STACK_SIZE - (u8 *)game_sp), (int)((SDL_GetTicksNS() - from) / 1000000));
    free(bytes);
    bytes = NULL;
    room = 0;
    state_look();
    return 1;
}

/* What is wrong with a file's head, or 0 */
static int head_is(const Head *h, size_t size)
{
    if (size < 40 || memcmp(h->magic, magic, sizeof magic))
        return STATE_BROKEN;
    if (h->version != VERSION || h->head != sizeof *h || h->build != this_build() || h->disc != this_disc())
        return STATE_OTHER;
    return size == sizeof *h + (size_t)h->size && h->wide >= 0 && h->wide <= STATE_WIDE && h->high >= 0 && h->high <= STATE_HIGH ?
        STATE_GOOD : STATE_BROKEN;
}

/* Everything that can be wrong, before anything of the game is touched */
static const char *check_file(size_t size)
{
    Head *h = (Head *)(void *)bytes;
    size_t a = sizeof *h;
    const u8 *low = stack + 4096, *top = stack + STACK_SIZE;
    u32 sum;
    int i;

    switch (size < sizeof *h ? STATE_BROKEN : head_is(h, size)) {
    case STATE_BROKEN: return "This state is damaged";
    case STATE_OTHER: return h->version == VERSION && h->build == this_build() ? "This state is from another disc" :
        "This state is from another version of the program";
    }
    sum = h->sum;
    h->sum = 0;
    if (SDL_crc32(0, bytes, size) != sum)
        return "This state is damaged";
    for (i = -1; i < PIECES; i++) {
        Piece p;
        if (size - a < sizeof p)
            return "This state is damaged";
        memcpy(&p, bytes + a, sizeof p);
        a += sizeof p;
        if (SDL_strncmp(p.name, i < 0 ? "stack" : pieces[i].name, sizeof p.name) || p.size > size - a)
            return "This state is damaged";
        if (i < 0 && (h->sp & 7 || h->sp < (u64)(uintptr_t)low || h->sp >= (u64)(uintptr_t)top || p.size != (u64)(uintptr_t)top - h->sp))
            return "This state is damaged";
        a += p.size;
    }
    return a == size ? NULL : "This state is damaged";
}

static int load(int n)
{
    const u64 from = SDL_GetTicksNS();
    const char *wrong;
    char path[2100];
    SDL_PathInfo info;
    size_t size = 0;
    int i;

    path_of(path, sizeof path, n);
    if (!SDL_GetPathInfo(path, &info))
        wrong = "This slot is empty";
    else if (info.size > MOST || !(bytes = SDL_LoadFile(path, &size)))
        wrong = "This state is damaged";
    else
        wrong = check_file(size);
    if (wrong) {
        SDL_strlcpy(said, wrong, sizeof said);
        log_line("state %d: %s", n + 1, wrong);
        SDL_free(bytes);
        bytes = NULL;
        state_look();
        return 1;
    }
    movie_forget();                                         /* its threads and files */
    game_sp = (void *)(uintptr_t)((Head *)(void *)bytes)->sp;
    loads = 1;
    failed = 0;
    at_byte = sizeof(Head);
    for (i = -1; i < PIECES && !failed; i++) {
        Piece p;
        memcpy(&p, bytes + at_byte, sizeof p);
        at_byte += sizeof p;
        end = at_byte + p.size;
        if (i < 0)
            state_keep(game_sp, p.size);
        else
            pieces[i].keep();
        if (at_byte != end)
            fail("The state can't be loaded (%s)", p.name);    /* never: the same program wrote as much */
    }
    loads = 0;
    SDL_free(bytes);
    bytes = NULL;
    said[0] = 0;
    log_line("state %d: loaded, %s, frame %d, %d KB, %d ms", n + 1, place_name(), frame_number(), (int)(size >> 10), (int)((SDL_GetTicksNS() - from) / 1000000));
    return 0;
}

/* ---- the slots ---- */

static StateSlot slots[STATE_SLOTS];

const StateSlot *state_slot(int n) { return &slots[n]; }

void state_look(void)
{
    static Head h;
    int n;

    for (n = 0; n < STATE_SLOTS; n++) {
        StateSlot *s = &slots[n];
        char path[2100];
        SDL_PathInfo info;
        SDL_IOStream *f;
        SDL_DateTime d;
        path_of(path, sizeof path, n);
        SDL_zerop(s);
        if (!SDL_GetPathInfo(path, &info) || info.type != SDL_PATHTYPE_FILE)
            continue;
        SDL_zero(h);
        f = SDL_IOFromFile(path, "rb");
        s->is = f && SDL_ReadIO(f, &h, sizeof h) >= 40 ? head_is(&h, (size_t)info.size) : STATE_BROKEN;
        if (f)
            SDL_CloseIO(f);
        if (s->is != STATE_GOOD)
            continue;
        SDL_strlcpy(s->where, h.where, sizeof s->where);
        if (SDL_TimeToDateTime(h.time, &d, true))
            SDL_snprintf(s->when, sizeof s->when, "%04d-%02d-%02d %02d:%02d", d.year, d.month, d.day, d.hour, d.minute);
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

static int do_it(void)
{
    wanted = 0;
    return wanted_save ? save(wanted_slot) : load(wanted_slot);
}

#else       /* no states here */

static jmp_buf out;

int state_run(void (*game)(void))
{
    const int why = setjmp(out);

    if (why)
        return why;
    game();
    return LEFT_QUIT;
}

void state_leave(int why)
{
    why_left = why;
    longjmp(out, why_left);
}

int state_point(void) { return again; }
void *state_memory(size_t size) { (void)size; return NULL; }
int states_work(void) { return 0; }
int state_loads(void) { return 0; }
void state_keep(void *what, size_t size) { (void)what; (void)size; }
void state_look(void) { }
void state_ask(int save, int n) { (void)save; (void)n; }
const StateSlot *state_slot(int n) { static const StateSlot none; (void)n; return &none; }

#endif
