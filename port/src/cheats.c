/* Cheats: after each frame of a stage some of the game's own variables are set. The game's demos stay as they are. */
#include "main.h"
#include "game.h"
#include "../gen/main.h"
#include "state.h"
#include "../gen/addresses.h"

enum { WEAPON_WANTED = 0x98, WEAPON = 0x9A, WEAPON_ENERGY = 0xA0, DESTROYED = 0xF2, FULL = 0x1000, FULL_WEAPON = 1920 };
enum { SHOTS = 48, SHOT = 176, FLAGS = 0, KIND = 8, DAMAGE = 0x5A, STRONGER = 4, MOST = 0x2000 };

static s32 time_before;
static struct { int kind, damage; } made[SHOTS];        /* what was made of each shot */

void cheats_forget(void)
{
    time_before = 0;
    SDL_zeroa(made);
}

void cheats_state(void) { KEEP(time_before), KEEP(made); }

static void strong_shots(void)
{
    int i;

    for (i = 0; i < SHOTS; i++) {
        const u32 s = stage_place(PLAYER_SHOTS) + (u32)i * SHOT;
        const int damage = r16s(s + DAMAGE), kind = r16u(s + KIND);
        if (!(r16u(s + FLAGS) & 1))
            made[i].damage = 0;
        else if (damage > 0 && !(made[i].damage == damage && made[i].kind == kind)) {
            made[i].kind = kind;
            made[i].damage = SDL_min(damage * STRONGER, MOST);
            w16s(s + DAMAGE, made[i].damage);
        }
    }
}

/* The game's menu has stages 1 to 3 first, then 4 to 6, then 7. With "All stages" left and right go on into the other groups:
 * the menu closes and comes again with that group */
enum { SELECT_RESULT = 0x0603C564, ANOTHER_GROUP = 2, STAGES = 7 };

static int left_in(int group)
{
    int i;

    for (i = group * 3; i < STAGES && i < group * 3 + 3; i++)
        if (!r8u(A_stage_cleared + (u32)i))
            return 1;
    return 0;
}

/* Which group the menu shows. Without the cheat it is always the game's own: how many are cleared / 3 */
int stage_group(void)
{
    const int now = SDL_clamp(r16s(A_stage), 0, STAGES - 1) / 3, next = SDL_min(r16u(A_stages_cleared) / 3, 2);
    int i;

    if (left_in(now))
        return now;
    if (left_in(next))
        return next;
    for (i = 0; i < 2 && !left_in(i); i++)
        ;
    return i;
}

/* way: 1 or -1. 1: the next stage is in another group, and the menu goes there */
int other_group(int way)
{
    const int stage = r16s(A_stage);
    int to = stage;

    if (!settings.all_stages)
        return 0;
    if (r16s(SELECT_RESULT) == ANOTHER_GROUP)
        return 1;
    do
        to = (to + way + STAGES) % STAGES;
    while (to != stage && r8u(A_stage_cleared + (u32)to));
    if (to / 3 == stage / 3)
        return 0;
    w16s(A_stage, to);
    w16s(SELECT_RESULT, ANOTHER_GROUP);
    effect_asked(0, 0);
    main_sound_play(0);
    return 1;
}

/* The menu closed. 1: only to come again */
int menu_again(void)
{
    if (r16s(SELECT_RESULT) != ANOTHER_GROUP)
        return 0;
    w16s(SELECT_RESULT, -1);
    return 1;
}

void cheats_frame(void)
{
    u32 player;

    if (stage_number < 0 || r16u(A_demo)) {
        cheats_forget();
        return;
    }
    player = stage_place(PLAYER);
    if (settings.energy_stays && r16s(A_player_energy) > 0 && !r16s(player + DESTROYED))
        w16s(A_player_energy, FULL);
    if (settings.time_stays && time_before > 0 && r32s(A_time_left) == time_before - 1)
        w32s(A_time_left, time_before);
    time_before = r32s(A_time_left);
    if (!r16s(player + DESTROYED)) {
        if (settings.weapon && r16s(player + WEAPON) != settings.weapon && !r16s(player + WEAPON_WANTED))
            w16s(player + WEAPON_WANTED, settings.weapon + 1);
        if ((settings.weapon || settings.weapon_stays) && r16s(player + WEAPON) > 0 && r16s(player + WEAPON_ENERGY) > 0)
            w16s(player + WEAPON_ENERGY, FULL_WEAPON);
    }
    if (settings.strong_shots)
        strong_shots();
    else
        SDL_zeroa(made);
}
