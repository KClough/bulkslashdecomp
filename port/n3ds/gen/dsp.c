/* Made by port/n3ds/tools/dsp_programs.py from the disc: change that, not this */
#include "dsp.h"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"

static void program_8FC2257D(const Dsp *d)
{
    s32 *const temp = d->temp;
    const s32 *const factors = d->factors;
    const u16 *const addresses = d->addresses;
    u8 *const ram = d->ram;
    const u32 dec = d->dec, ring = d->ring, base = d->base;
    s32 acc = 0, now, shifted, input, read = 0, fraction = 0, y_reg = 0;
    u32 address_reg = 0, a;
    s32 out0, out1, out2, out3, out4, out5;

    /* 0 */ input = d->mixs[0]; now = acc; acc = multiplied(input, factors[0]); shifted = clamp24(now);
    /* 1 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now); temp[127] = shifted;
    /* 2 */ input = d->mixs[1]; now = acc; acc = multiplied(input, factors[0]); shifted = clamp24(now);
    /* 3 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now); temp[126] = shifted;
    /* 4 */ input = d->mems[0]; now = acc; acc = multiplied(temp[126], factors[6]); shifted = clamp24(now);
    /* 5 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[0] = shifted;
    /* 6 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], factors[6]); shifted = clamp24(now);
    /* 7 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[0] = shifted;
    /* 8 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], factors[6]); shifted = clamp24(now);
    /* 9 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[0] = shifted;
    /* 10 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], factors[6]); shifted = clamp24(now);
    /* 11 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[0] = shifted;
    /* 12 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], factors[6]); shifted = clamp24(now);
    /* 13 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[0] = shifted;
    /* 14 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], factors[6]); shifted = clamp24(now);
    /* 15 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[0] = shifted;
    /* 16 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], factors[6]); shifted = clamp24(now);
    /* 17 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[0] = shifted;
    /* 18 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], factors[6]); shifted = clamp24(now);
    /* 19 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[0] = shifted;
    /* 20 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], factors[6]); shifted = clamp24(now);
    /* 21 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[0] = shifted;
    /* 22 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], factors[6]); shifted = clamp24(now);
    /* 23 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[0] = shifted;
    /* 24 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], factors[6]); shifted = clamp24(now);
    /* 25 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[0] = shifted;
    /* 26 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], factors[5]); shifted = clamp24(now);
    /* 27 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now); temp[125] = shifted;
    /* 28 */ input = d->mems[0]; now = acc; acc = multiplied(temp[125], factors[0]); shifted = clamp24(now);
    /* 29 */ input = d->mems[0]; now = acc; acc = multiplied(temp[3], factors[9]); shifted = clamp24(now); temp[1] = shifted;
    /* 30 */ input = d->mems[0]; now = acc; acc = multiplied(temp[2], factors[8]) + acc; shifted = clamp24(now);
    /* 31 */ input = d->mems[0]; now = acc; acc = multiplied(temp[1], factors[7]) + acc; shifted = clamp24(now);
    /* 32 */ input = d->mems[0]; now = acc; acc = multiplied(temp[5], factors[10]) + acc; shifted = clamp24(now);
    /* 33 */ input = d->mems[0]; now = acc; acc = multiplied(temp[6], factors[11]) + acc; shifted = clamp24(now);
    /* 34 */ input = d->mems[0]; now = acc; acc = multiplied(temp[1], factors[2]) + acc; shifted = clamp24_twice(now); temp[4] = shifted;
    /* 35 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[124] = shifted;
    /* 36 */ input = d->mixs[2]; now = acc; acc = multiplied(input, factors[0]); shifted = clamp24(now);
    /* 37 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now); temp[123] = shifted;
    /* 38 */ input = d->mems[0]; now = acc; acc = multiplied(temp[123], factors[12]); shifted = clamp24(now);
    /* 39 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[7] = shifted;
    /* 40 */ input = d->mems[0]; now = acc; acc = multiplied(temp[7], factors[12]); shifted = clamp24(now);
    /* 41 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[7] = shifted;
    /* 42 */ input = d->mems[0]; now = acc; acc = multiplied(temp[7], factors[12]); shifted = clamp24(now);
    /* 43 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[7] = shifted;
    /* 44 */ input = d->mems[0]; now = acc; acc = multiplied(temp[7], factors[12]); shifted = clamp24(now);
    /* 45 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[7] = shifted;
    /* 46 */ input = d->mems[0]; now = acc; acc = multiplied(temp[7], factors[12]); shifted = clamp24(now);
    /* 47 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[7] = shifted;
    /* 48 */ input = d->mems[0]; now = acc; acc = multiplied(temp[7], factors[12]); shifted = clamp24(now);
    /* 49 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[7] = shifted;
    /* 50 */ input = d->mems[0]; now = acc; acc = multiplied(temp[7], factors[12]); shifted = clamp24(now);
    /* 51 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[7] = shifted;
    /* 52 */ input = d->mems[0]; now = acc; acc = multiplied(temp[7], factors[12]); shifted = clamp24(now);
    /* 53 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[7] = shifted;
    /* 54 */ input = d->mems[0]; now = acc; acc = multiplied(temp[7], factors[12]); shifted = clamp24(now);
    /* 55 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[7] = shifted;
    /* 56 */ input = d->mems[0]; now = acc; acc = multiplied(temp[7], factors[12]); shifted = clamp24(now);
    /* 57 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[7] = shifted;
    /* 58 */ input = d->mems[0]; now = acc; acc = multiplied(temp[7], factors[12]); shifted = clamp24(now);
    /* 59 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[7] = shifted;
    /* 60 */ input = d->mems[0]; now = acc; acc = multiplied(temp[7], factors[5]); shifted = clamp24(now);
    /* 61 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now); temp[122] = shifted;
    /* 62 */ input = d->mems[0]; now = acc; acc = multiplied(temp[122], factors[0]); shifted = clamp24(now);
    /* 63 */ input = d->mems[0]; now = acc; acc = multiplied(temp[10], factors[15]); shifted = clamp24(now); temp[8] = shifted;
    /* 64 */ input = d->mems[0]; now = acc; acc = multiplied(temp[9], factors[14]) + acc; shifted = clamp24(now);
    /* 65 */ input = d->mems[0]; now = acc; acc = multiplied(temp[8], factors[13]) + acc; shifted = clamp24(now);
    /* 66 */ input = d->mems[0]; now = acc; acc = multiplied(temp[12], factors[16]) + acc; shifted = clamp24(now);
    /* 67 */ input = d->mems[0]; now = acc; acc = multiplied(temp[13], factors[17]) + acc; shifted = clamp24(now);
    /* 68 */ input = d->mems[0]; now = acc; acc = multiplied(temp[8], factors[2]) + acc; shifted = clamp24_twice(now); temp[11] = shifted;
    /* 69 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[121] = shifted;
    /* 70 */ input = d->mems[0]; now = acc; acc = multiplied(temp[127], factors[0]); shifted = clamp24(now);
    /* 71 */ input = d->mems[0]; now = acc; acc = multiplied(temp[124], factors[18]) + acc; shifted = clamp24(now);
    /* 72 */ input = d->mems[0]; now = acc; acc = multiplied(temp[121], factors[19]) + acc; shifted = clamp24(now);
    /* 73 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now); temp[120] = shifted;
    /* 74 */ input = d->mems[0]; now = acc; acc = multiplied(temp[120], factors[0]); shifted = clamp24(now);
    /* 75 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now); a = (((u32)addresses[0] + dec & ring) + base) * 2 & 0x7FFFE; put16(ram + a, pack(shifted));
    /* 76 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now);
    /* 77 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now); a = (((u32)addresses[3] + dec & ring) + base) * 2 & 0x7FFFE; read = unpack(big16(ram + a));
    /* 78 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now);
    /* 79 */ d->mems[0] = read; input = read; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now); a = (((u32)addresses[4] + dec & ring) + base) * 2 & 0x7FFFE; read = unpack(big16(ram + a));
    /* 80 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now);
    /* 81 */ d->mems[1] = read; input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now); a = (((u32)addresses[4] + dec + 1 & ring) + base) * 2 & 0x7FFFE; read = unpack(big16(ram + a));
    /* 82 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now);
    /* 83 */ d->mems[2] = read; input = d->mems[0]; now = acc; acc = multiplied(temp[15], factors[27]); shifted = clamp24(now); a = (((u32)addresses[7] + dec & ring) + base) * 2 & 0x7FFFE; read = unpack(big16(ram + a));
    /* 84 */ input = d->mems[1]; now = acc; acc = multiplied(input, factors[25]) + acc; shifted = clamp24(now);
    /* 85 */ d->mems[3] = read; input = d->mems[2]; now = acc; acc = multiplied(input, factors[26]) + acc; shifted = clamp24(now); a = (((u32)addresses[7] + dec + 1 & ring) + base) * 2 & 0x7FFFE; read = unpack(big16(ram + a));
    /* 86 */ input = d->mems[0]; now = acc; acc = multiplied(input, factors[24]) + acc; shifted = clamp24(now); temp[14] = shifted;
    /* 87 */ d->mems[4] = read; input = d->mems[0]; now = acc; acc = multiplied(temp[16], factors[31]); shifted = clamp24(now); a = (((u32)addresses[1] + dec & ring) + base) * 2 & 0x7FFFE; put16(ram + a, pack(shifted));
    /* 88 */ input = d->mems[3]; now = acc; acc = multiplied(input, factors[29]) + acc; shifted = clamp24(now);
    /* 89 */ input = d->mems[4]; now = acc; acc = multiplied(input, factors[30]) + acc; shifted = clamp24(now); a = (((u32)addresses[5] + dec & ring) + base) * 2 & 0x7FFFE; read = unpack(big16(ram + a));
    /* 90 */ input = d->mems[0]; now = acc; acc = multiplied(input, factors[28]) + acc; shifted = clamp24(now); temp[15] = shifted;
    /* 91 */ d->mems[5] = read; input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now); a = (((u32)addresses[2] + dec & ring) + base) * 2 & 0x7FFFE; put16(ram + a, pack(shifted));
    /* 92 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now);
    /* 93 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now); a = (((u32)addresses[8] + dec & ring) + base) * 2 & 0x7FFFE; read = unpack(big16(ram + a));
    /* 94 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now);
    /* 95 */ d->mems[7] = read; input = d->mems[5]; now = acc; acc = multiplied(input, factors[20]); shifted = clamp24(now); a = (((u32)addresses[6] + dec & ring) + base) * 2 & 0x7FFFE; read = unpack(big16(ram + a));
    /* 96 */ input = d->mems[7]; now = acc; acc = multiplied(input, factors[22]) + acc; shifted = clamp24(now);
    /* 97 */ d->mems[6] = read; input = d->mems[0]; now = acc; acc = multiplied(temp[120], factors[2]); shifted = clamp24(now); temp[17] = shifted; a = (((u32)addresses[9] + dec & ring) + base) * 2 & 0x7FFFE; read = unpack(big16(ram + a));
    /* 98 */ input = d->mems[0]; now = acc; acc = multiplied(temp[17], factors[0]) + acc; shifted = clamp24(now);
    /* 99 */ d->mems[8] = read; input = d->mems[6]; now = acc; acc = multiplied(input, factors[21]); shifted = clamp24(now); temp[119] = shifted;
    /* 100 */ input = d->mems[8]; now = acc; acc = multiplied(input, factors[23]) + acc; shifted = clamp24(now);
    /* 101 */ input = d->mems[0]; now = acc; acc = multiplied(temp[120], factors[2]); shifted = clamp24(now); temp[18] = shifted;
    /* 102 */ input = d->mems[0]; now = acc; acc = multiplied(temp[18], factors[0]) + acc; shifted = clamp24(now);
    /* 103 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now); temp[118] = shifted;
    /* 104 */ input = d->mems[0]; now = acc; acc = multiplied(temp[119], factors[0]); shifted = clamp24(now);
    /* 105 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now); out0 = shifted >> 8;
    /* 106 */ input = d->mems[0]; now = acc; acc = multiplied(temp[119], factors[0]); shifted = clamp24(now);
    /* 107 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now); out2 = shifted >> 8;
    /* 108 */ input = d->mems[0]; now = acc; acc = multiplied(temp[118], factors[0]); shifted = clamp24(now);
    /* 109 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now); out1 = shifted >> 8;
    /* 110 */ input = d->mems[0]; now = acc; acc = multiplied(temp[118], factors[0]); shifted = clamp24(now);
    /* 111 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now); out3 = shifted >> 8;
    /* 112 */ input = d->mems[0]; now = acc; acc = multiplied(temp[124], factors[32]); shifted = clamp24(now);
    /* 113 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now); out4 = shifted >> 8;
    /* 114 */ input = d->mems[0]; now = acc; acc = multiplied(temp[121], factors[33]); shifted = clamp24(now);
    /* 115 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now); out5 = shifted >> 8;
    d->out[0] = (s16)out0;
    d->out[1] = (s16)out1;
    d->out[2] = (s16)out2;
    d->out[3] = (s16)out3;
    d->out[4] = (s16)out4;
    d->out[5] = (s16)out5;
}

static void program_F74CD688(const Dsp *d)
{
    s32 *const temp = d->temp;
    const s32 *const factors = d->factors;
    const u16 *const addresses = d->addresses;
    u8 *const ram = d->ram;
    const u32 dec = d->dec, ring = d->ring, base = d->base;
    s32 acc = 0, now, shifted, input, read = 0, fraction = 0, y_reg = 0;
    u32 address_reg = 0, a;

    /* 0 */ input = d->mixs[0]; now = acc; acc = multiplied(input, factors[0]); shifted = clamp24(now);
    /* 1 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now); temp[127] = shifted;
    /* 2 */ input = d->mixs[1]; now = acc; acc = multiplied(input, factors[0]); shifted = clamp24(now);
    /* 3 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now); temp[126] = shifted;
    /* 4 */ input = d->mems[0]; now = acc; acc = multiplied(temp[126], factors[6]); shifted = clamp24(now);
    /* 5 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[0] = shifted;
    /* 6 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], factors[6]); shifted = clamp24(now);
    /* 7 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[0] = shifted;
    /* 8 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], factors[6]); shifted = clamp24(now);
    /* 9 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[0] = shifted;
    /* 10 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], factors[6]); shifted = clamp24(now);
    /* 11 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[0] = shifted;
    /* 12 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], factors[6]); shifted = clamp24(now);
    /* 13 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[0] = shifted;
    /* 14 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], factors[6]); shifted = clamp24(now);
    /* 15 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[0] = shifted;
    /* 16 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], factors[6]); shifted = clamp24(now);
    /* 17 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[0] = shifted;
    /* 18 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], factors[6]); shifted = clamp24(now);
    /* 19 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[0] = shifted;
    /* 20 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], factors[6]); shifted = clamp24(now);
    /* 21 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[0] = shifted;
    /* 22 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], factors[6]); shifted = clamp24(now);
    /* 23 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[0] = shifted;
    /* 24 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], factors[6]); shifted = clamp24(now);
    /* 25 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24_twice(now); temp[0] = shifted;
    /* 26 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], factors[5]); shifted = clamp24(now);
    /* 27 */ input = d->mems[0]; now = acc; acc = multiplied(temp[0], (s32)((u32)fraction << 19)) + temp[0]; shifted = clamp24(now); temp[125] = shifted;
    /* 28 */ input = d->mems[0]; now = acc; acc = multiplied(temp[125], factors[0]); shifted = clamp24(now);
    /* 29 */ input = d->mems[0]; now = acc; acc = multiplied(temp[3], factors[9]); shifted = clamp24(now); temp[1] = shifted;
    /* 30 */ input = d->mems[0]; now = acc; acc = multiplied(temp[2], factors[8]) + acc; shifted = clamp24(now);
    /* 31 */ input = d->mems[0]; now = acc; acc = multiplied(temp[1], factors[7]) + acc; shifted = clamp24(now);
}

const DspProgram dsp_programs[] = {
    { 0x8FC2257Du, program_8FC2257D },
    { 0xF74CD688u, program_F74CD688 },
    { 0, 0 }
};
const int dsp_program_count = 2;
