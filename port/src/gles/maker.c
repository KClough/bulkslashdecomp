/* On a handheld the frames have no time to make the sound effects. A process of its own does it, on another core and with a
 * copy of the memory, and only what it makes is shared. Until it is done the game's two channels are heard */
#include <signal.h>
#include <sys/mman.h>
#include <sys/prctl.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>
#include "../main.h"
#include "../scsp.h"
#include "maker.h"

typedef struct {
    int done, counts[EFFECTS];
    u32 sum;
    s16 samples[EFFECTS][SECONDS * SCSP_RATE * 2];
} Shared;
static Shared *shared;
static pid_t maker;
static Uint64 maker_from;

s16 *maker_room(int id) { return shared ? shared->samples[id] : NULL; }

void maker_end(void)
{
    if (maker > 0) {
        kill(maker, SIGKILL);
        waitpid(maker, NULL, 0);
    }
    maker = 0;
}

static void forget_shared(void)
{
    if (shared)
        munmap(shared, sizeof *shared);
    shared = NULL;
}

int maker_start(u32 (*work)(void), const Sample *made)
{
    const pid_t game = getpid();
    int i;

    maker_end();
    forget_shared();
    shared = mmap(NULL, sizeof *shared, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
    if (shared == MAP_FAILED) {
        shared = NULL;
        return 0;
    }
    maker_from = SDL_GetTicks();
    maker = fork();
    if (maker < 0) {
        maker = 0;
        forget_shared();
        return 0;
    }
    if (maker)
        return 1;
    prctl(PR_SET_PDEATHSIG, SIGKILL);
    if (getppid() != game)
        _exit(1);
    setpriority(PRIO_PROCESS, 0, 5);
    shared->sum = work();
    for (i = 0; i < EFFECTS; i++)
        shared->counts[i] = made[i].count;
    __atomic_store_n(&shared->done, 1, __ATOMIC_RELEASE);
    _exit(0);
}

int maker_done(Sample *to, u32 *sum)
{
    int i;

    if (!maker || !waitpid(maker, NULL, WNOHANG))
        return 0;
    maker = 0;
    if (!__atomic_load_n(&shared->done, __ATOMIC_ACQUIRE)) {
        log_line("the effects could not be made: two at a time");
        return 0;
    }
    for (i = 0; i < EFFECTS; i++)
        to[i] = (Sample){ shared->samples[i], shared->counts[i], 1 };
    *sum = shared->sum;
    log_line("effects made in %d ms", (int)(SDL_GetTicks() - maker_from));
    return 1;
}
