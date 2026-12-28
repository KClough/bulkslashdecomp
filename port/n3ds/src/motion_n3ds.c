/* In place of src/motion.c: 30 pictures a second, as the game makes them, so nothing is looked for between two frames.
 * A quad's `thing` is only what translate.py's note says of it (its kind). And where the ground and the sky are. */
#include <math.h>
#include "port.h"
#include "main.h"
#include "../gen/addresses.h"
#include "../gen/stages.h"
#include "motion_n3ds.h"
#include "state.h"

#define COMMANDS (r32u(A_CommandBuf) | 0x20000000u)
#define COMMAND_NEXT (SGL + 72)
enum { MOST_COMMANDS = 0x4000, NOTE = 0x8000 };

static u16 note, command_notes[MOST_COMMANDS];      /* NOTE and a kind, or 0 */
static u32 noted;
View3 view_now;

int spark_kind(int kind, int which)
{
    enum { MISSILE_TRAIL = 0, LOCK_ON = 1, SWORD_TRAIL = 2, TARGET_ARROW = 3 };

    if (which == MISSILE_TRAIL || which == SWORD_TRAIL)
        return kind;
    return (kind & ~SHINES) | DULL | (which == LOCK_ON || which == TARGET_ARROW ? A_MARK : 0);
}

int object_kind(int kind, int model) { (void)model; return kind; }

void drawn_by(int site, int kind, int which, int age)
{
    (void)site; (void)which; (void)age;
    note = (u16)(NOTE | kind);
}

void tree_by(int site, int kind, int which, int age) { (void)site; (void)kind; (void)which; (void)age; }

u32 draw_sprite_by(int site, int kind, int which, int age, u32 routine, u32 place, u32 attributes, u32 angle)
{
    const int extra = wide_only;            /* the library's count is for what the Saturn shows */
    const u32 used = r32u(SGL + 116), models = r16u(SGL + 170);
    u32 from, to, result;

    if (extra) {
        sgl_drain();
        w32u(SGL + 116, 0);
    }
    from = ((r32u(COMMAND_NEXT) | 0x20000000u) - COMMANDS) / 4;
    result = library(routine, 3, place, attributes, angle);
    to = ((r32u(COMMAND_NEXT) | 0x20000000u) - COMMANDS) / 4;
    drawn_by(site, kind, which, age);
    if (to > from && from < MOST_COMMANDS)
        command_notes[from] = note, noted = SDL_max(noted, from + 1);
    note = 0;
    if (extra) {
        sgl_drain();
        w32u(SGL + 116, used);
        w16u(SGL + 170, models);
    }
    return result;
}

void motion_commands(void) { memset(command_notes, 0, noted * sizeof *command_notes), noted = 0; }

int moving_model(u32 shape, const float place[3][4], float distance, float middle_x, float middle_y)
{
    const int kind = note ? note & ~NOTE : -1;

    (void)shape; (void)place; (void)distance; (void)middle_x; (void)middle_y;
    note = 0;
    return kind;
}

int thing_kind(int thing) { return thing < 0 ? 0 : thing; }

int moving_sprite(u32 command, const float at[4], u16 *kind)
{
    const u32 which = (command - COMMANDS) / 4;

    (void)at;
    *kind = FLAT;
    if (which >= MOST_COMMANDS || !command_notes[which])
        return -1;
    *kind = command_notes[which] & (NOTE - 1);
    return *kind;
}

void motion_find(void)
{
    int i, j;

    view_now.in_stage = stage_number >= 0;
    for (i = 0; view_now.in_stage && i < 3; i++)
        for (j = 0; j < 4; j++)
            view_now.at[i][j] = (float)r32s(stage_place(VIEW_MATRIX) + (u32)(j * 12 + i * 4)) / 65536.0f;
}

void motion_next(void) { note = 0; }
void motion_forget(void) { note = 0; motion_commands(); view_now.in_stage = 0; }
void motion_state(void) { KEEP(note), KEEP(command_notes), KEEP(noted), KEEP(view_now); }
int motion_cut(void) { return 0; }

/* A place as the camera sees it: right, up, forward */
void direction_of(float x, float y, float z, float to[3])
{
    float d[3], far;
    int i;

    to[0] = to[1] = to[2] = 0;
    if (!view_now.in_stage)
        return;
    for (i = 0; i < 3; i++)
        d[i] = view_now.at[i][0] * x + view_now.at[i][1] * y + view_now.at[i][2] * z + view_now.at[i][3];
    far = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + 64 * 64);
    to[0] = d[0] / far;
    to[1] = -d[1] / far;
    to[2] = d[2] / far;
}

float distance_of(float x, float y, float z)
{
    float far = 0;
    int i;

    if (!view_now.in_stage)
        return 0;
    for (i = 0; i < 3; i++) {
        const float d = view_now.at[i][0] * x + view_now.at[i][1] * y + view_now.at[i][2] * z + view_now.at[i][3];
        far += d * d;
    }
    return sqrtf(far);
}

/* ---- VDP2's turning screens ---- */

static float number(u32 a, int bits) { return (float)((s32)(r32u(a) << (32 - bits)) >> (32 - bits) >> 6) / 1024.0f; }
static float whole(u32 a) { return (float)((s32)((u32)r16u(a) << 18) >> 18); }

void read_turning(Turning *t, u32 a)
{
    static const u8 bits[] = { 29, 29, 29, 19, 19, 19, 19, 20, 20, 20, 20, 20, 20 };
    static const u8 places[] = { 52, 54, 56, 60, 62, 64 };
    int i;

    for (i = 0; i < 13; i++)
        t->at[i] = number(a + (u32)i * 4, bits[i]);
    for (i = 0; i < 6; i++)
        t->at[13 + i] = whole(a + places[i]);
    t->at[19] = number(a + 68, 30);
    t->at[20] = number(a + 72, 30);
    t->at[21] = number(a + 76, 24);
    t->at[22] = number(a + 80, 24);
    t->at[23] = (float)(r32u(a + 84) >> 6) / 1024.0f;
    t->at[24] = number(a + 88, 26);
    t->at[25] = number(a + 92, 26);
    t->at[26] = t->at[27] = 0;
}

/* The table in video memory */
u32 turning_table(int which)
{
    return 0x05E00000u + ((((r16u(0x05F800BCu) & 7u) << 16 | r16u(0x05F800BEu)) << 1) & 0x7FF00u) + (u32)which * 128;
}

/* Where the sky's picture is: which of its dots is at the top left of the 320 by 224. 0: there is no such sky */
int sky_place(float *x, float *y)
{
    Turning t;

    if (stage_number < 0)
        return 0;
    read_turning(&t, turning_table(1));
    if (t.at[7] != 1 || t.at[8] != 0 || t.at[10] != 0 || t.at[11] != 1 || t.at[19] != -t.at[13] || t.at[20] != -t.at[14])
        return 0;
    *x = -floorf((float)r32s(stage_place(SKY_X)) / 65536);
    *y = -floorf((float)r32s(stage_place(SKY_Y)) / 65536);
    return 1;
}
