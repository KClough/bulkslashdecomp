/* src/scsp.c for the 3DS: the same sound chip in integers, and in blocks of up to 32 samples: first the 68000 for a
 * block, then each voice, then the effect processor. What the driver writes is heard up to 0.7 ms sooner or later.
 * Not here, as Bulk Slash doesn't use it: voices that modulate each other. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "m68k.h"
#include "scsp.h"
#include "dsp.h"
#include "state.h"

#ifndef BLOCK_SIZE               /* both 1: as exact as src/scsp.c, for tests */
#define BLOCK_SIZE 32
#define PART_SIZE 16
#endif
enum { VOICES = 32, CYCLES = 256 /* of the 68000 for each sample: 11.2896 MHz */, BLOCK = BLOCK_SIZE, TEMP = 512, PART = PART_SIZE /* the envelopes' steps */ };
enum { ATTACK, DECAY_1, DECAY_2, RELEASE };
enum { INT_DMA = 1 << 4, INT_CPU = 1 << 5, INT_TIMER = 1 << 6, INT_SAMPLE = 1 << 10 };
#define ONE (1 << 20)

typedef struct {
    int on, stage, backwards;
    u32 place;                      /* samples from the start, 20.12 */
    s32 level;                      /* attenuation: 0 to 1023, 3/32 dB each, 10.20 */
    u32 wave;                       /* of the slow oscillator, 0 to 1 in 32 bits */
    u32 wave_noise;
} Voice;

/* A step of the effect processor's program, taken apart once */
enum { WRITES_IN = 1, X_IN = 2, B_ACC = 4, B_TEMP = 8, B_NEGATIVE = 16, Y_KEEPS = 32, SHIFTS = 64, WRITES_TEMP = 128, KEEPS_FRACTION = 256,
       READS = 512, WRITES = 1024, KEEPS_ADDRESS = 2048, PUTS_OUT = 4096, MULTIPLIES = 8192, IS_WRITTEN = 16384 };
typedef struct {
    const s32 *input;
    const s32 *factor;
    const u16 *address;
    u16 flags;
    u8 from_temp, to_temp, to_mem, y, shift, out, how;      /* how: 1: + 1, 2: + the address register, 4: no ring, 8: not packed */
} Step;

static struct {
    M68k m68k;
    int cpu_on;
    u16 regs[0xF00 / 2];
    Voice voices[VOICES];
    u32 timers[3];                  /* 8.8 */
    u32 noise;
    struct {
        s32 temp[TEMP + 128], *now, factors[64], mems[32], mixs[16], exts[2], nothing;
        s16 efreg[16];
        u32 dec;
        int count, changed;
        Step steps[128];
    } dsp;
} chip = { .noise = 1 };

static u16 gain[1024];              /* by attenuation: 1 is 32768 */
static int asked_level;             /* what m68k_interrupt() found */

#define REG(a) chip.regs[(a) >> 1]
#define VOICE(n, a) chip.regs[(n) * 16 + ((a) >> 1)]
#define RAM(a) (at(SOUND_RAM) + ((a) & 0x7FFFF))


/* ---- the effect processor ---- */

static void dsp_decode(void)
{
    int i, steps, acc_used = 0, k = 0;

    chip.dsp.changed = 0;
    for (i = 0; i < 64; i++)
        chip.dsp.factors[i] = (s32)((u32)(REG(0x700 + i * 2) >> 3) << 19);
    for (steps = 128; steps > 0; steps--)
        if (REG(0x7F8 + steps * 8) | REG(0x7FA + steps * 8) | REG(0x7FC + steps * 8) | REG(0x7FE + steps * 8))
            break;
    chip.dsp.count = steps;
    for (i = steps - 1; i >= 0; i--) {          /* backwards: is what a step multiplies used by the one after it? */
        const u32 w0 = REG(0x800 + i * 8), w1 = REG(0x802 + i * 8), w2 = REG(0x804 + i * 8), w3 = REG(0x806 + i * 8);
        const u32 from = w1 >> 6 & 63;
        Step *s = &chip.dsp.steps[i];
        u32 f = 0;
        s->input = from < 32 ? &chip.dsp.mems[from] : from < 48 ? &chip.dsp.mixs[from - 32] : from < 50 ? &chip.dsp.exts[from - 48] : &chip.dsp.nothing;
        s->from_temp = (u8)(w0 >> 8 & 127);
        s->to_temp = (u8)(w0 & 127);
        s->to_mem = w1 & 31;
        s->y = w1 >> 13 & 3;
        s->shift = w2 >> 4 & 3;
        s->out = w2 >> 8 & 15;
        s->factor = &chip.dsp.factors[w3 >> 9 & 63];
        s->address = &REG(0x780 + (w3 >> 2 & 31) * 2);
        s->how = (u8)((w3 & 1) | (w3 & 2) | (w2 & 0x8000 ? 4 : 0) | (w3 & 0x8000 ? 8 : 0));
        if (w1 & 0x20)
            f |= WRITES_IN | (from == (w1 & 31) ? IS_WRITTEN : 0);
        if (acc_used) {
            f |= MULTIPLIES;
            if (w1 & 0x8000)
                f |= X_IN;
            if (!(w2 & 2))
                f |= (w2 & 1 ? B_ACC : B_TEMP) | (w2 & 4 ? B_NEGATIVE : 0);
        }
        if (w2 & 8)
            f |= Y_KEEPS;
        if (w0 & 0x80)
            f |= WRITES_TEMP;
        if (w2 & 0x40)
            f |= KEEPS_FRACTION;
        if (i & 1 && w2 & 0x2000)
            f |= READS;
        if (i & 1 && w2 & 0x4000)
            f |= WRITES;
        if (w2 & 0x80)
            f |= KEEPS_ADDRESS;
        if (w2 & 0x1000)
            f |= PUTS_OUT;
        if (f & (WRITES_TEMP | KEEPS_FRACTION | WRITES | PUTS_OUT) || (f & KEEPS_ADDRESS && s->shift == 3))
            f |= SHIFTS;
        s->flags = (u16)f;
        acc_used = f & SHIFTS || f & B_ACC;
    }
    for (i = 0; i < steps; i++)                 /* those that do nothing at all go */
        if (chip.dsp.steps[i].flags)
            chip.dsp.steps[k++] = chip.dsp.steps[i];
    chip.dsp.count = k;
}

static void (*dsp_program)(const Dsp *);     /* of gen/dsp.c, made by tools/dsp_programs.py. NULL: step by step */

static void dsp_find(void)
{
    u32 h = 2166136261u;
    int i;

    for (i = 0x800; i < 0xC00; i += 2)
        h = (h ^ REG(i)) * 16777619u;
    dsp_program = NULL;
    memset(chip.dsp.efreg, 0, sizeof chip.dsp.efreg);
#ifndef NO_PROGRAMS
    for (i = 0; i < dsp_program_count; i++)
        if (dsp_programs[i].hash == h)
            dsp_program = dsp_programs[i].run;
#endif
#ifdef DSP_DUMP
    {
        FILE *f = fopen("/tmp/bs-ref/dsp.txt", "a");
        fprintf(f, "%08X", (unsigned)h);
        for (i = 0x800; i < 0xC00; i += 2)
            fprintf(f, " %04X", REG(i));
        fprintf(f, "\n");
        fclose(f);
    }
#endif
}

static void dsp_run(void)
{
    const u32 ring = (0x2000u << (REG(0x402) >> 7 & 3)) - 1, base = (u32)(REG(0x402) & 0x7F) << 12;      /* words */
    const u32 dec = chip.dsp.dec;
    s32 *const temp = chip.dsp.now;
    u8 *const ram = at(SOUND_RAM);
    s32 acc = 0, shifted = 0, read = 0, fraction = 0, y_reg = 0;
    u32 address_reg = 0;
    const Step *s = chip.dsp.steps, *const end = s + chip.dsp.count;

    memset(chip.dsp.efreg, 0, sizeof chip.dsp.efreg);
    for (; s < end; s++) {
        const u32 f = s->flags;
        s32 input = *s->input, now = acc;

        if (f & WRITES_IN) {
            chip.dsp.mems[s->to_mem] = read;
            if (f & IS_WRITTEN)
                input = read;
        }
        if (f & MULTIPLIES) {
            s32 x = 0, y, b = 0;
            if (!(f & X_IN) || f & B_TEMP)
                x = temp[s->from_temp];
            if (f & (B_ACC | B_TEMP)) {
                b = f & B_ACC ? acc : x;
                if (f & B_NEGATIVE)
                    b = -b;
            }
            if (f & X_IN)
                x = input;
            switch (s->y) {                     /* 13 bits with a sign, as the upper ones of 32 */
            case 0: y = (s32)((u32)fraction << 19); break;
            case 1: y = *s->factor; break;
            case 2: y = (s32)((u32)(y_reg >> 11) << 19); break;
            default: y = (s32)((u32)(y_reg >> 4 & 0xFFF) << 19);
            }
            acc = multiplied(x, y) + b;
        }
        if (f & Y_KEEPS)
            y_reg = input;
        if (f & SHIFTS) {
            shifted = s->shift == 0 || s->shift == 3 ? now : now * 2;
            shifted = s->shift < 2 ? clamp(shifted, 0x7FFFFF) : (s32)((u32)shifted << 8) >> 8;
            if (f & WRITES_TEMP)
                temp[s->to_temp] = shifted;
            if (f & KEEPS_FRACTION)
                fraction = s->shift == 3 ? shifted & 0xFFF : shifted >> 11 & 0x1FFF;
            if (f & PUTS_OUT)
                chip.dsp.efreg[s->out] = (s16)clamp(chip.dsp.efreg[s->out] + (shifted >> 8), 32767);
        }
        if (f & (READS | WRITES)) {
            u32 a = *s->address;
            if (!(s->how & 4))
                a += dec;
            if (s->how & 2)
                a += address_reg & 0xFFF;
            if (s->how & 1)
                a++;
            a &= s->how & 4 ? 0xFFFF : ring;
            a = (a + base) * 2 & 0x7FFFE;
            if (f & READS)
                read = s->how & 8 ? (s16)big16(ram + a) * 256 : unpack(big16(ram + a));
            if (f & WRITES)
                put16(ram + a, s->how & 8 ? (u32)(shifted >> 8) : pack(shifted));
        }
        if (f & KEEPS_ADDRESS)
            address_reg = s->shift == 3 ? (u32)shifted >> 12 & 0xFFF : (u32)input >> 16 & 0xFFF;
    }
}

/* ---- the voices ---- */

/* How fast a stage of the envelope goes: the rate with the pitch taken in, 0 to 63 */
static int speed(int n, int rate)
{
    const int scaling = VOICE(n, 0x0A) >> 10 & 15, pitch = VOICE(n, 0x10);
    int r = rate * 2;

    if (scaling < 15)
        r += (scaling + (((pitch >> 11 & 15) ^ 8) - 8)) * 2 + (pitch >> 9 & 1);
    return rate == 0 || r < 0 ? 0 : r > 63 ? 63 : r;
}

/* What is added each sample, for a speed */
static s32 step_of(int r) { return r < 2 ? 0 : (4 + (r & 3)) << (r / 4 + 5); }

static void envelope(int n, int samples)
{
    Voice *v = &chip.voices[n];
    const u32 a = VOICE(n, 8), b = VOICE(n, 0x0A);
    int r;

    switch (v->stage) {
    case ATTACK:
        r = speed(n, a & 31);
        if (r >= 62)
            v->level = 0;
        else if (r >= 2)
            for (; samples > 0 && v->level > 0; samples--)
                v->level -= ((v->level + ONE) >> (19 - r / 4)) * (4 + (r & 3));
        if (v->level <= 0) {
            v->level = 0;
            if (!(b & 0x4000))
                v->stage = DECAY_1;
        }
        break;
    case DECAY_1:
        v->level += step_of(speed(n, a >> 6 & 31)) * samples;
        if (v->level >> 25 >= (int)(b >> 5 & 31))
            v->stage = DECAY_2;
        break;
    case DECAY_2:
        v->level += step_of(speed(n, a >> 11)) * samples;
        break;
    case RELEASE:
        v->level += step_of(speed(n, b & 31)) * samples;
        if (v->level >= 960 * ONE)
            v->on = 0;
    }
    if (v->level > 1023 * ONE)
        v->level = 1023 * ONE;
}

static void start_voice(int n)
{
    Voice *v = &chip.voices[n];

    v->on = 1;
    v->stage = ATTACK;
    v->place = 0;
    v->backwards = 0;
    v->level = 640 * ONE;
    if (speed(n, VOICE(n, 8) & 31) >= 62)
        v->level = 0;
    if (VOICE(n, 0x12) & 0x8000)
        v->wave = 0;
}

/* All voices whose key is down start, the others are let go */
static void keys(void)
{
    int n;

    for (n = 0; n < VOICES; n++) {
        const int down = VOICE(n, 0) >> 11 & 1;
        if (down && (!chip.voices[n].on || chip.voices[n].stage == RELEASE))
            start_voice(n);
        else if (!down && chip.voices[n].on)
            chip.voices[n].stage = RELEASE;
        VOICE(n, 0) &= 0xEFFF;
    }
}

/* A wave of the slow oscillator: -1 to 1 */
static float slow_wave(const Voice *v, u32 shape)
{
    const float t = (float)v->wave / 4294967296.0f;

    switch (shape) {
    case 0: return t < 0.5f ? t * 2 : t * 2 - 2;                                /* saw */
    case 1: return t < 0.5f ? 1 : -1;
    case 2: return t < 0.25f ? t * 4 : t < 0.75f ? 2 - t * 4 : t * 4 - 4;       /* triangle */
    }
    return (float)(s32)v->wave_noise / 2147483648.0f;
}

/* The voice's place in its sample is past a loop's end */
static void turn(int n, u32 was)
{
    Voice *v = &chip.voices[n];
    const u32 from = (u32)VOICE(n, 4) << 12, to = (u32)VOICE(n, 6) << 12, how = VOICE(n, 0) >> 5 & 3;

    (void)was;
    if (to <= from && how) {
        if (v->place >= to)
            v->place = from;
        return;
    }
    switch (how) {
    case 0:
        if (v->place >= to) {
            v->on = 0;
            v->level = 1023 * ONE;
        }
        break;
    case 1:
        if (v->place >= to)
            v->place = from + (v->place - from) % (to - from);
        break;
    case 2:
        if (!v->backwards && v->place >= from) {
            v->backwards = 1;
            v->place = to - (v->place - from) % (to - from);
        } else if (v->backwards && v->place < from)
            v->place += to - from;
        break;
    default:
        if (!v->backwards && v->place >= to) {
            v->backwards = 1;
            v->place = to - (v->place - to) % (to - from);
        } else if (v->backwards && v->place < from) {
            v->backwards = 0;
            v->place = from + (from - v->place) % (to - from);
        }
    }
}

/* to both sides: pan is 0 to 15 (each 3 dB less) for the left one, from 16 on for the right one; 1 is 32768 */
static void sides(u32 how, s32 *left, s32 *right)
{
    const u32 l = (how >> 5 & 7) ? 32768u >> (7 - (how >> 5 & 7)) : 0, less = (how & 15) == 15 ? 0 : l * gain[(how & 15) * 32] >> 15;

    *left = (s32)(how & 16 ? l : less);
    *right = (s32)(how & 16 ? less : l);
}

static s32 mix_left[BLOCK], mix_right[BLOCK], mix_effects[16][BLOCK];     /* 8 bits after the point; those for the effects: as MIXS * 16 */
static u32 mixed;                           /* which of the 16 */

static void voice(int n, int samples)
{
    static const float slow_hz[32] = { .17f, .19f, .23f, .27f, .34f, .39f, .45f, .55f, .68f, .78f, .92f, 1.1f, 1.39f,
        1.6f, 1.87f, 2.27f, 2.87f, 3.31f, 3.92f, 4.79f, 6.15f, 7.18f, 8.6f, 10.8f, 14.4f, 17.2f, 21.5f, 28.7f, 43.1f,
        57.4f, 86.1f, 172.3f };
    static const float cents[8] = { 0, 7, 13.5f, 27, 55, 112, 230, 494 }, loudness[8] = { 0, .4f, .8f, 1.5f, 3, 6, 12, 24 };
    Voice *v = &chip.voices[n];
    const u32 r0 = VOICE(n, 0), pitch = VOICE(n, 0x10), slow = VOICE(n, 0x12), mix = VOICE(n, 0x14), source = r0 >> 7 & 3;
    const u32 start = (r0 & 15) << 16 | VOICE(n, 2), octave = (pitch >> 11 & 15) ^ 8;
    const u32 loop_from = (u32)VOICE(n, 4) << 12, loop_to = (u32)VOICE(n, 6) << 12, how = r0 >> 5 & 3;
    const u32 turns = (r0 & 0x200 ? 0x7FFFu : 0) ^ (r0 & 0x400 ? 0xFFFF8000u : 0);
    const int plain = VOICE(n, 0x0C) & 0x100, eight = r0 & 0x10;
    const u32 by = (1024 + (pitch & 1023)) << octave >> 6;          /* 20.12: * 4 / 256 */
    const u8 *const ram = at(SOUND_RAM), *const data = ram + (eight ? start : start & ~1u);
    const u32 room = 0x80000 - (u32)(data - ram);
    s32 left, right, effect = mix & 7 ? 32768 >> (7 - (mix & 7)) : 0;
    s32 *const to = mix_effects[mix >> 3 & 15];
    int at_sample = 0;

    sides(VOICE(n, 0x16) >> 8, &left, &right);
    if (effect && !(mixed >> (mix >> 3 & 15) & 1)) {
        mixed |= 1u << (mix >> 3 & 15);
        memset(to, 0, sizeof mix_effects[0]);
    }
    while (at_sample < samples && v->on) {
        const int end = at_sample + (samples - at_sample < PART ? samples - at_sample : PART), part = end - at_sample;
        u32 step = by, place = v->place;
        s32 g = 32768, gl, gr, ge, line[PART];
        int i, count;

        if (slow >> 5 & 7) {
            const float x = slow_wave(v, slow >> 8 & 3) * cents[slow >> 5 & 7] / 1200;      /* 2 to the power of it: x is small */
            step = (u32)((float)by * (1 + x * (0.693147f + x * (0.240227f + x * 0.0555f))));
        }
        if (!plain) {
            u32 level = v->stage == ATTACK && VOICE(n, 8) & 0x20 ? 0 : (u32)v->level >> 20;
            level += (VOICE(n, 0x0C) & 255u) * 4;
            if (slow & 7)
                level += (u32)((slow_wave(v, slow >> 3 & 3) + 1) / 2 * loudness[slow & 7] * (32 / 3.0f));
            g = level >= 1023 ? 0 : gain[level];
        }
        gl = g * (left >> 4) >> 11;             /* 1: 32768 */
        gr = g * (right >> 4) >> 11;
        ge = g * (effect >> 4) >> 11;

        count = 0;                              /* the samples, then the three places they go to */
        if (!g && how < 2 && !v->backwards && place + step * (u32)part < loop_to)
            v->place = place + step * (u32)part;    /* not to be heard, but it goes on */
        else if (!g) {
            for (i = 0; i < part && v->on; i++) {
                const u32 was = v->place;
                v->place = v->backwards ? (was > step ? was - step : 0) : was + step;
                turn(n, was);
            }
        } else if (source == 0 && eight && how < 2 && !turns && (loop_to >> 12) + 2 < room && loop_to > (how ? loop_from : 0)) {
            const s8 *const d = (const s8 *)data;
            /* what all but a few are */
            if (place + step * (u32)part < loop_to)
                for (; count < part; count++) {
                    const s8 *const p = d + (place >> 12);
                    const s32 a = p[0];
                    line[count] = a * 256 + ((p[1] - a) * (s32)(place & 0xFFF) >> 4);
                    place += step;
                }
            else while (count < part) {
                const s32 a = d[place >> 12], b = d[(place >> 12) + 1];
                line[count++] = a * 256 + ((b - a) * (s32)(place & 0xFFF) >> 4);
                place += step;
                if (place >= loop_to) {
                    if (!how) {
                        v->on = 0;
                        v->level = 1023 * ONE;
                        break;
                    }
                    place = loop_from + (place - loop_from) % (loop_to - loop_from);
                }
            }
            v->place = place;
        } else {
            while (count < part && v->on) {
                const u32 k = v->place >> 12, was = v->place;
                s32 s = 0;
                if (source == 0) {
                    const u32 o = (u32)(data - ram);
                    const s32 a = eight ? (s8)*RAM(o + k) * 256 : (s16)big16(RAM((o + k * 2) & 0x7FFFE));
                    const s32 b = eight ? (s8)*RAM(o + k + 1) * 256 : (s16)big16(RAM((o + k * 2 + 2) & 0x7FFFE));
                    s = a + ((b - a) * (s32)(was & 0xFFF) >> 12);
                } else if (source == 1) {
                    chip.noise = chip.noise >> 1 ^ (chip.noise & 1 ? 0x80200003u : 0);
                    s = (s16)chip.noise;
                }
                line[count++] = (s16)(s ^ (s32)turns);
                v->place = v->backwards ? (was > step ? was - step : 0) : was + step;
                turn(n, was);
            }
        }
        if (count) {
            s32 *const l = mix_left + at_sample, *const r = mix_right + at_sample, *const e = to + at_sample;
            if (gl == gr && gl)
                for (i = 0; i < count; i++) {
                    const s32 x = line[i] * gl >> 7;
                    l[i] += x;
                    r[i] += x;
                }
            else {
                if (gl)
                    for (i = 0; i < count; i++)
                        l[i] += line[i] * gl >> 7;
                if (gr)
                    for (i = 0; i < count; i++)
                        r[i] += line[i] * gr >> 7;
            }
            if (ge)
                for (i = 0; i < count; i++)
                    e[i] += line[i] * ge >> 7;
        }
        if (v->stage == ATTACK && VOICE(n, 0x0A) & 0x4000 && v->place >= loop_from)
            v->stage = DECAY_1;
        {
            const u32 more = (u32)(slow_hz[slow >> 10 & 31] * (4294967296.0f / SCSP_RATE)) * (u32)part;
            v->wave += more;
            if (v->wave < more)
                v->wave_noise = chip.noise * 2654435761u;
        }
        if (v->on)
            envelope(n, part);
        at_sample = end;
    }
}

/* ---- registers, timers, interrupts ---- */

static void look_for_interrupts(void)
{
    const u32 asked = REG(0x41E) & REG(0x420);
    int level = 0, i;

    for (i = 0; asked && i <= 10; i++)
        if (asked >> i & 1) {
            const int b = i > 7 ? 7 : i;
            const int l = (REG(0x424) >> b & 1) | (REG(0x426) >> b & 1) << 1 | (REG(0x428) >> b & 1) << 2;
            level = l > level ? l : level;
        }
    asked_level = level;
}

static void timers_run(int samples)
{
    int i;

    for (i = 0; i < 3; i++) {
        const u32 how = REG(0x418 + i * 2) >> 8 & 7;
        chip.timers[i] += (256u >> how) * (u32)samples;
        if (chip.timers[i] >= 0x10000) {
            chip.timers[i] &= 0xFFFF;
            REG(0x420) |= (u16)(INT_TIMER << i);
        }
    }
    REG(0x420) |= INT_SAMPLE;
    look_for_interrupts();
}

static void write16(u32 a, u32 v);

static void own_copy(void)
{
    u32 m = (u32)(REG(0x414) >> 12) << 16 | (REG(0x412) & 0xFFFE), r = REG(0x414) & 0xFFE, n = REG(0x416) & 0xFFE;

    for (; n; n -= 2, m += 2, r += 2)
        if (REG(0x416) & 0x2000)
            put16(RAM(m & 0x7FFFE), REG(0x416) & 0x4000 || r >= 0xF00 ? 0 : REG(r));
        else if (r < 0xF00)
            write16(r, REG(0x416) & 0x4000 ? 0 : big16(RAM(m & 0x7FFFE)));
    REG(0x416) &= 0xEFFF;
    REG(0x420) |= INT_DMA;
}

static void write16(u32 a, u32 v)
{
    if (a >= 0xF00)
        return;
    if (a < 0x400 || a >= 0x700) {
        REG(a) = (u16)v;
        if (a < 0x400 && (a & 31) == 0 && v & 0x1000)
            keys();
        else if (a >= 0x800 && a < 0xC00)
            chip.dsp.changed = 1;
        else if (a >= 0x700 && a < 0x780)
            chip.dsp.factors[(a - 0x700) / 2] = (s32)((v & 0xFFF8) << 16);
        return;
    }
    switch (a) {
    case 0x408: REG(a) = (u16)(v & 0xF800); return;     /* the rest is only read */
    case 0x418: case 0x41A: case 0x41C:
        REG(a) = (u16)v;
        chip.timers[(a - 0x418) / 2] = (v & 255) << 8;
        return;
    case 0x420: REG(a) |= v & INT_CPU; break;
    case 0x422: REG(0x420) &= (u16)~v; break;
    case 0x416:
        REG(a) = (u16)v;
        if (v & 0x1000)
            own_copy();
        break;
    default: REG(a) = (u16)v;
    }
    look_for_interrupts();
}

static u32 read16(u32 a)
{
    if (a >= 0xF00)
        return 0;
    if (a == 0x404)
        return 0x0900;                                  /* MIDI: both ways empty */
    if (a == 0x408) {
        const Voice *v = &chip.voices[REG(a) >> 11];
        return (v->place >> 24 & 15) << 7 | (u32)v->stage << 5 | (u32)v->level >> 25;
    }
    if (a >= 0xEC0 && a < 0xEE0)
        return (u16)chip.dsp.efreg[(a - 0xEC0) / 2];
    return REG(a);
}

/* ---- the 68000: src/m68k.c itself, with these in it ---- */

static u32 writes;                          /* so many that changed something */
static u32 last_written[2];                 /* the words, if it was the memory's; or 0 */

inline __attribute__((always_inline)) int m68k_interrupt(void) { return asked_level; }
inline __attribute__((always_inline)) u32 m68k_read16(u32 a)
{
    return a < 0x100000 ? big16(RAM(a & 0x7FFFE)) : read16(a & 0xFFE);
}

inline __attribute__((always_inline)) u32 m68k_read8(u32 a) { return a < 0x100000 ? *RAM(a) : read16(a & 0xFFE) >> (a & 1 ? 0 : 8) & 255; }

inline __attribute__((always_inline)) void m68k_write16(u32 a, u32 v)
{
    if (a < 0x100000) {
        u8 *const p = RAM(a & 0x7FFFE);
        if (big16(p) != (u16)v)
            last_written[writes++ & 1] = a & 0x7FFFE;
        put16(p, v);
    } else {
        last_written[writes++ & 1] = 0;
        write16(a & 0xFFE, v);
    }
}

inline __attribute__((always_inline)) void m68k_write8(u32 a, u32 v)
{
    if (a < 0x100000) {
        u8 *const p = RAM(a);
        if (*p != (u8)v)
            last_written[writes++ & 1] = 0;
        *p = (u8)v;
    } else if ((a & 0xFFE) < 0xF00) {
        const u32 r = a & 0xFFE, was = r == 0x420 || r == 0x422 ? 0 : REG(r);
        last_written[writes++ & 1] = 0;
        write16(r, a & 1 ? (was & 0xFF00) | v : (was & 0xFF) | v << 8);
    }
}

#define m68k_run m68k_run_as_it_is
#include "../../src/m68k.c"
#undef m68k_run
#undef A
#undef D

static __attribute__((noinline)) void step_any(void) { step(); }

/* gen/driver.h, made by tools/driver.py: the driver as C */
static __attribute__((noinline)) void put_byte(u32 a, u32 v) { m68k_write8(a & 0xFFFFFF, v & 255); }
static __attribute__((noinline)) void put_word(u32 a, u32 v) { m68k_write16(a & 0xFFFFFF, v & 0xFFFF); }
static __attribute__((noinline)) void put_long(u32 a, u32 v) { m68k_write16(a & 0xFFFFFF, v >> 16); m68k_write16((a + 2) & 0xFFFFFF, v & 0xFFFF); }
static __attribute__((noinline)) u32 get_chip(u32 a, int size) { a &= 0xFFFFFF; return size == BYTE ? m68k_read8(a) : m68k_read16(a); }
#define IN_MEMORY(a) __builtin_expect(((a) & 0xF00000) == 0, 1)
static inline __attribute__((always_inline)) u32 GET8(u32 a) { return IN_MEMORY(a) ? *RAM(a & 0xFFFFF) : get_chip(a, BYTE); }
static inline __attribute__((always_inline)) u32 GET16(u32 a) { return IN_MEMORY(a) ? big16(RAM(a & 0x7FFFE)) : get_chip(a, WORD); }
static inline __attribute__((always_inline)) u32 GET32(u32 a) { const u32 high = GET16(a); return high << 16 | GET16(a + 2); }
#define PUT8 put_byte
#define PUT16 put_word
#define PUT32 put_long
#undef cpu
#define cpu (&chip.m68k)
#define A(n) cpu->a[n]
#define D(n) cpu->d[n]
#define PC cpu->pc
#define X cpu->x
#define N cpu->n
#define Z cpu->z
#define V cpu->v
#define C cpu->c
#ifdef DRIVER_SINGLE
#include "../gen/driver_single.h"
#else
#include "../gen/driver.h"
#endif
#undef A
#undef D
#undef PC
#undef X
#undef N
#undef Z
#undef V
#undef C

static int driver_loaded, driver_known;     /* it is this one; and the game has taken out of it what it takes out */

static void driver_look(void)               /* when the 68000 starts */
{
    u64 sum = 0xCBF29CE484222325u;
    u32 a;

    driver_loaded = 1;
#ifdef NO_DRIVER                            /* for tests */
    driver_loaded = 0;
#endif
    for (a = 0; a < DRIVER_END; a += 2)
        if (driver_counts[a / 32] >> (a / 2 & 15) & 1)
            sum = (sum ^ big16(RAM(a))) * 0x100000001B3u;
    if (sum != driver_sum)
        driver_loaded = 0;
}

static void driver_ready(void)
{
    u32 i;

    driver_known = driver_loaded;
    for (i = 0; i < sizeof driver_taken_out / 2; i++)
        driver_known &= big16(RAM(driver_taken_out[i])) == 0x4E71;
#ifdef DRIVER_SAY
    {
        static int runs[2];
        if (++runs[driver_known] % 1000 == 0)
            fprintf(stderr, "driver known: %d, %d times\n", driver_known, runs[driver_known]);
    }
#endif
}

/* The driver waits in a loop most of the time, and counts in two words how often it goes round. When it comes back to the
 * loop's start with all registers as they were and nothing else written, it will go on so until the chip changes something:
 * at the next block. So many rounds are only counted */
static void cpu_run(int cycles)
{
    static struct { M68k was; u32 writes, run, words[2]; s32 left; u16 values[2]; } starts[8];       /* the loop has others in it: one for each start */
    static u32 run;

    run++;
    cpu->cycles += cycles;
    while (cpu->cycles > 0) {
        u32 pc = cpu->pc, known;
        if ((u32)asked_level > cpu->mask) {
            const u32 level = (u32)asked_level;
            cpu->stopped = 0;
            exception(24 + level, pc);
            cpu->mask = level;
            pc = cpu->pc;
        }
        if (cpu->stopped) {
            cpu->cycles = 0;
            return;
        }
        known = driver_known && pc < DRIVER_END ? driver_index[pc / 2] : 0;
        if (known)
            pc = driver_runs[known]();                  /* where its last instruction is */
        else
            step_any();
#ifndef NO_IDLE                             /* for tests, as is NO_PROGRAMS */
        if (pc - cpu->pc - 0x40 < 0x100) {              /* a jump back, over more than a counted loop */
            const s32 left = cpu->cycles;
            const int k = cpu->pc >> 5 & 7;
            const u32 w0 = last_written[0], w1 = last_written[1];
            const u16 v0 = (u16)big16(RAM(w0)), v1 = (u16)big16(RAM(w1));
            cpu->cycles = 0;
            if (writes - starts[k].writes == 2 && starts[k].run == run && w0 && w1 && w0 == starts[k].words[0] && w1 == starts[k].words[1] &&
                !memcmp(cpu, &starts[k].was, sizeof *cpu)) {
                const s32 round = starts[k].left - left, rounds = left > 0 && round > 0 ? left / round : 0;
                put16(RAM(w0), v0 + (u32)(v0 - starts[k].values[0]) * (u32)rounds);
                put16(RAM(w1), v1 + (u32)(v1 - starts[k].values[1]) * (u32)rounds);
                starts[k].run = 0;                      /* the rest of a round is run */
                cpu->cycles = left - rounds * round;
                continue;
            }
            starts[k].was = *cpu;
            starts[k].writes = writes;
            starts[k].run = run;
            starts[k].left = left;
            starts[k].words[0] = w0, starts[k].words[1] = w1;
            starts[k].values[0] = v0, starts[k].values[1] = v1;
            cpu->cycles = left;
        }
#endif
    }
}

/* ---- */

void scsp_reset(void)
{
    int i;

    memset(chip.regs, 0, sizeof chip.regs);
    memset(chip.voices, 0, sizeof chip.voices);
    memset(&chip.dsp, 0, sizeof chip.dsp);
    chip.dsp.now = chip.dsp.temp + TEMP;
    dsp_program = NULL;
    for (i = 0; i < 1024; i++)
        gain[i] = (u16)(powf(10, (float)i * -3 / 32 / 20) * 32768 + 0.5f);
    for (i = 0; i < VOICES; i++)
        chip.voices[i].level = 1023 * ONE;
    chip.cpu_on = 0;
    asked_level = 0;
}

void scsp_forget(void)
{
    memset(&chip, 0, sizeof chip);
    chip.noise = 1;
    scsp_reset();
}

/* With the places in it that point into itself: a state is only for the same program at the same place */
void scsp_state(void) { KEEP(chip), KEEP(dsp_program), KEEP(driver_loaded), KEEP(driver_known), KEEP(asked_level); }

void scsp_power(int on)
{
    if (on)
        m68k_reset(&chip.m68k), driver_look();
    chip.cpu_on = on;
}

float scsp_level(void)
{
    const int less = 15 - (REG(0x400) & 15);            /* 3 dB each */

    return less == 15 ? 0 : ldexpf(less & 1 ? 0.7079f : 1, -(less / 2));
}

u64 scsp_ns[3];                             /* the 68000, the voices, the effects */
#ifdef MEASURE
u64 plat_ns(void);
#define TIME(k) do { const u64 t = plat_ns(); scsp_ns[k] += t - from; from = t; } while (0)
#else
#define TIME(k) (void)0
#endif

static Dsp chip_now = { chip.dsp.temp, chip.dsp.mems, chip.dsp.mixs, chip.dsp.exts, chip.dsp.factors, &REG(0x780), chip.dsp.efreg, NULL, 0, 0, 0 };

void scsp_run(s16 *out, int samples, const s16 *cd)
{
#ifdef MEASURE
    u64 from = plat_ns();
#endif

    chip_now.ram = at(SOUND_RAM);
    driver_ready();
    while (samples > 0) {
        const int count = samples < BLOCK ? samples : BLOCK;
        const s32 all = (s32)(scsp_level() * 32768);
        s32 l[18], r[18];
        u8 which[18];
        int i, n, outs = 0;

        timers_run(count);
        if (chip.cpu_on)
            cpu_run(CYCLES * count);
        chip.noise = chip.noise >> 1 ^ (chip.noise & 1 ? 0x80200003u : 0);
        TIME(0);
        memset(mix_left, 0, sizeof mix_left);
        memset(mix_right, 0, sizeof mix_right);
        mixed = 0;
        for (n = 0; n < VOICES; n++)
            if (chip.voices[n].on)
                voice(n, count);
        TIME(1);
        if (chip.dsp.changed) {
            dsp_decode();
            dsp_find();
        }
        for (n = 0; n < 18; n++) {
            sides(VOICE(n, 0x16) & 255, &l[outs], &r[outs]);
            if ((l[outs] | r[outs]) && (n < 16 ? chip.dsp.count > 0 : cd != NULL))
                which[outs++] = (u8)n;
        }
        for (n = 0; n < 16; n++)
            if (!(mixed >> n & 1))
                chip.dsp.mixs[n] = 0;
        chip_now.ring = (0x2000u << (REG(0x402) >> 7 & 3)) - 1;
        chip_now.base = (u32)(REG(0x402) & 0x7F) << 12;
        for (i = 0; i < count; i++) {
            s32 left = mix_left[i], right = mix_right[i];
            if (chip.dsp.count) {
                u32 m = mixed;
                while (m) {
                    n = __builtin_ctz(m);
                    m &= m - 1;
                    chip.dsp.mixs[n] = mix_effects[n][i];
                }
                chip.dsp.exts[0] = cd ? cd[i * 2] * 256 : 0;
                chip.dsp.exts[1] = cd ? cd[i * 2 + 1] * 256 : 0;
                if (dsp_program) {
                    chip_now.temp = chip.dsp.now;
                    chip_now.dec = chip.dsp.dec;
                    dsp_program(&chip_now);
                } else
                    dsp_run();
                chip.dsp.dec--;
                if (chip.dsp.now == chip.dsp.temp) {            /* TEMP is a ring; here it wanders through a longer one */
                    memcpy(chip.dsp.temp + TEMP, chip.dsp.temp, 128 * 4);
                    chip.dsp.now = chip.dsp.temp + TEMP;
                }
                chip.dsp.now--;
                chip.dsp.now[0] = chip.dsp.now[128];
            }
            for (n = 0; n < outs; n++) {
                const s32 s = which[n] < 16 ? chip.dsp.efreg[which[n]] : cd[i * 2 + which[n] - 16];
                left += s * l[n] >> 7;
                right += s * r[n] >> 7;
            }
            out[i * 2] = (s16)clamp((s32)((s64)left * all >> 23), 32767);
            out[i * 2 + 1] = (s16)clamp((s32)((s64)right * all >> 23), 32767);
        }
        TIME(2);
        out += count * 2;
        samples -= count;
        if (cd)
            cd += count * 2;
    }
}
