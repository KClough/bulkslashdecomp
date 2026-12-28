/* Save states.
 *
 * The game is C that calls itself deeper and deeper and never comes back: where it is, is on its stack. So the game runs on
 * a stack of its own, at a fixed place, and is left like a coroutine for all that has to do with the system: state_host().
 * Then nobody is on that stack, and it is copied like any other memory. What on it points into the program is moved if the
 * program is somewhere else now. That only holds for the very same program, which is checked.
 *
 * A file: Head, the small picture, then pieces, each a name, a size and so many bytes: first the stack, then what each source
 * file keeps. All of it is checked before anything is changed. */
#ifndef _GNU_SOURCE
#define _GNU_SOURCE                     /* dl_iterate_phdr */
#endif
#include <setjmp.h>
#include <stdlib.h>
#include "main.h"
#include "state.h"
#include "english.h"

static jmp_buf out;
static int why_left;
static int in_game;                     /* the game is on its own stack now, and not left */

#if STATES
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <link.h>
#include <sys/mman.h>
#ifndef MAP_FIXED_NOREPLACE
#define MAP_FIXED_NOREPLACE 0x100000
#endif
#endif

#define STACK_AT 0x1000000000ull        /* 64 GB: far from the program and from what the system puts anywhere */
#define MEMORY_AT 0x1100000000ull
enum { STACK_SIZE = 16 << 20, VERSION = 2, MOST = 64 << 20 };

/* ---- two stacks ---- */

/* Keeps what a call must keep, and where that is in *was; goes on where `to` was kept */
void state_switch(void **was, void *to);
void state_first(void);
#if defined __aarch64__
__asm__(".text\n.balign 16\n.global state_switch\n.hidden state_switch\n.type state_switch, %function\nstate_switch:\n"
        "sub sp, sp, #160\nstp x19, x20, [sp]\nstp x21, x22, [sp, #16]\nstp x23, x24, [sp, #32]\nstp x25, x26, [sp, #48]\n"
        "stp x27, x28, [sp, #64]\nstp x29, x30, [sp, #80]\nstp d8, d9, [sp, #96]\nstp d10, d11, [sp, #112]\n"
        "stp d12, d13, [sp, #128]\nstp d14, d15, [sp, #144]\nmov x9, sp\nstr x9, [x0]\nmov sp, x1\n"
        "ldp x19, x20, [sp]\nldp x21, x22, [sp, #16]\nldp x23, x24, [sp, #32]\nldp x25, x26, [sp, #48]\n"
        "ldp x27, x28, [sp, #64]\nldp x29, x30, [sp, #80]\nldp d8, d9, [sp, #96]\nldp d10, d11, [sp, #112]\n"
        "ldp d12, d13, [sp, #128]\nldp d14, d15, [sp, #144]\nadd sp, sp, #160\nret\n.size state_switch, .-state_switch\n");
enum { KEPT = 160, BACK = 88 };
#elif defined _WIN32
/* Windows keeps in the thread's block where its stack is: gs:8 the end, gs:16 how far it is there, gs:0x1478 the beginning */
__asm__(".text\n.balign 16\n.globl state_switch\nstate_switch:\n"
        "pushq %rbp\npushq %rbx\npushq %rdi\npushq %rsi\npushq %r12\npushq %r13\npushq %r14\npushq %r15\n"
        "pushq %gs:8\npushq %gs:16\npushq %gs:0x1478\nsubq $160, %rsp\n"
        "movups %xmm6, (%rsp)\nmovups %xmm7, 16(%rsp)\nmovups %xmm8, 32(%rsp)\nmovups %xmm9, 48(%rsp)\nmovups %xmm10, 64(%rsp)\n"
        "movups %xmm11, 80(%rsp)\nmovups %xmm12, 96(%rsp)\nmovups %xmm13, 112(%rsp)\nmovups %xmm14, 128(%rsp)\nmovups %xmm15, 144(%rsp)\n"
        "movq %rsp, (%rcx)\nmovq %rdx, %rsp\n"
        "movups (%rsp), %xmm6\nmovups 16(%rsp), %xmm7\nmovups 32(%rsp), %xmm8\nmovups 48(%rsp), %xmm9\nmovups 64(%rsp), %xmm10\n"
        "movups 80(%rsp), %xmm11\nmovups 96(%rsp), %xmm12\nmovups 112(%rsp), %xmm13\nmovups 128(%rsp), %xmm14\nmovups 144(%rsp), %xmm15\n"
        "addq $160, %rsp\npopq %gs:0x1478\npopq %gs:16\npopq %gs:8\n"
        "popq %r15\npopq %r14\npopq %r13\npopq %r12\npopq %rsi\npopq %rdi\npopq %rbx\npopq %rbp\nretq\n");
enum { KEPT = 296, BACK = 248, BLOCK = 160 };       /* above the way back: 32 bytes that belong to the routine called, and 8 */
#else
__asm__(".text\n.balign 16\n.global state_switch\n.hidden state_switch\n.type state_switch, @function\nstate_switch:\n"
        "pushq %rbp\npushq %rbx\npushq %r12\npushq %r13\npushq %r14\npushq %r15\nmovq %rsp, (%rdi)\nmovq %rsi, %rsp\n"
        "popq %r15\npopq %r14\npopq %r13\npopq %r12\npopq %rbx\npopq %rbp\nretq\n.size state_switch, .-state_switch\n");
enum { KEPT = 64, BACK = 48 };          /* 8 more: at the start of a routine the stack is 8 off from 16 */
#endif

static u8 *stack;
static void *game_sp, *main_sp;         /* where the one that waits was left */
static void (*game_starts)(void);
static void (*host_work)(int);
static int host_number;
static int works, wanted, wanted_slot, wanted_save;
static char said[80];

const char *state_said(void) { return said; }
int states_work(void) { return works; }

/* NULL: something else is there */
static void *memory_at(u64 where, size_t size)
{
#ifdef _WIN32
    return VirtualAlloc((void *)(uintptr_t)where, size, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
#else
    void *p = mmap((void *)(uintptr_t)where, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | MAP_FIXED_NOREPLACE, -1, 0);

    if (p == MAP_FAILED)
        return NULL;
    if (p == (void *)(uintptr_t)where)
        return p;
    munmap(p, size);                                        /* an old kernel took the place for a hint */
    return NULL;
#endif
}

void *state_memory(size_t size)
{
    void *p;

    if (!stack)
        stack = memory_at(STACK_AT, STACK_SIZE);
    p = stack ? memory_at(MEMORY_AT, size) : NULL;
    works = p != NULL;
    if (!works)
        log_line("no save states: their place in memory is taken");
    return p;
}

void state_first(void)
{
    game_starts();
    state_leave(LEFT_QUIT);
}

/* The game goes on until it wants something of the system, again and again */
static void run_on_own_stack(void (*game)(void))
{
    u8 *top = stack + STACK_SIZE - KEPT;

    game_starts = game;
    memset(top, 0, KEPT);
    *(u64 *)(void *)(top + BACK) = (u64)(uintptr_t)state_first;
#ifdef _WIN32
    *(u64 *)(void *)(top + BLOCK) = *(u64 *)(void *)(top + BLOCK + 8) = (u64)(uintptr_t)stack;
    *(u64 *)(void *)(top + BLOCK + 16) = (u64)(uintptr_t)(stack + STACK_SIZE);
#endif
    game_sp = top;
    for (;;) {
        in_game = 1;
        state_switch(&main_sp, game_sp);
        in_game = 0;
        if (why_left)
            return;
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

static int do_it(void);

int state_point(void) { return wanted && works ? do_it() : 0; }
#endif

int state_run(void (*game)(void))
{
    why_left = 0;
    in_game = 0;
    if (setjmp(out))
        return why_left;
#if STATES
    if (works) {
        run_on_own_stack(game);
        return why_left;
    }
#endif
    game();
    return LEFT_QUIT;
}

void state_leave(int why)
{
    why_left = why;
#if STATES
    if (in_game)
        state_switch(&game_sp, main_sp);
#endif
    longjmp(out, 1);
}

#if STATES
/* ---- pieces ---- */

typedef struct {
    char magic[8];
    u32 version, head;                  /* head: the size of this and the picture */
    u64 build, disc;
    u32 sum, size;                      /* of all that follows this struct */
    u64 sp, program;                    /* program: where it was */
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

/* Where the program is, and a sum of it: any change of it moves something the stack points to */
static u64 program_from, program_to, program_sum;

#ifdef _WIN32
static void look_at_program(void)
{
    static WCHAR path[32768];           /* the file: in memory Windows has changed the addresses in it */
    const HMODULE here = GetModuleHandleW(NULL);
    const IMAGE_NT_HEADERS *head = (const void *)((const u8 *)here + ((const IMAGE_DOS_HEADER *)here)->e_lfanew);
    HANDLE f = INVALID_HANDLE_VALUE;
    DWORD size, got = 0;
    u8 *all = NULL;

    program_from = (u64)(uintptr_t)here;
    program_to = program_from + head->OptionalHeader.SizeOfImage;
    if (GetModuleFileNameW(NULL, path, SDL_arraysize(path)))
        f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE, NULL, OPEN_EXISTING, 0, NULL);
    size = f == INVALID_HANDLE_VALUE ? 0 : GetFileSize(f, NULL);
    if (size && size != INVALID_FILE_SIZE)
        all = malloc(size);
    if (all && ReadFile(f, all, size, &got, NULL) && got == size)
        program_sum = sum64(sizeof(Head), all, size);
    free(all);
    if (f != INVALID_HANDLE_VALUE)
        CloseHandle(f);
}
#else
/* The parts of it that nobody writes to are the same in each process */
static int look_at_part(struct dl_phdr_info *info, size_t size, void *data)
{
    const u64 me = (u64)(uintptr_t)state_first;
    u64 from = ~0ull, to = 0;
    int i;

    (void)size, (void)data;
    for (i = 0; i < info->dlpi_phnum; i++)
        if (info->dlpi_phdr[i].p_type == PT_LOAD) {
            from = SDL_min(from, info->dlpi_addr + info->dlpi_phdr[i].p_vaddr);
            to = SDL_max(to, info->dlpi_addr + info->dlpi_phdr[i].p_vaddr + info->dlpi_phdr[i].p_memsz);
        }
    if (me < from || me >= to)
        return 0;
    program_from = from;
    program_to = to;
    program_sum = sum64(sizeof(Head), &(u64) { to - from }, 8);
    for (i = 0; i < info->dlpi_phnum; i++)
        if (info->dlpi_phdr[i].p_type == PT_LOAD && !(info->dlpi_phdr[i].p_flags & PF_W))
            program_sum = sum64(program_sum, (const void *)(uintptr_t)(info->dlpi_addr + info->dlpi_phdr[i].p_vaddr), info->dlpi_phdr[i].p_filesz);
    return 1;
}

static void look_at_program(void) { dl_iterate_phdr(look_at_part, NULL); }
#endif

static u64 this_build(void)
{
    if (!program_from)
        look_at_program();
    return program_sum;
}

/* What on the stack points into the program, when it was at `was`: 8 bytes that by chance look so don't occur, as the
 * system puts the program where no number of the game is that high */
static void move_stack(u64 was)
{
    u64 *p;

    if (was != program_from)
        for (p = game_sp; (u8 *)p < stack + STACK_SIZE; p++)
            if (*p >= was && *p <= was + (program_to - program_from))
                *p += program_from - was;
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

#if defined PILOT && !defined _WIN32
/* Tests: what on the stack looks like an address that means nothing in another process, and what elsewhere like one of the program */
static void look_at_stack(void)
{
    const u64 *p;
    char line[512];
    FILE *f = fopen("/proc/self/maps", "r");
    unsigned long long from, to;

    while (f && fgets(line, sizeof line, f))
        if (sscanf(line, "%llx-%llx", &from, &to) == 2 && from != STACK_AT && from != MEMORY_AT && !(from >= program_from && from < program_to))
            for (p = game_sp; (const u8 *)p < stack + STACK_SIZE; p++)
                if (*p >= from && *p < to)
                    printf("stack: %llx at -%d is in %s", (unsigned long long)*p, (int)(stack + STACK_SIZE - (const u8 *)p), line);
    if (f)
        fclose(f);
}

static void look_at_piece(const char *name, size_t from)
{
    size_t i;
    u64 v;

    for (i = from; i + 8 <= at_byte; i += 4) {
        memcpy(&v, bytes + i, 8);
        if (v >= program_from && v < program_to)
            printf("piece %.8s: %llx at %d is in the program\n", name, (unsigned long long)v, (int)(i - from));
    }
}
#else
#define look_at_stack() (void)0
#define look_at_piece(name, from) (void)0
#endif

static int save(int n)
{
    const u64 from = SDL_GetTicksNS();
    const char *wrong;
    static Head h;
    SDL_Time time = 0;
    int i;

    SDL_zero(h);
    memcpy(h.magic, magic, sizeof magic);
    h.version = VERSION;
    h.head = sizeof h;
    h.build = this_build();
    h.disc = this_disc();
    h.sp = (u64)(uintptr_t)game_sp;
    h.program = program_from;
    look_at_stack();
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
        else {
            pieces[i].keep();
            look_at_piece(p.name, start);
        }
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
    move_stack(((Head *)(void *)bytes)->program);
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

void state_host(void (*work)(int), int number) { work(number); }
int state_point(void) { return 0; }
void *state_memory(size_t size) { (void)size; return NULL; }
int states_work(void) { return 0; }
int state_loads(void) { return 0; }
void state_keep(void *what, size_t size) { (void)what; (void)size; }
void state_look(void) { }
void state_ask(int save, int n) { (void)save; (void)n; }
const char *state_said(void) { return ""; }
const StateSlot *state_slot(int n) { static const StateSlot none; (void)n; return &none; }

#endif
