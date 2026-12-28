/* The sound chip's effect processor: what scsp_n3ds.c and the programs made by tools/dsp_programs.py share */
#ifndef DSP_H
#define DSP_H
#include "memory.h"

typedef struct {
    s32 *temp;                              /* TEMP, from where it is now */
    s32 *mems;
    const s32 *mixs, *exts, *factors;       /* factors: the 13 bits at the top */
    const u16 *addresses;
    s16 *out;
    u8 *ram;
    u32 dec, ring, base;
} Dsp;
typedef struct { u32 hash; void (*run)(const Dsp *d); } DspProgram;
extern const DspProgram dsp_programs[];
extern const int dsp_program_count;

static inline s32 clamp(s32 v, s32 most) { return v > most ? most : v < -most - 1 ? -most - 1 : v; }
static inline u32 big16(const u8 *p) { u16 v; memcpy(&v, p, 2); return SWAP16(v); }
static inline void put16(u8 *p, u32 v) { const u16 x = SWAP16((u16)v); memcpy(p, &x, 2); }
#ifdef __arm__
static inline s32 high(s32 a, s32 b) { s32 r; __asm__("smmul %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); return r; }
static inline s32 clamp24(s32 v) { s32 r; __asm__("ssat %0, #24, %1" : "=r"(r) : "r"(v) : "cc"); return r; }
static inline s32 clamp24_twice(s32 v) { s32 r; __asm__("ssat %0, #24, %1, lsl #1" : "=r"(r) : "r"(v) : "cc"); return r; }
static inline s32 clamp16(s32 v) { s32 r; __asm__("ssat %0, #16, %1" : "=r"(r) : "r"(v) : "cc"); return r; }
#else
static inline s32 high(s32 a, s32 b) { return (s32)((s64)a * b >> 32); }
static inline s32 clamp24(s32 v) { return clamp(v, 0x7FFFFF); }
static inline s32 clamp24_twice(s32 v) { return clamp(v * 2, 0x7FFFFF); }
static inline s32 clamp16(s32 v) { return clamp(v, 32767); }
#endif
/* x: 24 bits, y: as in factors; >> 12 */
static inline s32 multiplied(s32 x, s32 y) { return high((s32)((u32)x << 8), y) >> 7; }

/* 24 bits in 16: a sign, 4 bits for how large, 11 of the number */
static inline u32 pack(s32 v)
{
    const u32 sign = (u32)v >> 23 & 1, t = ((u32)v ^ (u32)v << 1) & 0xFFFFFF;
    u32 e = t ? (u32)__builtin_clz(t) - 8 : 12;

    if (e > 12)
        e = 12;
    v = e < 12 ? (s32)((u32)v << e & 0x3FFFFF) : (s32)((u32)v << 11);
    return sign << 15 | e << 11 | ((u32)v >> 11 & 0x7FF);
}

static inline s32 unpack(u32 v)
{
    const u32 sign = v >> 15 & 1;
    u32 e = v >> 11 & 15, r = (v & 0x7FF) << 11;

    if (e > 11) {
        e = 11;
        r |= sign << 22;
    } else
        r |= (sign ^ 1) << 22;
    r |= sign << 23;
    return (s32)(r << 8) >> 8 >> e;
}
#endif
