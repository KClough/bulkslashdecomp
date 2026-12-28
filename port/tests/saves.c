/* After a save state an older memory must not take from the save what was won since: cc -I../src saves.c -lSDL3 */
#include "../src/backup.c"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

u8 *memory;
static int loading;
const char *save_folder(void) { return "./"; }
int state_loads(void) { return loading; }

enum { NAME = 0x06001000, FROM = 0x06002000, TO = 0x06003000 };

static void score(u32 save, int n, u32 points, int stage) { w32u(save + (u32)n * 12, points); w8u(save + (u32)n * 12 + 4, (u32)stage); }
static u32 points(u32 save, int n) { return r32u(save + (u32)n * 12); }

int main(void)
{
    int i;

    memory = calloc(1, MEMORY_SIZE);
    memcpy(at(NAME), "SAVETEST", 9);
    w32u(NAME + 28, 176);
    SDL_RemovePath("./SAVETEST.bup");
    /* what was reached */
    for (i = 0; i < 10; i++)
        score(FROM, i, 100000 - (u32)i * 10000, i);
    score(FROM, 0, 500000, 6);                      /* a new best one */
    w8u(FROM + WON + 1, 1), w8u(FROM + WON + 3, 1), w8u(FROM + WON_COUNT, 2);
    w16u(FROM + KNOWN + 2, 3000);
    w8u(FROM + PICTURES + 5, 0x81);
    w8u(FROM + 170, 1);
    assert(backup_call(WRITE, 0, NAME, FROM, 0) == 0);
    /* the older memory, played on with another navigator */
    zero(FROM, 176);
    for (i = 0; i < 10; i++)
        score(FROM, i, 100000 - (u32)i * 10000, i);
    score(FROM, 4, 65000, 3);
    w8u(FROM + WON + 2, 1), w8u(FROM + WON_COUNT, 1);
    w16u(FROM + KNOWN + 2, 1000), w16u(FROM + KNOWN + 4, 700);
    w8u(FROM + PICTURES + 5, 0x02);
    w8u(FROM + 170, 2);
    loading = 1;
    backup_state();
    loading = 0;
    assert(backup_call(WRITE, 0, NAME, FROM, 0) == 0);
    assert(backup_call(VERIFY, 0, NAME, FROM, 0) == 0);            /* the game looks at once */
    assert(backup_call(READ, 0, NAME, TO, 0) == 0);
    for (i = 0; i < 10; i++)
        printf("%u ", (unsigned)points(TO, i));
    printf("| won %d %d %d of %d, known %d %d, pictures %02X, option %d\n", r8u(TO + WON + 1), r8u(TO + WON + 2), r8u(TO + WON + 3), r8u(TO + WON_COUNT),
           r16u(TO + KNOWN + 2), r16u(TO + KNOWN + 4), r8u(TO + PICTURES + 5), r8u(TO + 170));
    assert(points(TO, 0) == 500000 && points(TO, 1) == 100000 && points(TO, 9) == 30000 - 0u + 0u * 1);
    assert(r8u(TO + WON + 1) && r8u(TO + WON + 2) && r8u(TO + WON + 3) && r8u(TO + WON_COUNT) == 3);
    assert(r16u(TO + KNOWN + 2) == 3000 && r16u(TO + KNOWN + 4) == 700 && r8u(TO + PICTURES + 5) == 0x83 && r8u(TO + 170) == 2);
    /* once the game has read it, what it writes is what is kept: a player may want to begin anew */
    assert(old_memory == 1 && backup_call(READ, 0, NAME, LOAD_GAMES, 0) == 0 && old_memory == 0);
    zero(FROM, 176);
    assert(backup_call(WRITE, 0, NAME, FROM, 0) == 0 && backup_call(READ, 0, NAME, TO, 0) == 0 && points(TO, 0) == 0);
    SDL_RemovePath("./SAVETEST.bup");
    printf("right\n");
    return 0;
}
