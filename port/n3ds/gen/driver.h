/* Made by port/n3ds/tools/driver.py from the disc: change that, not this */
enum { DRIVER_END = 0x6000 };
static const u16 driver_counts[DRIVER_END / 32] = {
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0xFFFF, 0x0, 0x0, 0x0, 0xFF6B, 0xFFFE, 0x1FFF, 0xFFFA, 0xFF7F, 0xFFFF, 0xFFFF, 0xFFC0, 0xFFFF, 0x1, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0xFFFE, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x7FFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xF7FF, 0xFFFB, 0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x1FB, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xFF00, 0xFFFD, 0xFEFF, 0xFFFF, 0xFFFF,
    0xFFFF, 0xFFDF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x1BF, 0xFE00, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFEF, 0xFFFF, 0x7FFF, 0xFFFF, 0xFFFF,
    0xFFFF, 0x6FFB, 0xFFFF, 0xFFFF, 0xFFFF, 0xBFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xDF7F, 0xFFFF, 0xFFFF, 0x8001, 0xFFFF, 0xFFDF, 0x7FF7,
    0xFFFE, 0x7FF, 0x0, 0x0, 0x8000, 0x7FFF, 0x861E, 0x1F81, 0x0, 0x0, 0x0, 0x0, 0xFE00, 0xFFFF, 0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x3, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xFFF8, 0xFFFF, 0x7FF7, 0xFFFF, 0x8003, 0xEFFF, 0xFFFF, 0xBFFF, 0xFFFF,
    0xFFFF, 0xFFFF, 0xFFFF, 0xEFFF, 0xFFFF, 0x1FF, 0x0, 0x8000, 0xFFFB, 0xFFFE, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFE, 0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF, 0xF7FF, 0x3FFF, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0xFF00, 0xFF9E, 0xFFFF, 0x1FFF, 0x0, 0x0, 0x0, 0x0, 0xFE0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xFFFE, 0xFFFF, 0xE0FF, 0xEEEF, 0xFFFF, 0xFC00, 0xFFFF,
    0xFBFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFF, 0x0, 0x0, 0x0, 0xFFFE, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF, 0xDFEF, 0xFFFF, 0xFFFF, 0x87EF, 0x181, 0x1D8, 0x7FC0, 0x0, 0x0, 0xFC00, 0xFFFE, 0xFDFF, 0xF7FF, 0xFFFF,
    0xFDFF, 0xFFFF, 0xFFFF, 0xFFFE, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xBFFF, 0xFFBF, 0xFFFF, 0xDFFF, 0xFFFF, 0xFFFF, 0xFFFF,
    0xFFC0, 0xFFFF, 0xFFFF, 0xFFDF, 0xFF7F, 0xFBDD, 0xF6FF, 0xFF7F, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xF7BD, 0xFFFF, 0xFFFF, 0x8C1D,
    0x1FFF, 0x8E00, 0xFFFF, 0xFFFF, 0xFFFF, 0xEFFF, 0xFFBF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xDFFF, 0xEFFF, 0xBFEF, 0xFFBF, 0x7EFF,
    0xFFFF, 0xFFEF, 0xFFDF, 0xFFDF, 0x7, 0xFB40, 0x7FFF, 0xFFBF, 0xFDFF, 0xFFFF, 0xFFEF, 0xFFFF, 0xFFFF, 0xFFDF, 0xFFFF, 0xFFBF,
    0x7FFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x1FDF, 0xFF80, 0x1FFF, 0x0, 0xF000, 0xFFFF,
    0xFFFF, 0x7, 0xFFD0, 0xFFFF, 0xFFFF, 0x3, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xFFE0, 0xFFFF, 0xF, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xFFF0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xFFFE, 0xFF, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xF000, 0xFFFF, 0xFFFF, 0xFFFF, 0x3FFF, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0xF7DC, 0xFFB6, 0xF7FF, 0xEFFF, 0xFDFF, 0xFEFF, 0xFFFF, 0xFFBF, 0xBFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x83FF,
    0x7, 0xBE80, 0x7D, 0xFF80, 0xFFFF, 0xFFFF, 0xFFFF, 0xF7FF, 0xBFFF, 0xFFFF, 0xFDFF, 0xFBFF, 0xFFFF, 0xFFFF, 0xFEFF, 0xFFFB,
    0xFFFF, 0xFFFF, 0xFFFF, 0x6FFF, 0xFFFB, 0xFFFF, 0x7FFF, 0x7FEF, 0xFED7, 0xFFFF, 0xFFFF, 0xFFFF, 0xF6FF, 0xF6FE, 0xFFEF, 0xFFFD,
    0xF7FF, 0xFFFF, 0xFFBF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFBB, 0xBDFF, 0x7FEF, 0xFFDB, 0xFFFF, 0xFBDE, 0x1, 0x0,
    0xFFE0, 0xFFFF, 0xFFFF, 0xFBFF, 0xF7FF, 0xFF7F, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFE, 0x1FF, 0xE000, 0xFFFF, 0xFFFF, 0x3FFF,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xC000, 0xFFFF, 0xFFF, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0xF000, 0x3FFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x7FFF, 0x0, 0xF0F0, 0xFFFF, 0xFFFF, 0xFFCF, 0x7F, 0x0, 0x0, 0x0,
    0x0, 0xFE00, 0xEFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFBEF, 0xFEFF, 0xFDFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFD,
    0xFBFE, 0xEFFF, 0xBFFF, 0x7DFF, 0x3FE, 0x0, 0x0, 0x0, 0xFC00, 0x7FF, 0x0, 0x8000, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFB,
};
static const u64 driver_sum = 0xAE98A96F8DC60116u;
static const u16 driver_taken_out[] = { 0x10DA, 0x10DC, 0x10DE, 0x10E0, 0x1160, 0x1162, 0x1164, 0x1166, 0x1168, 0x116A, 0x1BFE, 0x1C00, 0x2ECA, 0x2ECC };
static u32 run_1000(void)
{
    cpu->cycles -= 0; PC = 0x1000; step_any();
    return 0x1000;
}
static u32 run_1004(void)
{
    { D(0) = 0x0u; }   /* 1004: 7000 */
    { const u32 v = D(0); D(1) = v; }   /* 1006: 2200 */
    { const u32 v = D(0); D(2) = v; }   /* 1008: 2400 */
    { const u32 v = D(0); D(3) = v; }   /* 100A: 2600 */
    { const u32 v = D(0); D(4) = v; }   /* 100C: 2800 */
    { const u32 v = D(0); D(5) = v; }   /* 100E: 2a00 */
    { const u32 v = D(0); D(6) = v; }   /* 1010: 2c00 */
    { const u32 v = D(0); D(7) = v; }   /* 1012: 2e00 */
    { const u32 v = D(0); A(0) = (u32)(s32)(s32)v; }   /* 1014: 2040 */
    { const u32 v = D(0); A(1) = (u32)(s32)(s32)v; }   /* 1016: 2240 */
    { const u32 v = D(0); A(2) = (u32)(s32)(s32)v; }   /* 1018: 2440 */
    { const u32 v = D(0); A(3) = (u32)(s32)(s32)v; }   /* 101A: 2640 */
    { const u32 v = D(0); A(4) = (u32)(s32)(s32)v; }   /* 101C: 2840 */
    { cpu->cycles -= 58; PC = 0x1080; }   /* 101E: 6060 */
    return 0x101E;
}
static u32 run_1080(void)
{
    { const u32 v = 0x100000u; A(5) = (u32)(s32)(s32)v; }   /* 1080: 2a7c00100000 */
    { const u32 v = 0x7000u; A(6) = (u32)(s32)(s32)v; }   /* 1086: 2c7c00007000 */
    { const u32 v = 0xA000u; A(7) = (u32)(s32)(s32)v; }   /* 108C: 2e7c0000a000 */
    { A(7) -= 4; PUT32(A(7), 0x1096u); cpu->cycles -= 54; PC = 0x3EF8; }   /* 1092: 61002e64 */
    return 0x1092;
}
static u32 run_1096(void)
{
    { A(7) -= 4; PUT32(A(7), 0x109Au); cpu->cycles -= 18; PC = 0x4048; }   /* 1096: 61002fb0 */
    return 0x1096;
}
static u32 run_109A(void)
{
    { const u32 b = 0x53454741u; const u32 v = GET32(0x67EEu); const u32 r = (u32)(v - b); N = r >> 31 & 1; Z = r == 0; V = ((v ^ b) & (v ^ r)) >> 31 & 1; C = v < b; }   /* 109A: 0cb953454741000067ee */
    { cpu->cycles -= 38; PC = !Z ? 0x1000 : 0x10A8; }   /* 10A4: 6600ff5a */
    return 0x10A4;
}
static u32 run_10A8(void)
{
    { const u32 v = 0x2u; const u32 to = A(5) + 1024; PUT8(to, v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 10A8: 1b7c00020400 */
    { A(7) -= 4; PUT32(A(7), 0x10B2u); cpu->cycles -= 34; PC = 0x1842; }   /* 10AE: 61000792 */
    return 0x10AE;
}
static u32 run_10B2(void)
{
    { A(7) -= 4; PUT32(A(7), 0x10B6u); cpu->cycles -= 18; PC = 0x1894; }   /* 10B2: 610007e0 */
    return 0x10B2;
}
static u32 run_10B6(void)
{
    cpu->cycles -= 0; PC = 0x10B6; step_any();
    return 0x10B6;
}
static u32 run_10BA(void)
{
    { const u32 a = A(6) + 6236; const u32 v = GET16(a), b = 2; const u32 r = (u16)(v + b); PUT16(a, r); }   /* 10BA: 546e185c */
    { const u32 a = A(6) + 6212; const u32 v = GET16(a), b = 1; const u32 r = (u16)(v + b); X = r < v; PUT16(a, r); cpu->cycles -= 32; PC = 0x10C2; }   /* 10BE: 526e1844 */
    return 0x10BE;
}
static u32 run_10C2(void)
{
    { D(0) = 0x0u; }   /* 10C2: 7000 */
    { const u32 a = A(6) + 6210; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 10C4: 102e1842 */
    { const u32 a = A(6) + 6208; const u32 b = GET8(a), v = (u8)D(0); const u32 r = (u8)(v - b); Z = r == 0; }   /* 10C8: b02e1840 */
    { cpu->cycles -= 38; PC = !(!Z) ? 0x10D6 : 0x10D0; }   /* 10CC: 67000008 */
    return 0x10CC;
}
static u32 run_10D0(void)
{
    { A(7) -= 4; PUT32(A(7), 0x10D4u); cpu->cycles -= 18; PC = 0x2EB0; }   /* 10D0: 61001dde */
    return 0x10D0;
}
static u32 run_10D4(void)
{
    { cpu->cycles -= 6; PC = 0x10C2; }   /* 10D4: 60ec */
    return 0x10D4;
}
static u32 run_10D6(void)
{
    { A(7) -= 4; PUT32(A(7), 0x10DAu); cpu->cycles -= 18; PC = 0x1170; }   /* 10D6: 61000098 */
    return 0x10D6;
}
static u32 run_10DA(void)
{
    {  }   /* 10DA: 4e71 */
    {  }   /* 10DC: 4e71 */
    {  }   /* 10DE: 4e71 */
    {  }   /* 10E0: 4e71 */
    { const u32 v = 0x700u; A(0) = (u32)(s32)(s32)v; }   /* 10E2: 207c00000700 */
    { D(7) = 0x7u; cpu->cycles -= 32; PC = 0x10EA; }   /* 10E8: 7e07 */
    return 0x10E8;
}
static u32 run_10EA(void)
{
    { const u32 a = A(0); const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); Z = v == 0; }   /* 10EA: 1010 */
    { cpu->cycles -= 18; PC = !(!Z) ? 0x1110 : 0x10F0; }   /* 10EC: 67000022 */
    return 0x10EC;
}
static u32 run_10F0(void)
{
    { const u32 a = A(0); const u32 v = GET32(a); const u32 to = A(7) -= 4; PUT32(to, v); }   /* 10F0: 2f10 */
    { u32 a = A(7); a -= 4; PUT32(a, A(0)); a -= 4; PUT32(a, D(7)); A(7) = a; }   /* 10F2: 48e70180 */
    { A(7) -= 4; PUT32(A(7), 0x10FAu); cpu->cycles -= 62; PC = 0x1BB0; }   /* 10F6: 61000ab8 */
    return 0x10F6;
}
static u32 run_10FA(void)
{
    { u32 a = A(7); D(7) = GET32(a); a += 4; A(0) = GET32(a); a += 4; A(7) = a; }   /* 10FA: 4cdf0180 */
    { const u32 a = A(7); A(7) += 4; const u32 v = GET32(a); D(0) = v; }   /* 10FE: 201f */
    { const u32 a = A(0); const u32 b = GET32(a), v = D(0); const u32 r = (u32)(v - b); Z = r == 0; }   /* 1100: b090 */
    { cpu->cycles -= 54; PC = !(!Z) ? 0x110C : 0x1104; }   /* 1102: 6708 */
    return 0x1102;
}
static u32 run_1104(void)
{
    { const u32 v = GET8(0x416u), b = 1u << 3; PUT8(0x416u, v | b); }   /* 1104: 08f800030416 */
    { cpu->cycles -= 26; PC = 0x1110; }   /* 110A: 6004 */
    return 0x110A;
}
static u32 run_110C(void)
{
    { const u32 v = 0x0u; const u32 to = A(0); PUT16(to, v); cpu->cycles -= 12; PC = 0x1110; }   /* 110C: 30bc0000 */
    return 0x110C;
}
static u32 run_1110(void)
{
    { const u32 a = A(0) + 16; A(0) = a; }   /* 1110: 41e80010 */
    { cpu->cycles -= 18; PC = 0x1118; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x10EA; } }   /* 1114: 51cfffd4 */
    return 0x1114;
}
static u32 run_1118(void)
{
    { const u32 b = 0x7Fu; const u32 v = GET8(0x4E0u); const u32 r = v & b; PUT8(0x4E0u, r); }   /* 1118: 0238007f04e0 */
    { const u32 a = A(5) + 1056; const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 111E: 302d0420 */
    { const u32 b = (u8)D(0), v = (u8)D(0); const u32 r = (u8)(v + b); N = r >> 7 & 1; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 1122: d000 */
    { cpu->cycles -= 46; PC = !N ? 0x10BA : 0x1128; }   /* 1124: 6a00ff94 */
    return 0x1124;
}
static u32 run_1128(void)
{
    { const u32 v = 0x4Eu; const u32 to = A(5) + 1048; PUT16(to, v); }   /* 1128: 3b7c004e0418 */
    { const u32 v = 0x40u; const u32 to = A(5) + 1058; PUT16(to, v); }   /* 112E: 3b7c00400422 */
    { const u32 a = A(6) + 6183; const u32 v = GET8(a), b = 1; const u32 r = (u8)(v + b); X = r < v; PUT8(a, r); }   /* 1134: 522e1827 */
    { A(7) -= 4; PUT32(A(7), 0x113Cu); cpu->cycles -= 66; PC = 0x2798; }   /* 1138: 6100165e */
    return 0x1138;
}
static u32 run_113C(void)
{
    { A(7) -= 4; PUT32(A(7), 0x1140u); cpu->cycles -= 18; PC = 0x1562; }   /* 113C: 61000424 */
    return 0x113C;
}
static u32 run_1140(void)
{
    { const u32 a = A(6) + 6183; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 1140: 102e1827 */
    { const u32 b = 0x1u; const u32 v = (u8)D(0); const u32 r = v & b; Z = r == 0; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 1144: 02000001 */
    { cpu->cycles -= 30; PC = !Z ? 0x1160 : 0x114C; }   /* 1148: 66000016 */
    return 0x1148;
}
static u32 run_114C(void)
{
    { A(7) -= 4; PUT32(A(7), 0x1150u); cpu->cycles -= 18; PC = 0x12FC; }   /* 114C: 610001ae */
    return 0x114C;
}
static u32 run_1150(void)
{
    { const u32 v = GET8(0x483u); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 1150: 10380483 */
    { const u32 a = A(6) + 6193; const u32 b = GET8(a), v = (u8)D(0); const u32 r = (u8)(v - b); Z = r == 0; }   /* 1154: b02e1831 */
    { cpu->cycles -= 34; PC = !(!Z) ? 0x1160 : 0x115C; }   /* 1158: 67000006 */
    return 0x1158;
}
static u32 run_115C(void)
{
    { A(7) -= 4; PUT32(A(7), 0x1160u); cpu->cycles -= 18; PC = 0x12A2; }   /* 115C: 61000144 */
    return 0x115C;
}
static u32 run_1160(void)
{
    {  }   /* 1160: 4e71 */
    {  }   /* 1162: 4e71 */
    {  }   /* 1164: 4e71 */
    {  }   /* 1166: 4e71 */
    {  }   /* 1168: 4e71 */
    {  }   /* 116A: 4e71 */
    { cpu->cycles -= 34; PC = 0x10BA; }   /* 116C: 6000ff4c */
    return 0x116C;
}
static u32 run_1170(void)
{
    { const u32 a = A(6) + 8192; A(2) = a; }   /* 1170: 45ee2000 */
    { const u32 a = A(6) + 6250; const u32 v = GET16(a); D(4) = (D(4) & 0xFFFF0000u) | (v); cpu->cycles -= 20; PC = 0x1178; }   /* 1174: 382e186a */
    return 0x1174;
}
static u32 run_1178(void)
{
    { const u32 a = A(6) + 6248; const u32 b = GET16(a), v = (u16)D(4); const u32 r = (u16)(v - b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ b) & (v ^ r)) >> 15 & 1; C = v < b; }   /* 1178: b86e1868 */
    { cpu->cycles -= 22; PC = !(!Z) ? 0x11A0 : 0x1180; }   /* 117C: 67000022 */
    return 0x117C;
}
static u32 run_1180(void)
{
    { const u32 a = A(5) + 1028; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 1180: 102d0404 */
    { const u32 b = 0x10u; const u32 v = (u8)D(0); const u32 r = v & b; N = r >> 7 & 1; Z = r == 0; V = 0; C = 0; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 1184: 02000010 */
    { cpu->cycles -= 30; PC = !Z ? 0x11A0 : 0x118C; }   /* 1188: 66000016 */
    return 0x1188;
}
static u32 run_118C(void)
{
    { const u32 a = A(2) + 0 + (u32)(s32)(s16)D(4); const u32 v = GET8(a); const u32 to = A(5) + 1031; PUT8(to, v); }   /* 118C: 1b7240000407 */
    { const u32 v = (u16)D(4), b = 1; const u32 r = (u16)(v + b); X = r < v; D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 1192: 5244 */
    { const u32 b = 0x3FFu; const u32 v = (u16)D(4); const u32 r = v & b; D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 1194: 024403ff */
    { const u32 v = (u16)D(4); const u32 to = A(6) + 6250; PUT16(to, v); }   /* 1198: 3d44186a */
    { cpu->cycles -= 56; PC = 0x1178; }   /* 119C: 6000ffda */
    return 0x119C;
}
static u32 run_11A0(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 11A0: 4e75 */
    return 0x11A0;
}
static u32 run_12A2(void)
{
    { const u32 v = (u8)D(0); const u32 to = A(6) + 6193; PUT8(to, v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 12A2: 1d401831 */
    { cpu->cycles -= 18; PC = !(!N) ? 0x12AC : 0x12A8; }   /* 12A6: 6b04 */
    return 0x12A6;
}
static u32 run_12A8(void)
{
    { A(7) -= 4; PUT32(A(7), 0x12ACu); cpu->cycles -= 18; PC = 0x12B2; }   /* 12A8: 61000008 */
    return 0x12A8;
}
static u32 run_12AC(void)
{
    { A(7) -= 4; PUT32(A(7), 0x12B0u); cpu->cycles -= 18; PC = 0x12D8; }   /* 12AC: 6100002a */
    return 0x12AC;
}
static u32 run_12B0(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 12B0: 4e75 */
    return 0x12B0;
}
static u32 run_12B2(void)
{
    { A(7) -= 4; PUT32(A(7), 0x12B6u); cpu->cycles -= 18; PC = 0x1982; }   /* 12B2: 610006ce */
    return 0x12B2;
}
static u32 run_12B6(void)
{
    { D(4) = 0x0u; }   /* 12B6: 7800 */
    { const u32 a = A(6) + 4096; A(4) = a; }   /* 12B8: 49ee1000 */
    { D(7) = 0x1Fu; cpu->cycles -= 16; PC = 0x12BE; }   /* 12BC: 7e1f */
    return 0x12BC;
}
static u32 run_12BE(void)
{
    { const u32 a = A(4) + 6 + (u32)(s32)(s16)D(4); const u32 v = GET16(a); D(5) = (D(5) & 0xFFFF0000u) | (v); }   /* 12BE: 3a344006 */
    { const u32 a = A(4) + 4 + (u32)(s32)(s16)D(4); const u32 v = GET8(a); D(6) = (D(6) & 0xFFFFFF00u) | (v); }   /* 12C2: 1c344004 */
    { const u32 v = (u16)D(4); const u32 r = v >> 1, c = v >> 0 & 1; D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 12C6: e24c */
    { const u32 v = (u8)D(6); const u32 to = A(5) + 22 + (u32)(s32)(s16)D(4); PUT8(to, v); }   /* 12C8: 1b864016 */
    { const u32 b = (u16)D(4), v = (u16)D(4); const u32 r = (u16)(v + b); D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 12CC: d844 */
    { const u32 b = 0x40u; const u32 v = (u16)D(4); const u32 r = (u16)(v + b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 15 & 1; C = r < v; X = r < v; D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 12CE: 06440040 */
    { cpu->cycles -= 72; PC = 0x12D6; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x12BE; } }   /* 12D2: 51cfffea */
    return 0x12D2;
}
static u32 run_12D6(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 12D6: 4e75 */
    return 0x12D6;
}
static u32 run_12D8(void)
{
    { D(4) = 0x0u; }   /* 12D8: 7800 */
    { D(7) = 0x11u; cpu->cycles -= 8; PC = 0x12DC; }   /* 12DA: 7e11 */
    return 0x12DA;
}
static u32 run_12DC(void)
{
    { const u32 b = 0xE0E0u; const u32 a = A(5) + 22 + (u32)(s32)(s16)D(4); const u32 v = GET16(a); const u32 r = v & b; PUT16(a, r); }   /* 12DC: 0275e0e04016 */
    { const u32 b = 0x20u; const u32 v = (u16)D(4); const u32 r = (u16)(v + b); D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 12E2: 06440020 */
    { cpu->cycles -= 40; PC = 0x12EA; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x12DC; } }   /* 12E6: 51cffff4 */
    return 0x12E6;
}
static u32 run_12EA(void)
{
    { D(7) = 0xDu; cpu->cycles -= 4; PC = 0x12EC; }   /* 12EA: 7e0d */
    return 0x12EA;
}
static u32 run_12EC(void)
{
    { const u32 b = 0xE0u; const u32 a = A(5) + 22 + (u32)(s32)(s16)D(4); const u32 v = GET8(a); const u32 r = v & b; PUT8(a, r); }   /* 12EC: 023500e04016 */
    { const u32 b = 0x20u; const u32 v = (u16)D(4); const u32 r = (u16)(v + b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 15 & 1; C = r < v; X = r < v; D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 12F2: 06440020 */
    { cpu->cycles -= 40; PC = 0x12FA; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x12EC; } }   /* 12F6: 51cffff4 */
    return 0x12F6;
}
static u32 run_12FA(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 12FA: 4e75 */
    return 0x12FA;
}
static u32 run_12FC(void)
{
    { const u32 a = A(6) + 6183; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 12FC: 102e1827 */
    { const u32 b = 0x3u; const u32 v = (u8)D(0); const u32 r = v & b; N = r >> 7 & 1; Z = r == 0; V = 0; C = 0; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 1300: 02000003 */
    { cpu->cycles -= 30; PC = !Z ? 0x1560 : 0x1308; }   /* 1304: 6600025a */
    return 0x1304;
}
static u32 run_1308(void)
{
    { D(7) = 0x0u; }   /* 1308: 7e00 */
    { const u32 a = A(6) + 6192; const u32 v = GET8(a); D(7) = (D(7) & 0xFFFFFF00u) | (v); }   /* 130A: 1e2e1830 */
    { const u32 a = A(6) + 6194; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 130E: 102e1832 */
    { cpu->cycles -= 38; PC = !(!Z) ? 0x1560 : 0x1316; }   /* 1312: 6700024c */
    return 0x1312;
}
static u32 run_1316(void)
{
    { D(7) = 0xFu; }   /* 1316: 7e0f */
    { const u32 a = A(5) + 23; A(0) = a; cpu->cycles -= 12; PC = 0x131C; }   /* 1318: 41ed0017 */
    return 0x1318;
}
static u32 run_131C(void)
{
    { const u32 a = A(0); const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 131C: 1210 */
    { const u32 b = 0xE0u; const u32 v = (u8)D(1); const u32 r = v & b; Z = r == 0; D(1) = (D(1) & 0xFFFFFF00u) | (r); }   /* 131E: 020100e0 */
    { cpu->cycles -= 22; PC = !(!Z) ? 0x1328 : 0x1324; }   /* 1322: 6704 */
    return 0x1322;
}
static u32 run_1324(void)
{
    { const u32 b = 0x20u; const u32 a = A(0); const u32 v = GET8(a); const u32 r = (u8)(v - b); PUT8(a, r); cpu->cycles -= 16; PC = 0x1328; }   /* 1324: 04100020 */
    return 0x1324;
}
static u32 run_1328(void)
{
    { const u32 a = A(0) + 32; A(0) = a; }   /* 1328: 41e80020 */
    { cpu->cycles -= 18; PC = 0x1330; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x131C; } }   /* 132C: 51cfffee */
    return 0x132C;
}
static u32 run_1330(void)
{
    { const u32 a = A(6) + 6194; const u32 v = GET8(a), b = 1; const u32 r = (u8)(v - b); N = r >> 7 & 1; Z = r == 0; V = ((v ^ b) & (v ^ r)) >> 7 & 1; C = v < b; X = v < b; PUT8(a, r); }   /* 1330: 532e1832 */
    { cpu->cycles -= 26; PC = !Z ? 0x1560 : 0x1338; }   /* 1334: 6600022a */
    return 0x1334;
}
static u32 run_1338(void)
{
    { const u32 a = A(5) + 2048; A(0) = a; }   /* 1338: 41ed0800 */
    { D(0) = 0x0u; }   /* 133C: 7000 */
    { const u32 v = 0x5u; D(7) = (D(7) & 0xFFFF0000u) | (v); cpu->cycles -= 20; PC = 0x1342; }   /* 133E: 3e3c0005 */
    return 0x133E;
}
static u32 run_1342(void)
{
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1342: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1344: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1346: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1348: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 134A: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 134C: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 134E: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1350: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1352: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1354: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1356: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1358: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 135A: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 135C: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 135E: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1360: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1362: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1364: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1366: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1368: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 136A: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 136C: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 136E: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); cpu->cycles -= 288; PC = 0x1372; }   /* 1370: 20c0 */
    return 0x1370;
}
static u32 run_1372(void)
{
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1372: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1374: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1376: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1378: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 137A: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 137C: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 137E: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1380: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1382: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1384: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1386: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1388: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 138A: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 138C: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 138E: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1390: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1392: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1394: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1396: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1398: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 139A: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 139C: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 139E: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); cpu->cycles -= 288; PC = 0x13A2; }   /* 13A0: 20c0 */
    return 0x13A0;
}
static u32 run_13A2(void)
{
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 13A2: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 13A4: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 13A6: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 13A8: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 13AA: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 13AC: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 13AE: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 13B0: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 13B2: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 13B4: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 13B6: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 13B8: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 13BA: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 13BC: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 13BE: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 13C0: 20c0 */
    { cpu->cycles -= 202; PC = 0x13C6; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x1342; } }   /* 13C2: 51cfff7e */
    return 0x13C2;
}
static u32 run_13C6(void)
{
    { const u32 a = A(6) + 6232; const u32 v = GET32(a); A(0) = (u32)(s32)(s32)v; }   /* 13C6: 206e1858 */
    { const u32 a = A(6) + 6224; const u32 v = GET32(a); A(2) = (u32)(s32)(s32)v; }   /* 13CA: 246e1850 */
    { const u32 a = A(6) + 6228; const u32 v = GET32(a); D(3) = v; }   /* 13CE: 262e1854 */
    { const u32 v = 0x60006000u; D(0) = v; }   /* 13D2: 203c60006000 */
    { const u32 v = D(3); const u32 r = v >> 4, c = v >> 3 & 1; Z = r == 0; D(3) = r; }   /* 13D8: e88b */
    { cpu->cycles -= 80; PC = !(!Z) ? 0x13EE : 0x13DC; }   /* 13DA: 6712 */
    return 0x13DA;
}
static u32 run_13DC(void)
{
    { const u32 v = (u16)D(3), b = 1; const u32 r = (u16)(v - b); D(3) = (D(3) & 0xFFFF0000u) | (r); }   /* 13DC: 5343 */
    { const u32 v = (u16)D(3); D(3) = (D(3) & 0xFFFF0000u) | (v); Z = v == 0; }   /* 13DE: 3603 */
    { cpu->cycles -= 14; PC = !(!Z) ? 0x13EE : 0x13E2; }   /* 13E0: 670c */
    return 0x13E0;
}
static u32 run_13E2(void)
{
    { const u32 v = D(0); const u32 to = A(2); A(2) += 4; PUT32(to, v); }   /* 13E2: 24c0 */
    { const u32 v = D(0); const u32 to = A(2); A(2) += 4; PUT32(to, v); }   /* 13E4: 24c0 */
    { const u32 v = D(0); const u32 to = A(2); A(2) += 4; PUT32(to, v); }   /* 13E6: 24c0 */
    { const u32 v = D(0); const u32 to = A(2); A(2) += 4; PUT32(to, v); }   /* 13E8: 24c0 */
    { cpu->cycles -= 58; PC = 0x13EE; if (!(!(1))) { const u32 n = D(3) - 1 & 0xFFFF; D(3) = (D(3) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x13E2; } }   /* 13EA: 51cbfff6 */
    return 0x13EA;
}
static u32 run_13EE(void)
{
    { const u32 a = A(0) + 35; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 13EE: 10280023 */
    { const u32 v = (u8)D(0); PUT8(0x484u, v); }   /* 13F2: 11c00484 */
    { const u32 b = 0x40u; const u32 v = (u8)D(0); const u32 r = (u8)(v - b); C = v < b; }   /* 13F6: 0c000040 */
    { cpu->cycles -= 38; PC = !(!C) ? 0x140A : 0x13FC; }   /* 13FA: 650e */
    return 0x13FA;
}
static u32 run_13FC(void)
{
    { const u32 a = A(0) + 36; const u32 v = GET8(a); PUT8(0x486u, v); }   /* 13FC: 11e800240486 */
    { const u32 a = A(0) + 37; const u32 v = GET8(a); PUT8(0x487u, v); }   /* 1402: 11e800250487 */
    { cpu->cycles -= 46; PC = 0x1410; }   /* 1408: 6006 */
    return 0x1408;
}
static u32 run_140A(void)
{
    { const u32 a = A(0) + 36; const u32 v = GET8(a); PUT8(0x485u, v); cpu->cycles -= 20; PC = 0x1410; }   /* 140A: 11e800240485 */
    return 0x140A;
}
static u32 run_1410(void)
{
    { const u32 a = A(5) + 3776; A(2) = a; }   /* 1410: 45ed0ec0 */
    { D(0) = 0x0u; }   /* 1414: 7000 */
    { const u32 v = D(0); const u32 to = A(2); A(2) += 4; PUT32(to, v); }   /* 1416: 24c0 */
    { const u32 v = D(0); const u32 to = A(2); A(2) += 4; PUT32(to, v); }   /* 1418: 24c0 */
    { const u32 v = D(0); const u32 to = A(2); A(2) += 4; PUT32(to, v); }   /* 141A: 24c0 */
    { const u32 v = D(0); const u32 to = A(2); A(2) += 4; PUT32(to, v); }   /* 141C: 24c0 */
    { const u32 v = D(0); const u32 to = A(2); A(2) += 4; PUT32(to, v); }   /* 141E: 24c0 */
    { const u32 v = D(0); const u32 to = A(2); A(2) += 4; PUT32(to, v); }   /* 1420: 24c0 */
    { const u32 v = D(0); const u32 to = A(2); A(2) += 4; PUT32(to, v); }   /* 1422: 24c0 */
    { const u32 v = D(0); const u32 to = A(2); A(2) += 4; PUT32(to, v); }   /* 1424: 24c0 */
    { const u32 a = A(6) + 6224; const u32 v = GET32(a); D(5) = v; }   /* 1426: 2a2e1850 */
    { const u32 a = A(0) + 32; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 142A: 10280020 */
    { const u32 b = 0x3u; const u32 v = (u16)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 142E: 02400003 */
    { const u32 v = (u16)D(0); const u32 r = (u16)(v << 7), c = v >> 9 & 1; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 1432: ef48 */
    { const u32 v = D(5); const u32 r = (u32)(v << 3), c = v >> 29 & 1; X = c; D(5) = r; }   /* 1434: e78d */
    { const u32 v = D(5) << 16 | D(5) >> 16; D(5) = v; }   /* 1436: 4845 */
    { const u32 b = (u16)D(5), v = (u16)D(0); const u32 r = v | b; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 1438: 8045 */
    { const u32 v = (u16)D(0); const u32 to = A(5) + 1026; PUT16(to, v); }   /* 143A: 3b400402 */
    { const u32 v = (u16)D(0); const u32 to = A(6) + 6152; PUT16(to, v); }   /* 143E: 3d401808 */
    { const u32 a = A(0) + 64; A(2) = a; }   /* 1442: 45e80040 */
    { const u32 a = A(5) + 1792; A(3) = a; }   /* 1446: 47ed0700 */
    { const u32 v = 0x4u; D(7) = (D(7) & 0xFFFF0000u) | (v); cpu->cycles -= 232; PC = 0x144E; }   /* 144A: 3e3c0004 */
    return 0x144A;
}
static u32 run_144E(void)
{
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 144E: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 1450: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 1452: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 1454: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 1456: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 1458: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 145A: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 145C: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 145E: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 1460: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 1462: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 1464: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 1466: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 1468: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 146A: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 146C: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 146E: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 1470: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 1472: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 1474: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 1476: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 1478: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 147A: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); cpu->cycles -= 480; PC = 0x147E; }   /* 147C: 26da */
    return 0x147C;
}
static u32 run_147E(void)
{
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 147E: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 1480: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 1482: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 1484: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 1486: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 1488: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 148A: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 148C: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 148E: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 1490: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 1492: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 1494: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 1496: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 1498: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 149A: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 149C: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 149E: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 14A0: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 14A2: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 14A4: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 14A6: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 14A8: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 14AA: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); cpu->cycles -= 480; PC = 0x14AE; }   /* 14AC: 26da */
    return 0x14AC;
}
static u32 run_14AE(void)
{
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 14AE: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 14B0: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 14B2: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 14B4: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 14B6: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 14B8: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 14BA: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 14BC: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 14BE: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 14C0: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 14C2: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 14C4: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 14C6: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 14C8: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 14CA: 26da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(3); A(3) += 4; PUT32(to, v); }   /* 14CC: 26da */
    { cpu->cycles -= 330; PC = 0x14D2; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x144E; } }   /* 14CE: 51cfff7e */
    return 0x14CE;
}
static u32 run_14D2(void)
{
    { D(4) = 0x0u; }   /* 14D2: 7800 */
    { const u32 a = A(0) + 33; const u32 v = GET8(a); D(4) = (D(4) & 0xFFFFFF00u) | (v); }   /* 14D4: 18280021 */
    { const u32 a = A(0) + 32; const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 14D8: 14280020 */
    { const u32 v = 0x4000u; D(3) = v; }   /* 14DC: 263c00004000 */
    { const u32 b = 0x3u; const u32 v = (u16)D(2); const u32 r = v & b; N = r >> 15 & 1; Z = r == 0; V = 0; C = 0; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 14E2: 02420003 */
    { cpu->cycles -= 54; PC = !(!Z) ? 0x14EA : 0x14E8; }   /* 14E6: 6702 */
    return 0x14E6;
}
static u32 run_14E8(void)
{
    cpu->cycles -= 0; PC = 0x14E8; step_any();
    return 0x14E8;
}
static u32 run_14EA(void)
{
    { const u32 v = D(5) << 16 | D(5) >> 16; D(5) = v; }   /* 14EA: 4845 */
    { const u32 v = D(5); const u32 r = v >> 3, c = v >> 2 & 1; D(5) = r; }   /* 14EC: e68d */
    { const u32 b = D(3), v = D(5); const u32 r = (u32)(v + b); D(5) = r; }   /* 14EE: da83 */
    { const u32 v = D(5); const u32 to = A(6) + 6148; PUT32(to, v); }   /* 14F0: 2d451804 */
    { const u32 v = D(5); A(0) = (u32)(s32)(s32)v; }   /* 14F4: 2045 */
    { D(0) = 0x0u; }   /* 14F6: 7000 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 14F8: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 14FA: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 14FC: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 14FE: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1500: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1502: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1504: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1506: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1508: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 150A: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 150C: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 150E: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1510: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1512: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1514: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1516: 20c0 */
    { D(0) = 0x0u; }   /* 1518: 7000 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); cpu->cycles -= 244; PC = 0x151C; }   /* 151A: d040 */
    return 0x151A;
}
static u32 run_151C(void)
{
    { const u32 b = (u16)D(4), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 151C: d044 */
    { const u32 b = (u16)D(4), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 151E: d044 */
    { const u32 b = (u16)D(4), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 1520: d044 */
    { const u32 b = (u16)D(4), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 1522: d044 */
    { const u32 b = (u16)D(4), v = (u16)D(0); const u32 r = (u16)(v + b); X = r < v; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 1524: d044 */
    { const u32 v = D(0); D(4) = v; Z = v == 0; }   /* 1526: 2800 */
    { cpu->cycles -= 30; PC = !(!Z) ? 0x1558 : 0x152A; }   /* 1528: 672e */
    return 0x1528;
}
static u32 run_152A(void)
{
    { const u32 b = (u16)D(4), v = (u16)D(4); const u32 r = (u16)(v + b); D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 152A: d844 */
    { const u32 b = (u16)D(4), v = (u16)D(4); const u32 r = (u16)(v + b); D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 152C: d844 */
    { const u32 b = (u16)D(4), v = (u16)D(4); const u32 r = (u16)(v + b); D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 152E: d844 */
    { const u32 b = (u16)D(4), v = (u16)D(4); const u32 r = (u16)(v + b); D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 1530: d844 */
    { const u32 v = (u16)D(4), b = 1; const u32 r = (u16)(v - b); X = v < b; D(4) = (D(4) & 0xFFFF0000u) | (r); cpu->cycles -= 20; PC = 0x1534; }   /* 1532: 5344 */
    return 0x1532;
}
static u32 run_1534(void)
{
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1534: 20da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1536: 20da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1538: 20da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 153A: 20da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 153C: 20da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 153E: 20da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1540: 20da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1542: 20da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1544: 20da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1546: 20da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1548: 20da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 154A: 20da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 154C: 20da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 154E: 20da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1550: 20da */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1552: 20da */
    { cpu->cycles -= 330; PC = 0x1558; if (!(!(1))) { const u32 n = D(4) - 1 & 0xFFFF; D(4) = (D(4) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x1534; } }   /* 1554: 51ccffde */
    return 0x1554;
}
static u32 run_1558(void)
{
    { const u32 v = A(2); const u32 to = A(6) + 6188; PUT32(to, v); }   /* 1558: 2d4a182c */
    { cpu->cycles -= 24; PC = 0x1982u; }   /* 155C: 4efa0424 */
    return 0x155C;
}
static u32 run_1560(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 1560: 4e75 */
    return 0x1560;
}
static u32 run_1562(void)
{
    { const u32 a = A(6) + 4096; A(4) = a; }   /* 1562: 49ee1000 */
    { u32 a = A(7); a -= 4; PUT32(a, A(5)); a -= 4; PUT32(a, A(4)); A(7) = a; }   /* 1566: 48e7000c */
    { D(7) = 0x1Fu; cpu->cycles -= 36; PC = 0x156C; }   /* 156A: 7e1f */
    return 0x156A;
}
static u32 run_156C(void)
{
    { const u32 a = A(4) + 52; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 156C: 102c0034 */
    { cpu->cycles -= 22; PC = !(!N) ? 0x15C2 : 0x1574; }   /* 1570: 6b000050 */
    return 0x1570;
}
static u32 run_1574(void)
{
    { D(5) = 0x0u; }   /* 1574: 7a00 */
    { const u32 a = A(4) + 2; const u32 v = GET8(a); D(5) = (D(5) & 0xFFFFFF00u) | (v); }   /* 1576: 1a2c0002 */
    { const u32 v = (u16)D(5); const u32 r = (u16)(v << 5), c = v >> 11 & 1; X = c; D(5) = (D(5) & 0xFFFF0000u) | (r); }   /* 157A: eb4d */
    { const u32 a = A(4) + 6; const u32 b = GET16(a), v = (u16)D(5); const u32 r = v | b; D(5) = (D(5) & 0xFFFF0000u) | (r); }   /* 157C: 8a6c0006 */
    { const u32 a = A(6) + 8 + (u32)(s32)(s16)D(5); const u32 v = GET16(a); D(5) = (D(5) & 0xFFFF0000u) | (v); }   /* 1580: 3a365008 */
    { const u32 a = A(4) + 8; const u32 v = GET32(a); D(0) = v; N = v >> 31 & 1; Z = v == 0; V = 0; C = 0; }   /* 1584: 202c0008 */
    { cpu->cycles -= 84; PC = !Z ? 0x1590 : 0x158C; }   /* 1588: 66000006 */
    return 0x1588;
}
static u32 run_158C(void)
{
    { cpu->cycles -= 10; PC = 0x15C2; }   /* 158C: 60000034 */
    return 0x158C;
}
static u32 run_1590(void)
{
    { const u32 v = D(0); A(2) = (u32)(s32)(s32)v; }   /* 1590: 2440 */
    { const u32 a = A(4) + 0; const u32 v = GET8(a), b = 1u << 5; Z = !(v & b); }   /* 1592: 082c00050000 */
    { cpu->cycles -= 30; PC = !(!Z) ? 0x15A0 : 0x159C; }   /* 1598: 67000006 */
    return 0x1598;
}
static u32 run_159C(void)
{
    { A(7) -= 4; PUT32(A(7), 0x15A0u); cpu->cycles -= 18; PC = 0x15D4; }   /* 159C: 61000036 */
    return 0x159C;
}
static u32 run_15A0(void)
{
    { const u32 a = A(4) + 0; const u32 v = GET8(a), b = 1u << 6; Z = !(v & b); }   /* 15A0: 082c00060000 */
    { cpu->cycles -= 26; PC = !(!Z) ? 0x15AE : 0x15AA; }   /* 15A6: 67000006 */
    return 0x15A6;
}
static u32 run_15AA(void)
{
    { A(7) -= 4; PUT32(A(7), 0x15AEu); cpu->cycles -= 18; PC = 0x167A; }   /* 15AA: 610000ce */
    return 0x15AA;
}
static u32 run_15AE(void)
{
    { const u32 a = A(4) + 56; const u32 b = GET16(a), v = (u16)D(5); const u32 r = (u16)(v - b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ b) & (v ^ r)) >> 15 & 1; C = v < b; }   /* 15AE: ba6c0038 */
    { cpu->cycles -= 22; PC = !Z ? 0x15BA : 0x15B6; }   /* 15B2: 66000006 */
    return 0x15B2;
}
static u32 run_15B6(void)
{
    { cpu->cycles -= 10; PC = 0x15C2; }   /* 15B6: 6000000a */
    return 0x15B6;
}
static u32 run_15BA(void)
{
    { const u32 v = (u16)D(5); const u32 to = A(4) + 56; PUT16(to, v); N = v >> 15 & 1; Z = v == 0; V = 0; C = 0; }   /* 15BA: 39450038 */
    { A(7) -= 4; PUT32(A(7), 0x15C2u); cpu->cycles -= 30; PC = 0x3AF6; }   /* 15BE: 61002536 */
    return 0x15BE;
}
static u32 run_15C2(void)
{
    { const u32 b = (u32)(s32)(s16)0x40u; A(4) += b; }   /* 15C2: d8fc0040 */
    { const u32 b = (u32)(s32)(s16)0x20u; A(5) += b; }   /* 15C6: dafc0020 */
    { cpu->cycles -= 34; PC = 0x15CE; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x156C; } }   /* 15CA: 51cfffa0 */
    return 0x15CA;
}
static u32 run_15CE(void)
{
    { u32 a = A(7); A(4) = GET32(a); a += 4; A(5) = GET32(a); a += 4; A(7) = a; }   /* 15CE: 4cdf3000 */
    { cpu->cycles -= 36; PC = GET32(A(7)); A(7) += 4; }   /* 15D2: 4e75 */
    return 0x15D2;
}
static u32 run_15D4(void)
{
    { const u32 a = A(4) + 24; const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); Z = v == 0; }   /* 15D4: 302c0018 */
    { cpu->cycles -= 22; PC = !(!Z) ? 0x15E8 : 0x15DC; }   /* 15D8: 6700000e */
    return 0x15D8;
}
static u32 run_15DC(void)
{
    { const u32 v = (u16)D(0), b = 4; const u32 r = (u16)(v - b); C = v < b; X = v < b; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 15DC: 5940 */
    { cpu->cycles -= 10; PC = !C ? 0x15E2 : 0x15E0; }   /* 15DE: 6402 */
    return 0x15DE;
}
static u32 run_15E0(void)
{
    { D(0) = 0x0u; cpu->cycles -= 4; PC = 0x15E2; }   /* 15E0: 7000 */
    return 0x15E0;
}
static u32 run_15E2(void)
{
    { const u32 v = (u16)D(0); const u32 to = A(4) + 24; PUT16(to, v); N = v >> 15 & 1; Z = v == 0; V = 0; C = 0; }   /* 15E2: 39400018 */
    { cpu->cycles -= 24; PC = GET32(A(7)); A(7) += 4; }   /* 15E6: 4e75 */
    return 0x15E6;
}
static u32 run_15E8(void)
{
    { const u32 a = A(4) + 28; const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 15E8: 302c001c */
    { const u32 v = (u16)D(0), b = 4; const u32 r = (u16)(v - b); N = r >> 15 & 1; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 15EC: 5940 */
    { cpu->cycles -= 26; PC = !N ? 0x1664 : 0x15F2; }   /* 15EE: 6a000074 */
    return 0x15EE;
}
static u32 run_15F2(void)
{
    { const u32 v = (u16)D(0); D(2) = (D(2) & 0xFFFF0000u) | (v); }   /* 15F2: 3400 */
    { const u32 a = A(4) + 26; const u32 b = GET16(a), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 15F4: d06c001a */
    { const u32 v = (u16)D(0); const u32 to = A(4) + 28; PUT16(to, v); }   /* 15F8: 3940001c */
    { D(1) = 0x0u; }   /* 15FC: 7200 */
    { const u32 a = A(4) + 30; const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); Z = v == 0; }   /* 15FE: 302c001e */
    { cpu->cycles -= 50; PC = !(!Z) ? 0x1616 : 0x1604; }   /* 1602: 6712 */
    return 0x1602;
}
static u32 run_1604(void)
{
    { const u32 v = (u16)D(0), b = 1; const u32 r = (u16)(v - b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 1604: 5340 */
    { const u32 v = (u16)D(0); const u32 to = A(4) + 30; PUT16(to, v); }   /* 1606: 3940001e */
    { const u32 a = A(4) + 16; const u32 v = GET32(a); D(1) = v; }   /* 160A: 222c0010 */
    { const u32 v = D(1); const u32 none = 0; const u32 r = (u32)(none - v); D(1) = r; }   /* 160E: 4481 */
    { const u32 v = D(1); const u32 to = A(4) + 16; PUT32(to, v); }   /* 1610: 29410010 */
    { const u32 v = D(1); const u32 none = 0; const u32 r = (u32)(none - v); D(1) = r; cpu->cycles -= 56; PC = 0x1616; }   /* 1614: 4481 */
    return 0x1614;
}
static u32 run_1616(void)
{
    { const u32 a = A(4) + 20; const u32 v = GET32(a); D(6) = v; }   /* 1616: 2c2c0014 */
    { const u32 a = A(4) + 12; const u32 v = GET32(a); D(0) = v; }   /* 161A: 202c000c */
    { const u32 v = (u16)D(2), b = 4; const u32 r = (u16)(v + b); D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 161E: 5842 */
    { const u32 b = 0x3u; const u32 v = (u16)D(2); const u32 r = v & b; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 1620: 02420003 */
    { const u32 b = (u16)D(2), v = (u16)D(2); const u32 r = (u16)(v + b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 15 & 1; C = r < v; X = r < v; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 1624: d442 */
    { const u32 a = 0x1628u + 2 + (u32)(s32)(s16)D(2); cpu->cycles -= 58; PC = a; }   /* 1626: 4efb2002 */
    return 0x1626;
}
static u32 run_162A(void)
{
    { cpu->cycles -= 6; PC = 0x164E; }   /* 162A: 6022 */
    return 0x162A;
}
static u32 run_162C(void)
{
    { cpu->cycles -= 6; PC = 0x1646; }   /* 162C: 6018 */
    return 0x162C;
}
static u32 run_162E(void)
{
    { cpu->cycles -= 6; PC = 0x163C; }   /* 162E: 600c */
    return 0x162E;
}
static u32 run_1630(void)
{
    { const u32 b = D(6), v = D(0); const u32 r = (u32)(v + b); D(0) = r; }   /* 1630: d086 */
    { const u32 b = D(6), v = D(0); const u32 r = (u32)(v + b); D(0) = r; }   /* 1632: d086 */
    { const u32 b = D(6), v = D(0); const u32 r = (u32)(v + b); D(0) = r; }   /* 1634: d086 */
    { const u32 b = D(1), v = D(6); const u32 r = (u32)(v + b); D(6) = r; }   /* 1636: dc81 */
    { const u32 v = D(6); const u32 none = 0; const u32 r = (u32)(none - v); D(6) = r; }   /* 1638: 4486 */
    { cpu->cycles -= 26; PC = 0x1658; }   /* 163A: 601c */
    return 0x163A;
}
static u32 run_163C(void)
{
    { const u32 b = D(6), v = D(0); const u32 r = (u32)(v + b); D(0) = r; }   /* 163C: d086 */
    { const u32 b = D(6), v = D(0); const u32 r = (u32)(v + b); D(0) = r; }   /* 163E: d086 */
    { const u32 b = D(1), v = D(6); const u32 r = (u32)(v + b); D(6) = r; }   /* 1640: dc81 */
    { const u32 v = D(6); const u32 none = 0; const u32 r = (u32)(none - v); D(6) = r; }   /* 1642: 4486 */
    { cpu->cycles -= 22; PC = 0x1656; }   /* 1644: 6010 */
    return 0x1644;
}
static u32 run_1646(void)
{
    { const u32 b = D(6), v = D(0); const u32 r = (u32)(v + b); D(0) = r; }   /* 1646: d086 */
    { const u32 b = D(1), v = D(6); const u32 r = (u32)(v + b); D(6) = r; }   /* 1648: dc81 */
    { const u32 v = D(6); const u32 none = 0; const u32 r = (u32)(none - v); D(6) = r; }   /* 164A: 4486 */
    { cpu->cycles -= 18; PC = 0x1654; }   /* 164C: 6006 */
    return 0x164C;
}
static u32 run_164E(void)
{
    { const u32 b = D(1), v = D(6); const u32 r = (u32)(v + b); D(6) = r; }   /* 164E: dc81 */
    { const u32 v = D(6); const u32 none = 0; const u32 r = (u32)(none - v); D(6) = r; }   /* 1650: 4486 */
    { const u32 b = D(6), v = D(0); const u32 r = (u32)(v + b); D(0) = r; cpu->cycles -= 12; PC = 0x1654; }   /* 1652: d086 */
    return 0x1652;
}
static u32 run_1654(void)
{
    { const u32 b = D(6), v = D(0); const u32 r = (u32)(v + b); D(0) = r; cpu->cycles -= 4; PC = 0x1656; }   /* 1654: d086 */
    return 0x1654;
}
static u32 run_1656(void)
{
    { const u32 b = D(6), v = D(0); const u32 r = (u32)(v + b); D(0) = r; cpu->cycles -= 4; PC = 0x1658; }   /* 1656: d086 */
    return 0x1656;
}
static u32 run_1658(void)
{
    { const u32 b = D(6), v = D(0); const u32 r = (u32)(v + b); D(0) = r; }   /* 1658: d086 */
    { const u32 v = D(6); const u32 to = A(4) + 20; PUT32(to, v); }   /* 165A: 29460014 */
    { const u32 v = D(0); const u32 to = A(4) + 12; PUT32(to, v); }   /* 165E: 2940000c */
    { cpu->cycles -= 42; PC = 0x1674; }   /* 1662: 6010 */
    return 0x1662;
}
static u32 run_1664(void)
{
    { const u32 v = (u16)D(0); const u32 to = A(4) + 28; PUT16(to, v); }   /* 1664: 3940001c */
    { const u32 a = A(4) + 20; const u32 v = GET32(a); D(6) = v; }   /* 1668: 2c2c0014 */
    { const u32 b = D(6), v = D(6); const u32 r = (u32)(v + b); D(6) = r; }   /* 166C: dc86 */
    { const u32 b = D(6), v = D(6); const u32 r = (u32)(v + b); D(6) = r; }   /* 166E: dc86 */
    { const u32 a = A(4) + 12; const u32 v = GET32(a), b = D(6); const u32 r = (u32)(v + b); PUT32(a, r); cpu->cycles -= 60; PC = 0x1674; }   /* 1670: ddac000c */
    return 0x1670;
}
static u32 run_1674(void)
{
    { const u32 a = A(4) + 12; const u32 b = GET16(a), v = (u16)D(5); const u32 r = (u16)(v + b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 15 & 1; C = r < v; X = r < v; D(5) = (D(5) & 0xFFFF0000u) | (r); }   /* 1674: da6c000c */
    { cpu->cycles -= 24; PC = GET32(A(7)); A(7) += 4; }   /* 1678: 4e75 */
    return 0x1678;
}
static u32 run_167A(void)
{
    { D(0) = 0x0u; }   /* 167A: 7000 */
    { const u32 a = A(4) + 46; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 167C: 102c002e */
    { const u32 v = 0x80000000u; D(1) = v; }   /* 1680: 223c80000000 */
    { const u32 b = 0x7u; const u32 v = (u16)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 1686: 02400007 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 168A: d040 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 15 & 1; C = r < v; X = r < v; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 168C: d040 */
    { const u32 a = 0x1690u + 2 + (u32)(s32)(s16)D(0); cpu->cycles -= 54; PC = a; }   /* 168E: 4efb0002 */
    return 0x168E;
}
static u32 run_1770(void)
{
    { u32 a = A(7); a -= 4; PUT32(a, A(6)); a -= 4; PUT32(a, A(5)); a -= 4; PUT32(a, A(4)); a -= 4; PUT32(a, A(3)); a -= 4; PUT32(a, A(2)); a -= 4; PUT32(a, A(1)); a -= 4; PUT32(a, A(0)); a -= 4; PUT32(a, D(7)); a -= 4; PUT32(a, D(6)); a -= 4; PUT32(a, D(5)); a -= 4; PUT32(a, D(4)); a -= 4; PUT32(a, D(3)); a -= 4; PUT32(a, D(2)); a -= 4; PUT32(a, D(1)); a -= 4; PUT32(a, D(0)); A(7) = a; }   /* 1770: 48e7fffe */
    { u32 a = A(7); D(0) = GET32(a); a += 4; D(1) = GET32(a); a += 4; D(2) = GET32(a); a += 4; D(3) = GET32(a); a += 4; D(4) = GET32(a); a += 4; D(5) = GET32(a); a += 4; D(6) = GET32(a); a += 4; D(7) = GET32(a); a += 4; A(0) = GET32(a); a += 4; A(1) = GET32(a); a += 4; A(2) = GET32(a); a += 4; A(3) = GET32(a); a += 4; A(4) = GET32(a); a += 4; A(5) = GET32(a); a += 4; A(6) = GET32(a); a += 4; A(7) = a; }   /* 1774: 4cdf7fff */
    cpu->cycles -= 256; PC = 0x1778; step_any();
    return 0x1778;
}
static u32 run_177A(void)
{
    { u32 a = A(7); a -= 4; PUT32(a, A(6)); a -= 4; PUT32(a, A(5)); a -= 4; PUT32(a, A(4)); a -= 4; PUT32(a, A(3)); a -= 4; PUT32(a, A(2)); a -= 4; PUT32(a, A(1)); a -= 4; PUT32(a, A(0)); a -= 4; PUT32(a, D(7)); a -= 4; PUT32(a, D(6)); a -= 4; PUT32(a, D(5)); a -= 4; PUT32(a, D(4)); a -= 4; PUT32(a, D(3)); a -= 4; PUT32(a, D(2)); a -= 4; PUT32(a, D(1)); a -= 4; PUT32(a, D(0)); A(7) = a; }   /* 177A: 48e7fffe */
    { A(5) = 0x100000u; }   /* 177E: 4bf900100000 */
    { A(6) = 0x7000u; }   /* 1784: 4df87000 */
    { const u32 v = 0x1D4u; const u32 to = A(5) + 1050; PUT16(to, v); }   /* 1788: 3b7c01d4041a */
    { const u32 v = 0xC0u; const u32 to = A(5) + 1058; PUT16(to, v); }   /* 178E: 3b7c00c00422 */
    { const u32 b = 0xC0u; const u32 a = A(6) + 6170; const u32 v = GET16(a); const u32 r = (u16)(v + b); PUT16(a, r); }   /* 1794: 066e00c0181a */
    { const u32 b = 0xDAu; const u32 a = A(6) + 6204; const u32 v = GET16(a); const u32 r = (u16)(v + b); PUT16(a, r); }   /* 179A: 066e00da183c */
    { const u32 a = A(6) + 6200; const u32 v = GET16(a), b = 1; const u32 r = (u16)(v + b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 15 & 1; C = r < v; X = r < v; PUT16(a, r); }   /* 17A0: 526e1838 */
    { A(7) -= 4; PUT32(A(7), 0x17A8u); cpu->cycles -= 254; PC = 0x4D18; }   /* 17A4: 61003572 */
    return 0x17A4;
}
static u32 run_17A8(void)
{
    { const u32 v = 0x100408u; A(0) = (u32)(s32)(s32)v; }   /* 17A8: 207c00100408 */
    { const u32 v = 0x8000u; A(1) = (u32)(s32)(s32)v; }   /* 17AE: 227c00008000 */
    { const u32 v = 0x7F0u; A(2) = (u32)(s32)(s16)v; }   /* 17B4: 347c07f0 */
    { const u32 v = 0x7C0u; A(3) = (u32)(s32)(s16)v; }   /* 17B8: 367c07c0 */
    { const u32 v = 0x10000Bu; A(5) = (u32)(s32)(s32)v; }   /* 17BC: 2a7c0010000b */
    { D(0) = 0x0u; }   /* 17C2: 7000 */
    { D(1) = 0x0u; }   /* 17C4: 7200 */
    { D(2) = 0x0u; }   /* 17C6: 7400 */
    { const u32 a = A(2); const u32 v = GET16(a); D(1) = (D(1) & 0xFFFF0000u) | (v); }   /* 17C8: 3212 */
    { const u32 b = (u16)D(1), v = (u16)D(1); const u32 r = (u16)(v + b); D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 17CA: d241 */
    { const u32 b = (u16)D(1), v = (u16)D(1); const u32 r = (u16)(v + b); D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 17CC: d241 */
    { const u32 b = (u16)D(1), v = (u16)D(1); const u32 r = (u16)(v + b); D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 17CE: d241 */
    { const u32 b = (u16)D(1), v = (u16)D(1); const u32 r = (u16)(v + b); D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 17D0: d241 */
    { const u32 b = (u16)D(1), v = (u16)D(1); const u32 r = (u16)(v + b); D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 17D2: d241 */
    { const u32 b = (u32)(s32)(s16)(u16)D(1); A(5) += b; }   /* 17D4: dac1 */
    { const u32 b = (u16)D(1), v = (u16)D(1); const u32 r = (u16)(v + b); D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 17D6: d241 */
    { const u32 b = (u32)(s32)(s16)(u16)D(1); A(1) += b; }   /* 17D8: d2c1 */
    { const u32 a = A(1) + 58; const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 17DA: 3029003a */
    { const u32 b = 0xC0u; const u32 v = (u16)D(0); const u32 r = v & b; Z = r == 0; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 17DE: 024000c0 */
    { cpu->cycles -= 138; PC = !Z ? 0x1816 : 0x17E4; }   /* 17E2: 6632 */
    return 0x17E2;
}
static u32 run_17E4(void)
{
    { const u32 a = A(0) + 1; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 17E4: 10280001 */
    { const u32 b = 0x1Cu; const u32 v = (u16)D(0); const u32 r = v ^ b; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 17E8: 0a40001c */
    { const u32 v = (u16)D(0); const u32 r = v >> 2, c = v >> 1 & 1; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 17EC: e448 */
    { const u32 b = 0x6u; const u32 v = (u16)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 17EE: 02400006 */
    { const u32 a = A(1) + 58; const u32 v = GET16(a); D(1) = (D(1) & 0xFFFF0000u) | (v); }   /* 17F2: 3229003a */
    { const u32 b = 0xFF08u; const u32 v = (u16)D(1); const u32 r = v & b; D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 17F6: 0241ff08 */
    { const u32 b = (u16)D(1), v = (u16)D(0); const u32 r = v | b; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 17FA: 8041 */
    { const u32 v = (u8)D(0); Z = v == 0; }   /* 17FC: 4a00 */
    { cpu->cycles -= 72; PC = !(!Z) ? 0x1810 : 0x1800; }   /* 17FE: 6710 */
    return 0x17FE;
}
static u32 run_1800(void)
{
    { const u32 v = D(0), b = 1u << 3; Z = !(v & b); }   /* 1800: 08000003 */
    { cpu->cycles -= 14; PC = !Z ? 0x1812 : 0x1806; }   /* 1804: 660c */
    return 0x1804;
}
static u32 run_1806(void)
{
    { const u32 a = A(1) + 60; const u32 v = GET16(a), b = 1; const u32 r = (u16)(v - b); Z = r == 0; PUT16(a, r); }   /* 1806: 5369003c */
    { cpu->cycles -= 22; PC = !Z ? 0x1812 : 0x180C; }   /* 180A: 6606 */
    return 0x180A;
}
static u32 run_180C(void)
{
    { const u32 b = 0x1Fu; const u32 a = A(5); const u32 v = GET8(a); const u32 r = v | b; PUT8(a, r); cpu->cycles -= 16; PC = 0x1810; }   /* 180C: 0015001f */
    return 0x180C;
}
static u32 run_1810(void)
{
    { D(0) = 0x0u; cpu->cycles -= 4; PC = 0x1812; }   /* 1810: 7000 */
    return 0x1810;
}
static u32 run_1812(void)
{
    { const u32 v = (u16)D(0); const u32 to = A(1) + 58; PUT16(to, v); cpu->cycles -= 12; PC = 0x1816; }   /* 1812: 3340003a */
    return 0x1812;
}
static u32 run_1816(void)
{
    { const u32 a = A(2); const u32 v = GET16(a); D(1) = (D(1) & 0xFFFF0000u) | (v); }   /* 1816: 3212 */
    { const u32 v = (u16)D(1), b = 1; const u32 r = (u16)(v + b); D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 1818: 5241 */
    { const u32 b = 0x1Fu; const u32 v = (u16)D(1); const u32 r = v & b; D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 181A: 0241001f */
    { const u32 v = (u16)D(1); const u32 to = A(2); PUT16(to, v); }   /* 181E: 3481 */
    { const u32 b = (u16)D(1), v = (u16)D(1); const u32 r = (u16)(v + b); D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 1820: d241 */
    { const u32 b = (u16)D(1), v = (u16)D(1); const u32 r = (u16)(v + b); D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 1822: d241 */
    { const u32 b = (u16)D(1), v = (u16)D(1); const u32 r = (u16)(v + b); X = r < v; D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 1824: d241 */
    { const u32 v = (u8)D(1); const u32 to = A(0); PUT8(to, v); }   /* 1826: 1081 */
    { const u32 v = 0x803Au; A(1) = (u32)(s32)(s32)v; }   /* 1828: 227c0000803a */
    { D(7) = 0x1Fu; cpu->cycles -= 64; PC = 0x1830; }   /* 182E: 7e1f */
    return 0x182E;
}
static u32 run_1830(void)
{
    { const u32 a = A(1); const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 1830: 3011 */
    { const u32 v = (u8)D(0); const u32 to = A(3); A(3) += 1; PUT8(to, v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 1832: 16c0 */
    { const u32 b = (u32)(s32)(s16)0x40u; A(1) += b; }   /* 1834: d2fc0040 */
    { cpu->cycles -= 38; PC = 0x183C; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x1830; } }   /* 1838: 51cffff6 */
    return 0x1838;
}
static u32 run_183C(void)
{
    { u32 a = A(7); D(0) = GET32(a); a += 4; D(1) = GET32(a); a += 4; D(2) = GET32(a); a += 4; D(3) = GET32(a); a += 4; D(4) = GET32(a); a += 4; D(5) = GET32(a); a += 4; D(6) = GET32(a); a += 4; D(7) = GET32(a); a += 4; A(0) = GET32(a); a += 4; A(1) = GET32(a); a += 4; A(2) = GET32(a); a += 4; A(3) = GET32(a); a += 4; A(4) = GET32(a); a += 4; A(5) = GET32(a); a += 4; A(6) = GET32(a); a += 4; A(7) = a; }   /* 183C: 4cdf7fff */
    cpu->cycles -= 128; PC = 0x1840; step_any();
    return 0x1840;
}
static u32 run_1842(void)
{
    { const u32 v = 0x4E714E71u; D(1) = v; }   /* 1842: 223c4e714e71 */
    { const u32 v = GET8(0x4E1u); D(0) = (D(0) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; }   /* 1848: 103804e1 */
    { cpu->cycles -= 30; PC = !(!N) ? 0x1856 : 0x184E; }   /* 184C: 6b08 */
    return 0x184C;
}
static u32 run_184E(void)
{
    { A(0) = 0x10DAu; }   /* 184E: 41faf88a */
    { const u32 v = D(1); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1852: 20c1 */
    { const u32 v = D(1); const u32 to = A(0); A(0) += 4; PUT32(to, v); cpu->cycles -= 32; PC = 0x1856; }   /* 1854: 20c1 */
    return 0x1854;
}
static u32 run_1856(void)
{
    { const u32 b = (u8)D(0), v = (u8)D(0); const u32 r = (u8)(v + b); N = r >> 7 & 1; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 1856: d000 */
    { cpu->cycles -= 10; PC = !(!N) ? 0x1860 : 0x185A; }   /* 1858: 6b06 */
    return 0x1858;
}
static u32 run_185A(void)
{
    { A(0) = 0x2ECAu; }   /* 185A: 41fa166e */
    { const u32 v = D(1); const u32 to = A(0); PUT32(to, v); cpu->cycles -= 20; PC = 0x1860; }   /* 185E: 2081 */
    return 0x185E;
}
static u32 run_1860(void)
{
    { const u32 b = (u8)D(0), v = (u8)D(0); const u32 r = (u8)(v + b); N = r >> 7 & 1; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 1860: d000 */
    { cpu->cycles -= 10; PC = !(!N) ? 0x186A : 0x1864; }   /* 1862: 6b06 */
    return 0x1862;
}
static u32 run_1864(void)
{
    { A(0) = 0x1BFEu; }   /* 1864: 41fa0398 */
    { const u32 v = D(1); const u32 to = A(0); PUT32(to, v); cpu->cycles -= 20; PC = 0x186A; }   /* 1868: 2081 */
    return 0x1868;
}
static u32 run_186A(void)
{
    { const u32 b = (u8)D(0), v = (u8)D(0); const u32 r = (u8)(v + b); N = r >> 7 & 1; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 186A: d000 */
    { cpu->cycles -= 10; PC = !(!N) ? 0x1874 : 0x186E; }   /* 186C: 6b06 */
    return 0x186C;
}
static u32 run_186E(void)
{
    { A(0) = 0x1164u; }   /* 186E: 41faf8f4 */
    { const u32 v = D(1); const u32 to = A(0); PUT32(to, v); cpu->cycles -= 20; PC = 0x1874; }   /* 1872: 2081 */
    return 0x1872;
}
static u32 run_1874(void)
{
    { const u32 b = (u8)D(0), v = (u8)D(0); const u32 r = (u8)(v + b); N = r >> 7 & 1; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 1874: d000 */
    { cpu->cycles -= 10; PC = !(!N) ? 0x187E : 0x1878; }   /* 1876: 6b06 */
    return 0x1876;
}
static u32 run_1878(void)
{
    { A(0) = 0x1160u; }   /* 1878: 41faf8e6 */
    { const u32 v = D(1); const u32 to = A(0); PUT32(to, v); cpu->cycles -= 20; PC = 0x187E; }   /* 187C: 2081 */
    return 0x187C;
}
static u32 run_187E(void)
{
    { const u32 b = (u8)D(0), v = (u8)D(0); const u32 r = (u8)(v + b); D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 187E: d000 */
    { const u32 b = (u8)D(0), v = (u8)D(0); const u32 r = (u8)(v + b); N = r >> 7 & 1; X = r < v; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 1880: d000 */
    { cpu->cycles -= 14; PC = !(!N) ? 0x188A : 0x1884; }   /* 1882: 6b06 */
    return 0x1882;
}
static u32 run_1884(void)
{
    { A(0) = 0x1168u; }   /* 1884: 41faf8e2 */
    { const u32 v = D(1); const u32 to = A(0); PUT32(to, v); cpu->cycles -= 20; PC = 0x188A; }   /* 1888: 2081 */
    return 0x1888;
}
static u32 run_188A(void)
{
    { const u32 v = GET8(0x4E1u); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 188A: 103804e1 */
    { const u32 b = 0x7Fu; const u32 v = (u8)D(0); const u32 r = v & b; N = r >> 7 & 1; Z = r == 0; V = 0; C = 0; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 188E: 0200007f */
    { cpu->cycles -= 32; PC = GET32(A(7)); A(7) += 4; }   /* 1892: 4e75 */
    return 0x1892;
}
static u32 run_1894(void)
{
    { A(0) = 0x18D2u; }   /* 1894: 41fa003c */
    { const u32 b = 0xDu; const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); const u32 r = (u8)(v - b); Z = r == 0; }   /* 1898: 0c18000d */
    { cpu->cycles -= 30; PC = !Z ? 0x18B8 : 0x18A0; }   /* 189C: 6600001a */
    return 0x189C;
}
static u32 run_18A0(void)
{
    { const u32 b = 0xAu; const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); const u32 r = (u8)(v - b); Z = r == 0; }   /* 18A0: 0c18000a */
    { cpu->cycles -= 22; PC = !Z ? 0x18B8 : 0x18A8; }   /* 18A4: 66000012 */
    return 0x18A4;
}
static u32 run_18A8(void)
{
    { const u32 b = 0xDu; const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); const u32 r = (u8)(v - b); Z = r == 0; }   /* 18A8: 0c18000d */
    { cpu->cycles -= 22; PC = !Z ? 0x18B8 : 0x18B0; }   /* 18AC: 6600000a */
    return 0x18AC;
}
static u32 run_18B0(void)
{
    { const u32 b = 0xAu; const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); const u32 r = (u8)(v - b); Z = r == 0; }   /* 18B0: 0c18000a */
    { cpu->cycles -= 22; PC = !(!Z) ? 0x18BE : 0x18B8; }   /* 18B4: 67000008 */
    return 0x18B4;
}
static u32 run_18B8(void)
{
    { const u32 v = GET8(0x421u), b = 1u << 4; PUT8(0x421u, v | b); cpu->cycles -= 20; PC = 0x18BE; }   /* 18B8: 08f800040421 */
    return 0x18B8;
}
static u32 run_18BE(void)
{
    { const u32 v = GET8(0x4E2u); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 18BE: 103804e2 */
    { const u32 v = (u8)D(0), b = 1; const u32 r = (u8)(v - b); D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 18C2: 5300 */
    { const u32 b = 0x7u; const u32 v = (u16)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 18C4: 02400007 */
    { const u32 v = (u8)D(0); const u32 r = (u8)(v << 5), c = v >> 3 & 1; X = c; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 18C8: eb08 */
    { const u32 v = (u8)D(0); PUT8(0x2C5Bu, v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 18CA: 13c000002c5b */
    { cpu->cycles -= 68; PC = GET32(A(7)); A(7) += 4; }   /* 18D0: 4e75 */
    return 0x18D0;
}
static u32 run_18F2(void)
{
    { const u32 b = 0xFu; const u32 v = (u16)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 18F2: 0240000f */
    { A(0) = 0x500u; }   /* 18F6: 41f80500 */
    { D(7) = 0x1Fu; cpu->cycles -= 20; PC = 0x18FC; }   /* 18FA: 7e1f */
    return 0x18FA;
}
static u32 run_18FC(void)
{
    { const u32 a = A(0); const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; V = 0; C = 0; }   /* 18FC: 1410 */
    { cpu->cycles -= 14; PC = !(!N) ? 0x192C : 0x1900; }   /* 18FE: 6b2c */
    return 0x18FE;
}
static u32 run_1900(void)
{
    { const u32 v = (u8)D(2); D(3) = (D(3) & 0xFFFFFF00u) | (v); }   /* 1900: 1602 */
    { const u32 b = 0x70u; const u32 v = (u8)D(2); const u32 r = v & b; N = r >> 7 & 1; Z = r == 0; V = 0; C = 0; D(2) = (D(2) & 0xFFFFFF00u) | (r); }   /* 1902: 02020070 */
    { cpu->cycles -= 18; PC = !Z ? 0x1910 : 0x1908; }   /* 1906: 6608 */
    return 0x1906;
}
static u32 run_1908(void)
{
    { const u32 b = 0xFu; const u32 v = (u8)D(3); const u32 r = v & b; D(3) = (D(3) & 0xFFFFFF00u) | (r); }   /* 1908: 0203000f */
    { const u32 b = (u8)D(0), v = (u8)D(3); const u32 r = (u8)(v - b); N = r >> 7 & 1; Z = r == 0; V = ((v ^ b) & (v ^ r)) >> 7 & 1; C = v < b; }   /* 190C: b600 */
    { cpu->cycles -= 18; PC = !(!Z) ? 0x191A : 0x1910; }   /* 190E: 670a */
    return 0x190E;
}
static u32 run_1910(void)
{
    { const u32 a = A(0) + 8; A(0) = a; }   /* 1910: 41e80008 */
    { cpu->cycles -= 18; PC = 0x1918; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x18FC; } }   /* 1914: 51cfffe6 */
    return 0x1914;
}
static u32 run_1918(void)
{
    { cpu->cycles -= 6; PC = 0x192C; }   /* 1918: 6012 */
    return 0x1918;
}
static u32 run_191A(void)
{
    { const u32 a = A(0); A(0) += 2; const u32 v = GET16(a); D(2) = (D(2) & 0xFFFF0000u) | (v); }   /* 191A: 3418 */
    { const u32 b = 0xFu; const u32 v = (u16)D(2); const u32 r = v & b; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 191C: 0242000f */
    { const u32 v = D(2) << 16 | D(2) >> 16; D(2) = v; }   /* 1920: 4842 */
    { const u32 a = A(0); A(0) += 2; const u32 v = GET16(a); D(2) = (D(2) & 0xFFFF0000u) | (v); }   /* 1922: 3418 */
    { const u32 a = A(0); const u32 v = GET8(a); D(3) = (D(3) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; V = 0; C = 0; }   /* 1924: 1610 */
    { cpu->cycles -= 42; PC = !N ? 0x192C : 0x1928; }   /* 1926: 6a04 */
    return 0x1926;
}
static u32 run_1928(void)
{
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = v | b; N = r >> 15 & 1; Z = r == 0; V = 0; C = 0; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 1928: 8040 */
    { cpu->cycles -= 16; PC = GET32(A(7)); A(7) += 4; }   /* 192A: 4e75 */
    return 0x192A;
}
static u32 run_192C(void)
{
    { const u32 v = GET8(0x423u), b = 1u << 2; Z = !(v & b); PUT8(0x423u, v | b); }   /* 192C: 08f800020423 */
    cpu->cycles -= 20; PC = 0x1932; step_any();
    return 0x1932;
}
static u32 run_1936(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 1936: 4e75 */
    return 0x1936;
}
static u32 run_1938(void)
{
    { const u32 a = A(6) + 6144; const u32 v = GET16(a); D(2) = (D(2) & 0xFFFF0000u) | (v); }   /* 1938: 342e1800 */
    { const u32 v = (u16)D(1); const u32 r = (u16)(v << 5), c = v >> 11 & 1; D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 193C: eb49 */
    { const u32 b = (u16)D(1), v = (u16)D(2); const u32 r = (u16)(v + b); X = r < v; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 193E: d441 */
    { const u32 a = A(6) + 4 + (u32)(s32)(s16)D(2); const u32 v = GET32(a); D(0) = v; Z = v == 0; }   /* 1940: 20362004 */
    { cpu->cycles -= 60; PC = !(!Z) ? 0x19C6 : 0x1948; }   /* 1944: 67000080 */
    return 0x1944;
}
static u32 run_1948(void)
{
    { const u32 v = D(0); const u32 to = A(6) + 6220; PUT32(to, v); }   /* 1948: 2d40184c */
    { const u32 b = 0x7Fu; const u32 v = (u16)D(3); const u32 r = v & b; D(3) = (D(3) & 0xFFFF0000u) | (r); }   /* 194C: 0243007f */
    { const u32 v = (u16)D(3); const u32 to = A(6) + 6216; PUT16(to, v); }   /* 1950: 3d431848 */
    { const u32 a = A(6) + 6220; const u32 v = GET32(a); D(0) = v; Z = v == 0; }   /* 1954: 202e184c */
    { cpu->cycles -= 58; PC = !(!Z) ? 0x19BC : 0x195A; }   /* 1958: 6762 */
    return 0x1958;
}
static u32 run_195A(void)
{
    { const u32 v = D(0); A(0) = (u32)(s32)(s32)v; }   /* 195A: 2040 */
    { const u32 a = A(6) + 6216; const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 195C: 302e1848 */
    { const u32 v = A(0); A(1) = (u32)(s32)(s32)v; }   /* 1960: 2248 */
    { const u32 a = A(0) + 2; const u32 b = (u32)(s32)(s16)GET16(a); A(1) += b; }   /* 1962: d2e80002 */
    { const u32 a = A(0) + 0; const u32 b = (u32)(s32)(s16)GET16(a); A(0) += b; }   /* 1966: d0e80000 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 196A: d040 */
    { const u32 b = (u32)(s32)(s16)(u16)D(0); A(0) += b; }   /* 196C: d0c0 */
    { const u32 v = (u16)D(0); const u32 r = (u16)(v << 3), c = v >> 13 & 1; X = c; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 196E: e748 */
    { const u32 b = (u32)(s32)(s16)(u16)D(0); A(0) += b; }   /* 1970: d0c0 */
    { const u32 b = (u32)(s32)(s32)A(1); const u32 v = A(0); const u32 r = (u32)(v - b); C = v < b; }   /* 1972: b1c9 */
    { cpu->cycles -= 98; PC = !C ? 0x19BC : 0x1976; }   /* 1974: 6446 */
    return 0x1974;
}
static u32 run_1976(void)
{
    { const u32 a = A(6) + 6270; A(2) = a; }   /* 1976: 45ee187e */
    { const u32 a = A(0); A(0) += 4; const u32 v = GET32(a); const u32 to = A(2); A(2) += 4; PUT32(to, v); }   /* 197A: 24d8 */
    { const u32 a = A(0); A(0) += 4; const u32 v = GET32(a); const u32 to = A(2); A(2) += 4; PUT32(to, v); }   /* 197C: 24d8 */
    { const u32 a = A(0); A(0) += 4; const u32 v = GET32(a); const u32 to = A(2); A(2) += 4; PUT32(to, v); }   /* 197E: 24d8 */
    { const u32 a = A(0); A(0) += 4; const u32 v = GET32(a); const u32 to = A(2); A(2) += 4; PUT32(to, v); cpu->cycles -= 88; PC = 0x1982; }   /* 1980: 24d8 */
    return 0x1980;
}
static u32 run_1982(void)
{
    { const u32 a = A(6) + 6194; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 1982: 102e1832 */
    { cpu->cycles -= 18; PC = !Z ? 0x19A2 : 0x1988; }   /* 1986: 661a */
    return 0x1986;
}
static u32 run_1988(void)
{
    { const u32 a = A(6) + 6270; A(0) = a; }   /* 1988: 41ee187e */
    { D(7) = 0xFu; }   /* 198C: 7e0f */
    { const u32 a = A(6) + 6193; const u32 v = GET8(a); D(4) = (D(4) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; }   /* 198E: 182e1831 */
    { cpu->cycles -= 30; PC = !(!N) ? 0x19A4 : 0x1994; }   /* 1992: 6b10 */
    return 0x1992;
}
static u32 run_1994(void)
{
    { D(4) = (D(4) & 0xFFFF0000u) | (0); cpu->cycles -= 4; PC = 0x1996; }   /* 1994: 4244 */
    return 0x1994;
}
static u32 run_1996(void)
{
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); const u32 to = A(5) + 23 + (u32)(s32)(s16)D(4); PUT8(to, v); }   /* 1996: 1b984017 */
    { const u32 b = 0x20u; const u32 v = (u16)D(4); const u32 r = (u16)(v + b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 15 & 1; C = r < v; X = r < v; D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 199A: 06440020 */
    { cpu->cycles -= 36; PC = 0x19A2; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x1996; } }   /* 199E: 51cffff6 */
    return 0x199E;
}
static u32 run_19A2(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 19A2: 4e75 */
    return 0x19A2;
}
static u32 run_19A4(void)
{
    { D(4) = (D(4) & 0xFFFF0000u) | (0); cpu->cycles -= 4; PC = 0x19A6; }   /* 19A4: 4244 */
    return 0x19A4;
}
static u32 run_19A6(void)
{
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 19A6: 1018 */
    { const u32 b = 0xE0u; const u32 v = (u8)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 19A8: 020000e0 */
    { const u32 v = (u8)D(0); const u32 to = A(5) + 23 + (u32)(s32)(s16)D(4); PUT8(to, v); }   /* 19AC: 1b804017 */
    { const u32 b = 0x20u; const u32 v = (u16)D(4); const u32 r = (u16)(v + b); X = r < v; D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 19B0: 06440020 */
    { cpu->cycles -= 48; PC = 0x19B8; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x19A6; } }   /* 19B4: 51cffff0 */
    return 0x19B4;
}
static u32 run_19B8(void)
{
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = v | b; N = r >> 15 & 1; Z = r == 0; V = 0; C = 0; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 19B8: 8040 */
    { cpu->cycles -= 16; PC = GET32(A(7)); A(7) += 4; }   /* 19BA: 4e75 */
    return 0x19BA;
}
static u32 run_19BC(void)
{
    { const u32 v = GET8(0x423u), b = 1u << 0; PUT8(0x423u, v | b); }   /* 19BC: 08f800000423 */
    { cpu->cycles -= 28; PC = 0x3FD8u; }   /* 19C2: 4efa2614 */
    return 0x19C2;
}
static u32 run_19C6(void)
{
    { const u32 v = GET8(0x423u), b = 1u << 3; PUT8(0x423u, v | b); }   /* 19C6: 08f800030423 */
    { const u32 v = 0x89u; D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 19CC: 103c0089 */
    { A(7) -= 4; PUT32(A(7), 0x19D4u); cpu->cycles -= 46; PC = 0x5646; }   /* 19D0: 61003c74 */
    return 0x19D0;
}
static u32 run_19D4(void)
{
    { cpu->cycles -= 8; PC = 0x3FD8u; }   /* 19D4: 4efa2602 */
    return 0x19D4;
}
static u32 run_19D8(void)
{
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 19D8: 1018 */
    { const u32 b = 0xFFu; const u32 v = (u16)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 19DA: 024000ff */
    { A(7) -= 4; PUT32(A(7), 0x19E2u); cpu->cycles -= 34; PC = 0x19EA; }   /* 19DE: 6100000a */
    return 0x19DE;
}
static u32 run_19E2(void)
{
    { A(7) -= 4; PUT32(A(7), 0x19E6u); cpu->cycles -= 18; PC = 0x3E18; }   /* 19E2: 61002434 */
    return 0x19E2;
}
static u32 run_19E6(void)
{
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = v | b; N = r >> 15 & 1; Z = r == 0; V = 0; C = 0; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 19E6: 8040 */
    { cpu->cycles -= 16; PC = GET32(A(7)); A(7) += 4; }   /* 19E8: 4e75 */
    return 0x19E8;
}
static u32 run_19EA(void)
{
    { A(7) -= 4; PUT32(A(7), 0x19EEu); cpu->cycles -= 18; PC = 0x317A; }   /* 19EA: 6100178e */
    return 0x19EA;
}
static u32 run_19EE(void)
{
    { A(7) -= 4; PUT32(A(7), 0x19F2u); cpu->cycles -= 18; PC = 0x53F4; }   /* 19EE: 61003a04 */
    return 0x19EE;
}
static u32 run_19F2(void)
{
    { A(7) -= 4; PUT32(A(7), 0x19F6u); cpu->cycles -= 18; PC = 0x542E; }   /* 19F2: 61003a3a */
    return 0x19F2;
}
static u32 run_19F6(void)
{
    { A(0) = 0x500u; }   /* 19F6: 41f80500 */
    { D(7) = 0x3Fu; }   /* 19FA: 7e3f */
    { D(4) = 0x0u; cpu->cycles -= 16; PC = 0x19FE; }   /* 19FC: 7800 */
    return 0x19FC;
}
static u32 run_19FE(void)
{
    { const u32 v = D(4); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 19FE: 20c4 */
    { cpu->cycles -= 22; PC = 0x1A04; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x19FE; } }   /* 1A00: 51cffffc */
    return 0x1A00;
}
static u32 run_1A04(void)
{
    { const u32 a = A(6) + 4; A(0) = a; }   /* 1A04: 41ee0004 */
    { const u32 v = 0x7Fu; D(7) = (D(7) & 0xFFFF0000u) | (v); }   /* 1A08: 3e3c007f */
    { D(4) = 0x0u; cpu->cycles -= 20; PC = 0x1A0E; }   /* 1A0C: 7800 */
    return 0x1A0C;
}
static u32 run_1A0E(void)
{
    { const u32 v = D(4); const u32 to = A(0); PUT32(to, v); }   /* 1A0E: 2084 */
    { const u32 a = A(0) + 32; A(0) = a; }   /* 1A10: 41e80020 */
    { cpu->cycles -= 30; PC = 0x1A18; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x1A0E; } }   /* 1A14: 51cffff8 */
    return 0x1A14;
}
static u32 run_1A18(void)
{
    { const u32 a = A(6) + 4096; A(0) = a; }   /* 1A18: 41ee1000 */
    { const u32 v = 0x1Fu; D(7) = (D(7) & 0xFFFF0000u) | (v); }   /* 1A1C: 3e3c001f */
    { D(4) = 0x0u; cpu->cycles -= 20; PC = 0x1A22; }   /* 1A20: 7800 */
    return 0x1A20;
}
static u32 run_1A22(void)
{
    { const u32 v = (u8)D(4); const u32 to = A(0) + 0; PUT8(to, v); }   /* 1A22: 11440000 */
    { const u32 v = (u8)D(4); const u32 to = A(0) + 52; PUT8(to, v); }   /* 1A26: 11440034 */
    { const u32 v = D(4); const u32 to = A(0) + 8; PUT32(to, v); }   /* 1A2A: 21440008 */
    { const u32 a = A(0) + 64; A(0) = a; }   /* 1A2E: 41e80040 */
    { cpu->cycles -= 58; PC = 0x1A36; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x1A22; } }   /* 1A32: 51cfffee */
    return 0x1A32;
}
static u32 run_1A36(void)
{
    { A(0) = 0xA000u; }   /* 1A36: 41f90000a000 */
    { A(1) = 0xB000u; }   /* 1A3C: 43f90000b000 */
    { const u32 b = 0xFFu; const u32 v = (u16)D(0); const u32 r = v & b; Z = r == 0; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 1A42: 024000ff */
    { cpu->cycles -= 42; PC = !(!Z) ? 0x1A60 : 0x1A4A; }   /* 1A46: 67000018 */
    return 0x1A46;
}
static u32 run_1A4A(void)
{
    { const u32 v = (u16)D(0), b = 1; const u32 r = (u16)(v - b); X = v < b; D(0) = (D(0) & 0xFFFF0000u) | (r); cpu->cycles -= 4; PC = 0x1A4C; }   /* 1A4A: 5340 */
    return 0x1A4A;
}
static u32 run_1A4C(void)
{
    { const u32 a = A(0); const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; }   /* 1A4C: 1210 */
    { cpu->cycles -= 14; PC = !(!N) ? 0x1A5A : 0x1A50; }   /* 1A4E: 6b0a */
    return 0x1A4E;
}
static u32 run_1A50(void)
{
    { const u32 a = A(0) + 8; A(0) = a; }   /* 1A50: 41e80008 */
    { const u32 b = (u32)(s32)(s32)A(0); const u32 v = A(1); const u32 r = (u32)(v - b); N = r >> 31 & 1; V = ((v ^ b) & (v ^ r)) >> 31 & 1; C = v < b; }   /* 1A54: b3c8 */
    { cpu->cycles -= 22; PC = !(!C) ? 0x1A90 : 0x1A58; }   /* 1A56: 6538 */
    return 0x1A56;
}
static u32 run_1A58(void)
{
    { cpu->cycles -= 6; PC = 0x1A4C; }   /* 1A58: 60f2 */
    return 0x1A58;
}
static u32 run_1A5A(void)
{
    { A(0) += 1; }   /* 1A5A: 5288 */
    { cpu->cycles -= 18; PC = 0x1A60; if (!(!(1))) { const u32 n = D(0) - 1 & 0xFFFF; D(0) = (D(0) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x1A4C; } }   /* 1A5C: 51c8ffee */
    return 0x1A5C;
}
static u32 run_1A60(void)
{
    { A(2) = 0x500u; }   /* 1A60: 45f80500 */
    { D(7) = 0x1Fu; cpu->cycles -= 12; PC = 0x1A66; }   /* 1A64: 7e1f */
    return 0x1A64;
}
static u32 run_1A66(void)
{
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); const u32 to = A(2); A(2) += 1; PUT8(to, v); }   /* 1A66: 14d8 */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); const u32 to = A(2); A(2) += 1; PUT8(to, v); }   /* 1A68: 14d8 */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); const u32 to = A(2); A(2) += 1; PUT8(to, v); }   /* 1A6A: 14d8 */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); const u32 to = A(2); A(2) += 1; PUT8(to, v); }   /* 1A6C: 14d8 */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); const u32 to = A(2); A(2) += 1; PUT8(to, v); }   /* 1A6E: 14d8 */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); const u32 to = A(2); A(2) += 1; PUT8(to, v); }   /* 1A70: 14d8 */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); const u32 to = A(2); A(2) += 1; PUT8(to, v); }   /* 1A72: 14d8 */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); const u32 to = A(2); A(2) += 1; PUT8(to, v); }   /* 1A74: 14d8 */
    { cpu->cycles -= 106; PC = 0x1A7A; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x1A66; } }   /* 1A76: 51cfffee */
    return 0x1A76;
}
static u32 run_1A7A(void)
{
    { const u32 a = A(5) + 1792; A(0) = a; }   /* 1A7A: 41ed0700 */
    { const u32 v = 0x13Fu; D(7) = (D(7) & 0xFFFF0000u) | (v); }   /* 1A7E: 3e3c013f */
    { D(0) = 0x0u; cpu->cycles -= 20; PC = 0x1A84; }   /* 1A82: 7000 */
    return 0x1A82;
}
static u32 run_1A84(void)
{
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); N = v >> 31 & 1; Z = v == 0; V = 0; C = 0; }   /* 1A84: 20c0 */
    { cpu->cycles -= 22; PC = 0x1A8A; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x1A84; } }   /* 1A86: 51cffffc */
    return 0x1A86;
}
static u32 run_1A8A(void)
{
    { A(7) -= 4; PUT32(A(7), 0x1A8Eu); cpu->cycles -= 18; PC = 0x54AE; }   /* 1A8A: 61003a22 */
    return 0x1A8A;
}
static u32 run_1A8E(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 1A8E: 4e75 */
    return 0x1A8E;
}
static u32 run_1A90(void)
{
    { const u32 v = GET8(0x423u), b = 1u << 1; Z = !(v & b); PUT8(0x423u, v | b); }   /* 1A90: 08f800010423 */
    { cpu->cycles -= 32; PC = GET32(A(7)); A(7) += 4; }   /* 1A96: 4e75 */
    return 0x1A96;
}
static u32 run_1A98(void)
{
    { const u32 v = (u16)D(3); D(0) = (D(0) & 0xFFFF0000u) | (v); C = 0; }   /* 1A98: 3003 */
    { A(7) -= 4; PUT32(A(7), 0x1A9Eu); cpu->cycles -= 22; PC = 0x18F2; }   /* 1A9A: 6100fe56 */
    return 0x1A9A;
}
static u32 run_1A9E(void)
{
    { cpu->cycles -= 10; PC = !(!C) ? 0x1B0A : 0x1AA2; }   /* 1A9E: 6500006a */
    return 0x1A9E;
}
static u32 run_1AA2(void)
{
    { const u32 v = (u16)D(1); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 1AA2: 3001 */
    { const u32 v = (u16)D(0); const u32 r = (u16)(v << 5), c = v >> 11 & 1; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 1AA4: eb48 */
    { const u32 a = A(6) + 6144; const u32 b = GET16(a), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 1AA6: d06e1800 */
    { const u32 v = D(2); const u32 to = A(6) + 4 + (u32)(s32)(s16)D(0); PUT32(to, v); }   /* 1AAA: 2d820004 */
    { u32 a = A(7); a -= 4; PUT32(a, A(1)); a -= 4; PUT32(a, A(0)); a -= 4; PUT32(a, D(7)); a -= 4; PUT32(a, D(6)); A(7) = a; }   /* 1AAE: 48e703c0 */
    { const u32 v = D(2); A(0) = (u32)(s32)(s32)v; }   /* 1AB2: 2042 */
    { D(2) = 0x0u; cpu->cycles -= 98; PC = 0x1AB6; }   /* 1AB4: 7400 */
    return 0x1AB4;
}
static u32 run_1AB6(void)
{
    { D(3) = 0x8u; }   /* 1AB6: 7608 */
    { const u32 b = (u16)D(2), v = (u16)D(3); const u32 r = (u16)(v + b); X = r < v; D(3) = (D(3) & 0xFFFF0000u) | (r); }   /* 1AB8: d642 */
    { const u32 a = A(0) + 0; const u32 b = GET16(a), v = (u16)D(3); const u32 r = (u16)(v - b); C = v < b; }   /* 1ABA: b6680000 */
    { cpu->cycles -= 30; PC = !C ? 0x1B02 : 0x1AC2; }   /* 1ABE: 64000042 */
    return 0x1ABE;
}
static u32 run_1AC2(void)
{
    { D(6) = 0x0u; }   /* 1AC2: 7c00 */
    { const u32 a = A(0) + 0 + (u32)(s32)(s16)D(3); const u32 v = GET16(a); D(6) = (D(6) & 0xFFFF0000u) | (v); }   /* 1AC4: 3c303000 */
    { const u32 v = A(0); A(1) = (u32)(s32)(s32)v; }   /* 1AC8: 2248 */
    { const u32 b = (u32)(s32)(s32)D(6); A(1) += b; }   /* 1ACA: d3c6 */
    { D(7) = 0x0u; }   /* 1ACC: 7e00 */
    { const u32 a = A(1) + 2; const u32 v = GET8(a); D(7) = (D(7) & 0xFFFFFF00u) | (v); }   /* 1ACE: 1e290002 */
    { const u32 a = A(1) + 4; A(1) = a; }   /* 1AD2: 43e90004 */
    { D(6) = 0x0u; }   /* 1AD6: 7c00 */
    { const u32 v = D(7); const u32 to = A(7) -= 4; PUT32(to, v); }   /* 1AD8: 2f07 */
    { D(0) = 0x0u; cpu->cycles -= 74; PC = 0x1ADC; }   /* 1ADA: 7000 */
    return 0x1ADA;
}
static u32 run_1ADC(void)
{
    { const u32 a = A(1) + 16 + (u32)(s32)(s16)D(6); const u32 b = GET16(a), v = (u16)D(0); const u32 r = v | b; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 1ADC: 80716010 */
    { const u32 b = 0x20u; const u32 v = (u16)D(6); const u32 r = (u16)(v + b); D(6) = (D(6) & 0xFFFF0000u) | (r); }   /* 1AE0: 06460020 */
    { cpu->cycles -= 32; PC = 0x1AE8; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x1ADC; } }   /* 1AE4: 51cffff6 */
    return 0x1AE4;
}
static u32 run_1AE8(void)
{
    { const u32 a = A(7); A(7) += 4; const u32 v = GET32(a); D(7) = v; }   /* 1AE8: 2e1f */
    { const u32 v = (u16)D(0); Z = v == 0; }   /* 1AEA: 4a40 */
    { cpu->cycles -= 22; PC = !(!Z) ? 0x1AFE : 0x1AEE; }   /* 1AEC: 6710 */
    return 0x1AEC;
}
static u32 run_1AEE(void)
{
    { D(6) = 0x0u; cpu->cycles -= 4; PC = 0x1AF0; }   /* 1AEE: 7c00 */
    return 0x1AEE;
}
static u32 run_1AF0(void)
{
    { const u32 b = 0x80u; const u32 a = A(1) + 25 + (u32)(s32)(s16)D(6); const u32 v = GET8(a); const u32 r = v | b; PUT8(a, r); }   /* 1AF0: 003100806019 */
    { const u32 b = 0x20u; const u32 v = (u16)D(6); const u32 r = (u16)(v + b); D(6) = (D(6) & 0xFFFF0000u) | (r); }   /* 1AF6: 06460020 */
    { cpu->cycles -= 40; PC = 0x1AFE; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x1AF0; } }   /* 1AFA: 51cffff4 */
    return 0x1AFA;
}
static u32 run_1AFE(void)
{
    { const u32 v = (u16)D(2), b = 2; const u32 r = (u16)(v + b); D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 1AFE: 5442 */
    { cpu->cycles -= 10; PC = 0x1AB6; }   /* 1B00: 60b4 */
    return 0x1B00;
}
static u32 run_1B02(void)
{
    { u32 a = A(7); D(6) = GET32(a); a += 4; D(7) = GET32(a); a += 4; A(0) = GET32(a); a += 4; A(1) = GET32(a); a += 4; A(7) = a; }   /* 1B02: 4cdf03c0 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = v | b; N = r >> 15 & 1; Z = r == 0; V = 0; C = 0; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 1B06: 8040 */
    { cpu->cycles -= 56; PC = GET32(A(7)); A(7) += 4; }   /* 1B08: 4e75 */
    return 0x1B08;
}
static u32 run_1B0A(void)
{
    { const u32 v = 0x85u; D(0) = (D(0) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 1B0A: 103c0085 */
    { A(7) -= 4; PUT32(A(7), 0x1B12u); cpu->cycles -= 26; PC = 0x5646; }   /* 1B0E: 61003b36 */
    return 0x1B0E;
}
static u32 run_1B12(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 1B12: 4e75 */
    return 0x1B12;
}
static u32 run_1B14(void)
{
    { const u32 b = 0x7Fu; const u32 v = (u16)D(2); const u32 r = v & b; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 1B14: 0242007f */
    { const u32 a = A(6) + 6154; const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 1B18: 302e180a */
    { const u32 a = A(6) + 4 + (u32)(s32)(s16)D(0); const u32 v = GET32(a); D(3) = v; Z = v == 0; }   /* 1B1C: 26360004 */
    { cpu->cycles -= 48; PC = !(!Z) ? 0x1B6E : 0x1B24; }   /* 1B20: 6700004c */
    return 0x1B20;
}
static u32 run_1B24(void)
{
    { const u32 v = D(3); A(0) = (u32)(s32)(s32)v; }   /* 1B24: 2043 */
    { D(3) = 0x8u; }   /* 1B26: 7608 */
    { const u32 b = (u16)D(2), v = (u16)D(3); const u32 r = (u16)(v + b); D(3) = (D(3) & 0xFFFF0000u) | (r); }   /* 1B28: d642 */
    { const u32 b = (u16)D(2), v = (u16)D(3); const u32 r = (u16)(v + b); X = r < v; D(3) = (D(3) & 0xFFFF0000u) | (r); }   /* 1B2A: d642 */
    { const u32 a = A(0) + 0; const u32 b = GET16(a), v = (u16)D(3); const u32 r = (u16)(v - b); C = v < b; }   /* 1B2C: b6680000 */
    { cpu->cycles -= 38; PC = !C ? 0x1B5A : 0x1B34; }   /* 1B30: 64000028 */
    return 0x1B30;
}
static u32 run_1B34(void)
{
    { const u32 a = A(6) + 6154; const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 1B34: 302e180a */
    { const u32 v = (u8)D(2); const u32 to = A(6) + 0 + (u32)(s32)(s16)D(0); PUT8(to, v); }   /* 1B38: 1d820000 */
    { D(3) = 0x0u; }   /* 1B3C: 7600 */
    { const u32 v = (u16)D(3); const u32 to = A(6) + 8 + (u32)(s32)(s16)D(0); PUT16(to, v); }   /* 1B3E: 3d830008 */
    { const u32 a = A(6) + 1 + (u32)(s32)(s16)D(0); const u32 v = GET8(a); D(3) = (D(3) & 0xFFFFFF00u) | (v); }   /* 1B42: 16360001 */
    { const u32 v = D(3), b = 1u << 6; Z = !(v & b); }   /* 1B46: 08030006 */
    { cpu->cycles -= 76; PC = !Z ? 0x1B56 : 0x1B4E; }   /* 1B4A: 6600000a */
    return 0x1B4A;
}
static u32 run_1B4E(void)
{
    { const u32 b = 0x7Fu; const u32 v = (u8)D(3); const u32 r = v & b; D(3) = (D(3) & 0xFFFFFF00u) | (r); }   /* 1B4E: 0203007f */
    { const u32 v = (u8)D(3); const u32 to = A(6) + 1 + (u32)(s32)(s16)D(0); PUT8(to, v); cpu->cycles -= 22; PC = 0x1B56; }   /* 1B52: 1d830001 */
    return 0x1B52;
}
static u32 run_1B56(void)
{
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = v | b; N = r >> 15 & 1; Z = r == 0; V = 0; C = 0; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 1B56: 8040 */
    { cpu->cycles -= 16; PC = GET32(A(7)); A(7) += 4; }   /* 1B58: 4e75 */
    return 0x1B58;
}
static u32 run_1B5A(void)
{
    { const u32 v = 0x86u; D(0) = (D(0) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; V = 0; C = 0; }   /* 1B5A: 103c0086 */
    { A(7) -= 4; PUT32(A(7), 0x1B62u); cpu->cycles -= 26; PC = 0x5646; }   /* 1B5E: 61003ae6 */
    return 0x1B5E;
}
static u32 run_1B62(void)
{
    { const u32 v = GET8(0x423u), b = 1u << 5; Z = !(v & b); PUT8(0x423u, v | b); }   /* 1B62: 08f800050423 */
    cpu->cycles -= 20; PC = 0x1B68; step_any();
    return 0x1B68;
}
static u32 run_1B6C(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 1B6C: 4e75 */
    return 0x1B6C;
}
static u32 run_1B6E(void)
{
    { const u32 v = 0x87u; D(0) = (D(0) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; V = 0; C = 0; }   /* 1B6E: 103c0087 */
    { A(7) -= 4; PUT32(A(7), 0x1B76u); cpu->cycles -= 26; PC = 0x5646; }   /* 1B72: 61003ad2 */
    return 0x1B72;
}
static u32 run_1B76(void)
{
    { const u32 v = GET8(0x423u), b = 1u << 4; Z = !(v & b); PUT8(0x423u, v | b); }   /* 1B76: 08f800040423 */
    cpu->cycles -= 20; PC = 0x1B7C; step_any();
    return 0x1B7C;
}
static u32 run_1B80(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 1B80: 4e75 */
    return 0x1B80;
}
static u32 run_1B9E(void)
{
    { const u32 v = GET8(0x417u), b = 1u << 1; Z = !(v & b); PUT8(0x417u, v | b); }   /* 1B9E: 08f800010417 */
    { cpu->cycles -= 32; PC = GET32(A(7)); A(7) += 4; }   /* 1BA4: 4e75 */
    return 0x1BA4;
}
static u32 run_1BA6(void)
{
    { const u32 v = GET8(0x420u), b = 1u << 5; Z = !(v & b); PUT8(0x420u, v | b); }   /* 1BA6: 08f800050420 */
    { cpu->cycles -= 28; PC = 0x1000u; }   /* 1BAC: 4efaf452 */
    return 0x1BAC;
}
static u32 run_1BB0(void)
{
    { A(0) += 2; }   /* 1BB0: 5488 */
    { u32 a = A(7); a -= 4; PUT32(a, D(0)); A(7) = a; }   /* 1BB2: 48e78000 */
    { const u32 a = A(6) + 6202; const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 1BB6: 302e183a */
    { A(1) = 0x800u; }   /* 1BBA: 43f80800 */
    { const u32 b = 0x7F0u; const u32 v = (u16)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 1BBE: 024007f0 */
    { const u32 b = (u32)(s32)(s16)(u16)D(0); A(1) += b; }   /* 1BC2: d2c0 */
    { const u32 a = A(0) + -2; const u32 v = GET16(a); const u32 to = A(1); A(1) += 2; PUT16(to, v); }   /* 1BC4: 32e8fffe */
    { const u32 a = A(0) + 0; const u32 v = GET32(a); const u32 to = A(1); A(1) += 4; PUT32(to, v); }   /* 1BC8: 22e80000 */
    { const u32 a = A(0) + 4; const u32 v = GET32(a); const u32 to = A(1); A(1) += 4; PUT32(to, v); }   /* 1BCC: 22e80004 */
    { const u32 a = A(0) + 8; const u32 v = GET32(a); const u32 to = A(1); A(1) += 4; PUT32(to, v); }   /* 1BD0: 22e80008 */
    { const u32 b = 0x10u; const u32 v = (u16)D(0); const u32 r = (u16)(v + b); X = r < v; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 1BD4: 06400010 */
    { const u32 v = (u16)D(0); const u32 to = A(6) + 6202; PUT16(to, v); }   /* 1BD8: 3d40183a */
    { const u32 v = (u16)D(0); PUT16(0x41Au, v); }   /* 1BDC: 31c0041a */
    { const u32 a = A(6) + 6200; const u32 v = GET16(a); const u32 to = A(1); PUT16(to, v); }   /* 1BE0: 32ae1838 */
    { const u32 v = 0x0u; const u32 to = A(6) + 6200; PUT16(to, v); }   /* 1BE4: 3d7c00001838 */
    { const u32 b = 0x7F0u; const u32 v = (u16)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 1BEA: 024007f0 */
    { A(1) = 0x800u; }   /* 1BEE: 43f80800 */
    { const u32 b = (u32)(s32)(s16)(u16)D(0); A(1) += b; }   /* 1BF2: d2c0 */
    { D(0) = 0xFFFFFFFFu; }   /* 1BF4: 70ff */
    { const u32 v = D(0); const u32 to = A(1); A(1) += 4; PUT32(to, v); }   /* 1BF6: 22c0 */
    { const u32 v = D(0); const u32 to = A(1); A(1) += 4; PUT32(to, v); }   /* 1BF8: 22c0 */
    { const u32 v = D(0); const u32 to = A(1); A(1) += 4; PUT32(to, v); }   /* 1BFA: 22c0 */
    { const u32 v = D(0); const u32 to = A(1); A(1) += 4; PUT32(to, v); }   /* 1BFC: 22c0 */
    { cpu->cycles -= 292; PC = 0x1C00; }   /* 1BFE: 4e71 */
    return 0x1BFE;
}
static u32 run_1C00(void)
{
    {  }   /* 1C00: 4e71 */
    { u32 a = A(7); D(0) = GET32(a); a += 4; A(7) = a; }   /* 1C02: 4cdf0001 */
    { const u32 v = (u16)D(0); D(7) = (D(7) & 0xFFFF0000u) | (v); }   /* 1C06: 3e00 */
    { const u32 b = 0xFFu; const u32 v = (u16)D(7); const u32 r = v & b; D(7) = (D(7) & 0xFFFF0000u) | (r); }   /* 1C08: 024700ff */
    { const u32 v = (u8)D(7); D(7) = (D(7) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; }   /* 1C0C: 1e07 */
    { cpu->cycles -= 46; PC = !N ? 0x1C9E : 0x1C12; }   /* 1C0E: 6a00008e */
    return 0x1C0E;
}
static u32 run_1C12(void)
{
    { const u32 b = 0x91u; const u32 v = (u16)D(7); const u32 r = (u16)(v - b); C = v < b; }   /* 1C12: 0c470091 */
    { cpu->cycles -= 18; PC = !C ? 0x1CBA : 0x1C1A; }   /* 1C16: 640000a2 */
    return 0x1C16;
}
static u32 run_1C1A(void)
{
    { const u32 b = 0xFu; const u32 v = (u16)D(7); const u32 r = v & b; D(7) = (D(7) & 0xFFFF0000u) | (r); }   /* 1C1A: 0247000f */
    { const u32 b = (u16)D(7), v = (u16)D(7); const u32 r = (u16)(v + b); D(7) = (D(7) & 0xFFFF0000u) | (r); }   /* 1C1E: de47 */
    { const u32 b = (u16)D(7), v = (u16)D(7); const u32 r = (u16)(v + b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 15 & 1; C = r < v; X = r < v; D(7) = (D(7) & 0xFFFF0000u) | (r); }   /* 1C20: de47 */
    { const u32 a = 0x1C24u + 6 + (u32)(s32)(s16)D(7); A(7) -= 4; PUT32(A(7), 0x1C26u); cpu->cycles -= 34; PC = a; }   /* 1C22: 4ebb7006 */
    return 0x1C22;
}
static u32 run_1C26(void)
{
    { cpu->cycles -= 10; PC = 0x1CBA; }   /* 1C26: 60000092 */
    return 0x1C26;
}
static u32 run_1C2A(void)
{
    { cpu->cycles -= 8; PC = 0x1E6Cu; }   /* 1C2A: 4efa0240 */
    return 0x1C2A;
}
static u32 run_1C2E(void)
{
    { cpu->cycles -= 8; PC = 0x1EB0u; }   /* 1C2E: 4efa0280 */
    return 0x1C2E;
}
static u32 run_1C32(void)
{
    { cpu->cycles -= 8; PC = 0x1EF4u; }   /* 1C32: 4efa02c0 */
    return 0x1C32;
}
static u32 run_1C9E(void)
{
    { const u32 b = 0x20u; const u32 v = (u16)D(7); const u32 r = (u16)(v - b); C = v < b; }   /* 1C9E: 0c470020 */
    { cpu->cycles -= 18; PC = !C ? 0x1CBA : 0x1CA6; }   /* 1CA2: 64000016 */
    return 0x1CA2;
}
static u32 run_1CA6(void)
{
    { const u32 b = (u16)D(7), v = (u16)D(7); const u32 r = (u16)(v + b); D(7) = (D(7) & 0xFFFF0000u) | (r); }   /* 1CA6: de47 */
    { const u32 b = (u16)D(7), v = (u16)D(7); const u32 r = (u16)(v + b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 15 & 1; C = r < v; X = r < v; D(7) = (D(7) & 0xFFFF0000u) | (r); }   /* 1CA8: de47 */
    { const u32 v = A(6); A(4) = (u32)(s32)(s32)v; }   /* 1CAA: 284e */
    { u32 a = A(7); a -= 4; PUT32(a, A(6)); a -= 4; PUT32(a, A(5)); A(7) = a; }   /* 1CAC: 48e70006 */
    { const u32 a = 0x1CB2u + 12 + (u32)(s32)(s16)D(7); A(7) -= 4; PUT32(A(7), 0x1CB4u); cpu->cycles -= 54; PC = a; }   /* 1CB0: 4ebb700c */
    return 0x1CB0;
}
static u32 run_1CB4(void)
{
    { u32 a = A(7); A(5) = GET32(a); a += 4; A(6) = GET32(a); a += 4; A(7) = a; }   /* 1CB4: 4cdf6000 */
    { cpu->cycles -= 36; PC = GET32(A(7)); A(7) += 4; }   /* 1CB8: 4e75 */
    return 0x1CB8;
}
static u32 run_1CBA(void)
{
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = v | b; N = r >> 15 & 1; Z = r == 0; V = 0; C = 0; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 1CBA: 8040 */
    { cpu->cycles -= 16; PC = GET32(A(7)); A(7) += 4; }   /* 1CBC: 4e75 */
    return 0x1CBC;
}
static u32 run_1CC2(void)
{
    { cpu->cycles -= 8; PC = 0x257Eu; }   /* 1CC2: 4efa08ba */
    return 0x1CC2;
}
static u32 run_1CC6(void)
{
    { cpu->cycles -= 8; PC = 0x263Au; }   /* 1CC6: 4efa0972 */
    return 0x1CC6;
}
static u32 run_1CD2(void)
{
    { cpu->cycles -= 8; PC = 0x271Au; }   /* 1CD2: 4efa0a46 */
    return 0x1CD2;
}
static u32 run_1CDE(void)
{
    { cpu->cycles -= 8; PC = 0x19D8u; }   /* 1CDE: 4efafcf8 */
    return 0x1CDE;
}
static u32 run_1CEE(void)
{
    { cpu->cycles -= 8; PC = 0x1D92u; }   /* 1CEE: 4efa00a2 */
    return 0x1CEE;
}
static u32 run_1CF2(void)
{
    { cpu->cycles -= 8; PC = 0x1DA0u; }   /* 1CF2: 4efa00ac */
    return 0x1CF2;
}
static u32 run_1CF6(void)
{
    { cpu->cycles -= 8; PC = 0x1DE4u; }   /* 1CF6: 4efa00ec */
    return 0x1CF6;
}
static u32 run_1D92(void)
{
    { A(7) -= 4; PUT32(A(7), 0x1D96u); cpu->cycles -= 18; PC = 0x53F4; }   /* 1D92: 61003660 */
    return 0x1D92;
}
static u32 run_1D96(void)
{
    { A(7) -= 4; PUT32(A(7), 0x1D9Au); cpu->cycles -= 18; PC = 0x542E; }   /* 1D96: 61003696 */
    return 0x1D96;
}
static u32 run_1D9A(void)
{
    { A(7) -= 4; PUT32(A(7), 0x1D9Eu); cpu->cycles -= 18; PC = 0x54AE; }   /* 1D9A: 61003712 */
    return 0x1D9A;
}
static u32 run_1D9E(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 1D9E: 4e75 */
    return 0x1D9E;
}
static u32 run_1DA0(void)
{
    cpu->cycles -= 0; PC = 0x1DA0; step_any();
    cpu->cycles -= 0; PC = 0x1DA2; step_any();
    return 0x1DA2;
}
static u32 run_1DA6(void)
{
    { A(7) -= 4; PUT32(A(7), 0x1DAAu); cpu->cycles -= 18; PC = 0x53F4; }   /* 1DA6: 6100364c */
    return 0x1DA6;
}
static u32 run_1DAA(void)
{
    { A(6) = 0x7000u; }   /* 1DAA: 4df87000 */
    { const u32 a = A(6) + 6202; const u32 v = GET16(a); D(1) = (D(1) & 0xFFFF0000u) | (v); }   /* 1DAE: 322e183a */
    { const u32 a = A(6) + 6200; const u32 v = GET16(a); D(2) = (D(2) & 0xFFFF0000u) | (v); }   /* 1DB2: 342e1838 */
    { u32 a = A(7); a -= 4; PUT32(a, D(2)); a -= 4; PUT32(a, D(1)); A(7) = a; }   /* 1DB6: 48e76000 */
    { A(7) -= 4; PUT32(A(7), 0x1DBEu); cpu->cycles -= 72; PC = 0x3EF8u; }   /* 1DBA: 4eba213c */
    return 0x1DBA;
}
static u32 run_1DBE(void)
{
    { A(7) -= 4; PUT32(A(7), 0x1DC2u); cpu->cycles -= 16; PC = 0x4048u; }   /* 1DBE: 4eba2288 */
    return 0x1DBE;
}
static u32 run_1DC2(void)
{
    { D(0) = 0x0u; }   /* 1DC2: 7000 */
    { A(0) = 0x780u; }   /* 1DC4: 41f80780 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1DC8: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1DCA: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1DCC: 20c0 */
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 1DCE: 20c0 */
    { u32 a = A(7); D(1) = GET32(a); a += 4; D(2) = GET32(a); a += 4; A(7) = a; }   /* 1DD0: 4cdf0006 */
    { const u32 v = (u16)D(1); const u32 to = A(6) + 6202; PUT16(to, v); }   /* 1DD4: 3d41183a */
    { const u32 v = (u16)D(2); const u32 to = A(6) + 6200; PUT16(to, v); N = v >> 15 & 1; Z = v == 0; V = 0; C = 0; }   /* 1DD8: 3d421838 */
    { A(7) -= 4; PUT32(A(7), 0x1DE0u); cpu->cycles -= 126; PC = 0x54AE; }   /* 1DDC: 610036d0 */
    return 0x1DDC;
}
static u32 run_1DE0(void)
{
    cpu->cycles -= 0; PC = 0x1DE0; step_any();
    return 0x1DE0;
}
static u32 run_1DE2(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 1DE2: 4e75 */
    return 0x1DE2;
}
static u32 run_1DE4(void)
{
    { A(6) = 0x7000u; }   /* 1DE4: 4df87000 */
    { const u32 a = A(0); const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 1DE8: 3010 */
    { const u32 b = 0x700u; const u32 v = (u16)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 1DEA: 02400700 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); X = r < v; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 1DEE: d040 */
    { const u32 a = A(0) + 1; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; }   /* 1DF0: 12280001 */
    { cpu->cycles -= 46; PC = !N ? 0x1E0A : 0x1DF6; }   /* 1DF4: 6a14 */
    return 0x1DF4;
}
static u32 run_1DF6(void)
{
    { const u32 a = A(6) + 1 + (u32)(s32)(s16)D(0); A(0) = a; }   /* 1DF6: 41f60001 */
    { D(7) = 0xFu; }   /* 1DFA: 7e0f */
    { D(0) = 0x3Fu; cpu->cycles -= 18; PC = 0x1DFE; }   /* 1DFC: 703f */
    return 0x1DFC;
}
static u32 run_1DFE(void)
{
    { const u32 a = A(0); const u32 v = GET8(a), b = (u8)D(0); const u32 r = v & b; N = r >> 7 & 1; Z = r == 0; V = 0; C = 0; PUT8(a, r); }   /* 1DFE: c110 */
    { const u32 a = A(0) + 32; A(0) = a; }   /* 1E00: 41e80020 */
    { cpu->cycles -= 30; PC = 0x1E08; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x1DFE; } }   /* 1E04: 51cffff8 */
    return 0x1E04;
}
static u32 run_1E08(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 1E08: 4e75 */
    return 0x1E08;
}
static u32 run_1E0A(void)
{
    { const u32 v = (u8)D(1); const u32 r = v >> 2, c = v >> 1 & 1; D(1) = (D(1) & 0xFFFFFF00u) | (r); }   /* 1E0A: e409 */
    { const u32 b = 0x10u; const u32 v = (u8)D(1); const u32 r = (u8)(v - b); C = v < b; D(1) = (D(1) & 0xFFFFFF00u) | (r); }   /* 1E0C: 04010010 */
    { cpu->cycles -= 24; PC = !C ? 0x1E18 : 0x1E12; }   /* 1E10: 6406 */
    return 0x1E10;
}
static u32 run_1E12(void)
{
    { const u32 v = (u8)D(1); const u32 r = (u8)~v; D(1) = (D(1) & 0xFFFFFF00u) | (r); }   /* 1E12: 4601 */
    { const u32 b = 0x10u; const u32 v = (u8)D(1); const u32 r = (u8)(v + b); D(1) = (D(1) & 0xFFFFFF00u) | (r); cpu->cycles -= 12; PC = 0x1E18; }   /* 1E14: 06010010 */
    return 0x1E14;
}
static u32 run_1E18(void)
{
    { const u32 v = (u8)D(1); D(3) = (D(3) & 0xFFFFFF00u) | (v); }   /* 1E18: 1601 */
    { const u32 b = 0xC0u; const u32 v = (u8)D(1); const u32 r = v | b; D(1) = (D(1) & 0xFFFFFF00u) | (r); }   /* 1E1A: 000100c0 */
    { const u32 a = A(6) + 1 + (u32)(s32)(s16)D(0); A(1) = a; }   /* 1E1E: 43f60001 */
    { D(7) = 0xFu; cpu->cycles -= 26; PC = 0x1E24; }   /* 1E22: 7e0f */
    return 0x1E22;
}
static u32 run_1E24(void)
{
    { const u32 v = (u8)D(1); const u32 to = A(1); PUT8(to, v); }   /* 1E24: 1281 */
    { const u32 a = A(1) + 32; A(1) = a; }   /* 1E26: 43e90020 */
    { cpu->cycles -= 26; PC = 0x1E2E; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x1E24; } }   /* 1E2A: 51cffff8 */
    return 0x1E2A;
}
static u32 run_1E2E(void)
{
    { const u32 a = A(6) + 6193; const u32 v = GET8(a); D(4) = (D(4) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; }   /* 1E2E: 182e1831 */
    { cpu->cycles -= 18; PC = !N ? 0x1E36 : 0x1E34; }   /* 1E32: 6a02 */
    return 0x1E32;
}
static u32 run_1E34(void)
{
    { D(3) = 0x0u; cpu->cycles -= 4; PC = 0x1E36; }   /* 1E34: 7600 */
    return 0x1E34;
}
static u32 run_1E36(void)
{
    { const u32 a = A(6) + 4096; A(0) = a; }   /* 1E36: 41ee1000 */
    { D(7) = 0x1Fu; }   /* 1E3A: 7e1f */
    { D(4) = 0x0u; cpu->cycles -= 16; PC = 0x1E3E; }   /* 1E3C: 7800 */
    return 0x1E3C;
}
static u32 run_1E3E(void)
{
    { const u32 a = A(0) + 6 + (u32)(s32)(s16)D(4); const u32 b = GET16(a), v = (u16)D(0); const u32 r = (u16)(v - b); Z = r == 0; }   /* 1E3E: b0704006 */
    { cpu->cycles -= 20; PC = !Z ? 0x1E62 : 0x1E44; }   /* 1E42: 661e */
    return 0x1E42;
}
static u32 run_1E44(void)
{
    { const u32 a = A(0) + 52 + (u32)(s32)(s16)D(4); const u32 v = GET8(a), b = 1u << 7; Z = !(v & b); }   /* 1E44: 083000074034 */
    { cpu->cycles -= 24; PC = !Z ? 0x1E62 : 0x1E4C; }   /* 1E4A: 6616 */
    return 0x1E4A;
}
static u32 run_1E4C(void)
{
    { const u32 v = (u16)D(4); const u32 r = v >> 1, c = v >> 0 & 1; D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 1E4C: e24c */
    { const u32 a = A(5) + 22 + (u32)(s32)(s16)D(4); const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 1E4E: 14354016 */
    { const u32 b = 0xE0u; const u32 v = (u8)D(2); const u32 r = v & b; D(2) = (D(2) & 0xFFFFFF00u) | (r); }   /* 1E52: 020200e0 */
    { const u32 b = (u8)D(3), v = (u8)D(2); const u32 r = v | b; D(2) = (D(2) & 0xFFFFFF00u) | (r); }   /* 1E56: 8403 */
    { const u32 v = (u8)D(2); const u32 to = A(5) + 22 + (u32)(s32)(s16)D(4); PUT8(to, v); }   /* 1E58: 1b824016 */
    { const u32 b = (u16)D(4), v = (u16)D(4); const u32 r = (u16)(v + b); D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 1E5C: d844 */
    { const u32 v = (u8)D(2); const u32 to = A(0) + 4 + (u32)(s32)(s16)D(4); PUT8(to, v); cpu->cycles -= 66; PC = 0x1E62; }   /* 1E5E: 11824004 */
    return 0x1E5E;
}
static u32 run_1E62(void)
{
    { const u32 b = 0x40u; const u32 v = (u16)D(4); const u32 r = (u16)(v + b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 15 & 1; C = r < v; X = r < v; D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 1E62: 06440040 */
    { cpu->cycles -= 18; PC = 0x1E6A; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x1E3E; } }   /* 1E66: 51cfffd6 */
    return 0x1E66;
}
static u32 run_1E6A(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 1E6A: 4e75 */
    return 0x1E6A;
}
static u32 run_1E6C(void)
{
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 1E6C: 1018 */
    { const u32 b = 0xE0u; const u32 v = (u8)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 1E6E: 020000e0 */
    { const u32 a = A(6) + 6286; const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 1E72: 142e188e */
    { const u32 b = 0x1Fu; const u32 v = (u8)D(2); const u32 r = v & b; D(2) = (D(2) & 0xFFFFFF00u) | (r); }   /* 1E76: 0202001f */
    { const u32 b = (u8)D(2), v = (u8)D(0); const u32 r = v | b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 1E7A: 8002 */
    { const u32 a = A(6) + 6193; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; }   /* 1E7C: 122e1831 */
    { cpu->cycles -= 58; PC = !N ? 0x1E86 : 0x1E82; }   /* 1E80: 6a04 */
    return 0x1E80;
}
static u32 run_1E82(void)
{
    { const u32 b = 0xE0u; const u32 v = (u8)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFFFF00u) | (r); cpu->cycles -= 8; PC = 0x1E86; }   /* 1E82: 020000e0 */
    return 0x1E82;
}
static u32 run_1E86(void)
{
    { const u32 v = (u8)D(0); const u32 to = A(6) + 6286; PUT8(to, v); }   /* 1E86: 1d40188e */
    { const u32 v = (u8)D(0); const u32 to = A(5) + 535; PUT8(to, v); }   /* 1E8A: 1b400217 */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 1E8E: 1018 */
    { const u32 b = 0xE0u; const u32 v = (u8)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 1E90: 020000e0 */
    { const u32 a = A(6) + 6287; const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 1E94: 142e188f */
    { const u32 b = 0x1Fu; const u32 v = (u8)D(2); const u32 r = v & b; D(2) = (D(2) & 0xFFFFFF00u) | (r); }   /* 1E98: 0202001f */
    { const u32 b = (u8)D(2), v = (u8)D(0); const u32 r = v | b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 1E9C: 8002 */
    { const u32 v = (u8)D(1); D(1) = (D(1) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; }   /* 1E9E: 1201 */
    { cpu->cycles -= 74; PC = !N ? 0x1EA6 : 0x1EA2; }   /* 1EA0: 6a04 */
    return 0x1EA0;
}
static u32 run_1EA2(void)
{
    { const u32 b = 0xE0u; const u32 v = (u8)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFFFF00u) | (r); cpu->cycles -= 8; PC = 0x1EA6; }   /* 1EA2: 020000e0 */
    return 0x1EA2;
}
static u32 run_1EA6(void)
{
    { const u32 v = (u8)D(0); const u32 to = A(6) + 6287; PUT8(to, v); }   /* 1EA6: 1d40188f */
    { const u32 v = (u8)D(0); const u32 to = A(5) + 567; PUT8(to, v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 1EAA: 1b400237 */
    { cpu->cycles -= 36; PC = GET32(A(7)); A(7) += 4; }   /* 1EAE: 4e75 */
    return 0x1EAE;
}
static u32 run_1EB0(void)
{
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 1EB0: 1018 */
    { const u32 b = 0x1Fu; const u32 v = (u8)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 1EB2: 0200001f */
    { const u32 a = A(6) + 6286; const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 1EB6: 142e188e */
    { const u32 b = 0xE0u; const u32 v = (u8)D(2); const u32 r = v & b; D(2) = (D(2) & 0xFFFFFF00u) | (r); }   /* 1EBA: 020200e0 */
    { const u32 b = (u8)D(2), v = (u8)D(0); const u32 r = v | b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 1EBE: 8002 */
    { const u32 a = A(6) + 6193; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; }   /* 1EC0: 122e1831 */
    { cpu->cycles -= 58; PC = !N ? 0x1ECA : 0x1EC6; }   /* 1EC4: 6a04 */
    return 0x1EC4;
}
static u32 run_1EC6(void)
{
    { const u32 b = 0xE0u; const u32 v = (u8)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFFFF00u) | (r); cpu->cycles -= 8; PC = 0x1ECA; }   /* 1EC6: 020000e0 */
    return 0x1EC6;
}
static u32 run_1ECA(void)
{
    { const u32 v = (u8)D(0); const u32 to = A(6) + 6286; PUT8(to, v); }   /* 1ECA: 1d40188e */
    { const u32 v = (u8)D(0); const u32 to = A(5) + 535; PUT8(to, v); }   /* 1ECE: 1b400217 */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 1ED2: 1018 */
    { const u32 b = 0x1Fu; const u32 v = (u8)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 1ED4: 0200001f */
    { const u32 a = A(6) + 6287; const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 1ED8: 142e188f */
    { const u32 b = 0xE0u; const u32 v = (u8)D(2); const u32 r = v & b; D(2) = (D(2) & 0xFFFFFF00u) | (r); }   /* 1EDC: 020200e0 */
    { const u32 b = (u8)D(2), v = (u8)D(0); const u32 r = v | b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 1EE0: 8002 */
    { const u32 v = (u8)D(1); D(1) = (D(1) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; }   /* 1EE2: 1201 */
    { cpu->cycles -= 74; PC = !N ? 0x1EEA : 0x1EE6; }   /* 1EE4: 6a04 */
    return 0x1EE4;
}
static u32 run_1EE6(void)
{
    { const u32 b = 0xE0u; const u32 v = (u8)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFFFF00u) | (r); cpu->cycles -= 8; PC = 0x1EEA; }   /* 1EE6: 020000e0 */
    return 0x1EE6;
}
static u32 run_1EEA(void)
{
    { const u32 v = (u8)D(0); const u32 to = A(6) + 6287; PUT8(to, v); }   /* 1EEA: 1d40188f */
    { const u32 v = (u8)D(0); const u32 to = A(5) + 567; PUT8(to, v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 1EEE: 1b400237 */
    { cpu->cycles -= 36; PC = GET32(A(7)); A(7) += 4; }   /* 1EF2: 4e75 */
    return 0x1EF2;
}
static u32 run_1EF4(void)
{
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 1EF4: 1018 */
    { const u32 b = 0xFu; const u32 v = (u16)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 1EF6: 0240000f */
    { const u32 v = (u8)D(0); const u32 to = A(5) + 1025; PUT8(to, v); }   /* 1EFA: 1b400401 */
    { const u32 v = (u16)D(0); PUT16(0x7F6u, v); N = v >> 15 & 1; Z = v == 0; V = 0; C = 0; }   /* 1EFE: 31c007f6 */
    { cpu->cycles -= 52; PC = GET32(A(7)); A(7) += 4; }   /* 1F02: 4e75 */
    return 0x1F02;
}
static u32 run_24E6(void)
{
    { A(2) = 0x500u; }   /* 24E6: 45f80500 */
    { D(5) = 0x1Fu; cpu->cycles -= 12; PC = 0x24EC; }   /* 24EA: 7a1f */
    return 0x24EA;
}
static u32 run_24EC(void)
{
    { const u32 a = A(2); const u32 v = GET8(a); D(4) = (D(4) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; V = 0; C = 0; }   /* 24EC: 1812 */
    { cpu->cycles -= 14; PC = !(!N) ? 0x250C : 0x24F0; }   /* 24EE: 6b1c */
    return 0x24EE;
}
static u32 run_24F0(void)
{
    { const u32 v = (u8)D(4); D(6) = (D(6) & 0xFFFFFF00u) | (v); }   /* 24F0: 1c04 */
    { const u32 b = 0x70u; const u32 v = (u8)D(4); const u32 r = v & b; D(4) = (D(4) & 0xFFFFFF00u) | (r); }   /* 24F2: 02040070 */
    { const u32 b = 0x10u; const u32 v = (u8)D(4); const u32 r = (u8)(v - b); N = r >> 7 & 1; Z = r == 0; V = ((v ^ b) & (v ^ r)) >> 7 & 1; C = v < b; }   /* 24F6: 0c040010 */
    { cpu->cycles -= 26; PC = !Z ? 0x2504 : 0x24FC; }   /* 24FA: 6608 */
    return 0x24FA;
}
static u32 run_24FC(void)
{
    { const u32 b = 0xFu; const u32 v = (u8)D(6); const u32 r = v & b; D(6) = (D(6) & 0xFFFFFF00u) | (r); }   /* 24FC: 0206000f */
    { const u32 b = (u8)D(6), v = (u8)D(2); const u32 r = (u8)(v - b); N = r >> 7 & 1; Z = r == 0; V = ((v ^ b) & (v ^ r)) >> 7 & 1; C = v < b; }   /* 2500: b406 */
    { cpu->cycles -= 18; PC = !(!Z) ? 0x2530 : 0x2504; }   /* 2502: 672c */
    return 0x2502;
}
static u32 run_2504(void)
{
    { const u32 a = A(2) + 8; A(2) = a; }   /* 2504: 45ea0008 */
    { cpu->cycles -= 18; PC = 0x250C; if (!(!(1))) { const u32 n = D(5) - 1 & 0xFFFF; D(5) = (D(5) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x24EC; } }   /* 2508: 51cdffe2 */
    return 0x2508;
}
static u32 run_250C(void)
{
    { const u32 v = GET8(0x423u), b = 1u << 6; Z = !(v & b); PUT8(0x423u, v | b); }   /* 250C: 08f800060423 */
    cpu->cycles -= 20; PC = 0x2512; step_any();
    return 0x2512;
}
static u32 run_2516(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 2516: 4e75 */
    return 0x2516;
}
static u32 run_2518(void)
{
    { const u32 v = GET8(0x421u), b = 1u << 2; Z = !(v & b); PUT8(0x421u, v | b); }   /* 2518: 08f800020421 */
    cpu->cycles -= 20; PC = 0x251E; step_any();
    return 0x251E;
}
static u32 run_2522(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 2522: 4e75 */
    return 0x2522;
}
static u32 run_2524(void)
{
    { const u32 v = GET8(0x422u), b = 1u << 0; Z = !(v & b); PUT8(0x422u, v | b); }   /* 2524: 08f800000422 */
    cpu->cycles -= 20; PC = 0x252A; step_any();
    return 0x252A;
}
static u32 run_252E(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 252E: 4e75 */
    return 0x252E;
}
static u32 run_2530(void)
{
    { const u32 v = GET8(0x423u), b = 1u << 6; PUT8(0x423u, v & ~b); }   /* 2530: 08b800060423 */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); D(2) = v; }   /* 2536: 241a */
    { const u32 a = A(2); A(2) += 1; const u32 v = GET8(a); D(4) = (D(4) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; V = 0; C = 0; }   /* 2538: 181a */
    { cpu->cycles -= 46; PC = !N ? 0x2524 : 0x253C; }   /* 253A: 6ae8 */
    return 0x253A;
}
static u32 run_253C(void)
{
    { const u32 v = GET8(0x422u), b = 1u << 0; PUT8(0x422u, v & ~b); }   /* 253C: 08b800000422 */
    { const u32 b = 0xFFFFFu; const u32 v = D(2); const u32 r = v & b; D(2) = r; }   /* 2542: 0282000fffff */
    { const u32 v = D(2); A(2) = (u32)(s32)(s32)v; }   /* 2548: 2442 */
    { const u32 b = 0xFFu; const u32 v = (u16)D(3); const u32 r = v & b; D(3) = (D(3) & 0xFFFF0000u) | (r); }   /* 254A: 024300ff */
    { const u32 a = A(2); const u32 b = GET16(a), v = (u16)D(3); const u32 r = (u16)(v - b); N = r >> 15 & 1; V = ((v ^ b) & (v ^ r)) >> 15 & 1; C = v < b; }   /* 254E: b652 */
    { cpu->cycles -= 58; PC = !C ? 0x2518 : 0x2552; }   /* 2550: 64c6 */
    return 0x2550;
}
static u32 run_2552(void)
{
    { const u32 v = GET8(0x421u), b = 1u << 2; PUT8(0x421u, v & ~b); }   /* 2552: 08b800020421 */
    { const u32 b = (u16)D(3), v = (u16)D(3); const u32 r = (u16)(v + b); D(3) = (D(3) & 0xFFFF0000u) | (r); }   /* 2558: d643 */
    { const u32 b = (u16)D(3), v = (u16)D(3); const u32 r = (u16)(v + b); X = r < v; D(3) = (D(3) & 0xFFFF0000u) | (r); }   /* 255A: d643 */
    { const u32 a = A(2) + 2 + (u32)(s32)(s16)D(3); const u32 b = (u32)(s32)(s32)GET32(a); A(2) += b; }   /* 255C: d5f23002 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = v | b; N = r >> 15 & 1; Z = r == 0; V = 0; C = 0; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 2560: 8040 */
    { cpu->cycles -= 66; PC = GET32(A(7)); A(7) += 4; }   /* 2562: 4e75 */
    return 0x2562;
}
static u32 run_257E(void)
{
    { D(0) = 0x0u; }   /* 257E: 7000 */
    { const u32 a = A(0); const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 2580: 1010 */
    { const u32 b = 0x7u; const u32 v = (u16)D(0); const u32 r = (u16)(v - b); Z = r == 0; C = v < b; }   /* 2582: 0c400007 */
    { cpu->cycles -= 30; PC = !C && !Z ? 0x2632 : 0x258A; }   /* 2586: 620000aa */
    return 0x2586;
}
static u32 run_258A(void)
{
    { A(7) -= 4; PUT32(A(7), 0x258Eu); cpu->cycles -= 18; PC = 0x26FE; }   /* 258A: 61000172 */
    return 0x258A;
}
static u32 run_258E(void)
{
    { A(7) -= 4; PUT32(A(7), 0x2592u); cpu->cycles -= 18; PC = 0x54D4; }   /* 258E: 61002f44 */
    return 0x258E;
}
static u32 run_2592(void)
{
    { u32 a = A(7); a -= 4; PUT32(a, A(1)); a -= 4; PUT32(a, A(0)); a -= 4; PUT32(a, D(7)); a -= 4; PUT32(a, D(6)); a -= 4; PUT32(a, D(5)); a -= 4; PUT32(a, D(4)); a -= 4; PUT32(a, D(3)); a -= 4; PUT32(a, D(2)); a -= 4; PUT32(a, D(1)); a -= 4; PUT32(a, D(0)); A(7) = a; }   /* 2592: 48e7ffc0 */
    { const u32 v = 0x9900u; A(0) = (u32)(s32)(s32)v; }   /* 2596: 207c00009900 */
    { const u32 v = A(6); A(1) = (u32)(s32)(s32)v; }   /* 259C: 224e */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 259E: d040 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 25A0: d040 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 25A2: d040 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 25A4: d040 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 25A6: d040 */
    { const u32 b = (u32)(s32)(s16)(u16)D(0); A(0) += b; }   /* 25A8: d0c0 */
    { const u32 b = (u32)(s32)(s16)(u16)D(0); A(0) += b; }   /* 25AA: d0c0 */
    { const u32 b = (u32)(s32)(s16)(u16)D(0); A(0) += b; }   /* 25AC: d0c0 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 25AE: d040 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 25B0: d040 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 25B2: d040 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); X = r < v; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 25B4: d040 */
    { const u32 b = (u32)(s32)(s16)(u16)D(0); A(1) += b; }   /* 25B6: d2c0 */
    { D(1) = 0x0u; }   /* 25B8: 7200 */
    { const u32 v = (u16)D(1); const u32 to = A(6) + 6144; PUT16(to, v); }   /* 25BA: 3d411800 */
    { const u32 v = (u16)D(1); const u32 to = A(6) + 6154; PUT16(to, v); }   /* 25BE: 3d41180a */
    { const u32 v = (u16)D(1); const u32 to = A(0) + 64; PUT16(to, v); }   /* 25C2: 31410040 */
    { const u32 v = (u16)D(1); const u32 to = A(0) + 66; PUT16(to, v); }   /* 25C6: 31410042 */
    { const u32 v = (u16)D(1); const u32 to = A(0) + 68; PUT16(to, v); }   /* 25CA: 31410044 */
    { const u32 v = (u16)D(1); const u32 to = A(0) + 70; PUT16(to, v); }   /* 25CE: 31410046 */
    { const u32 v = (u16)D(1); const u32 to = A(0) + 74; PUT16(to, v); cpu->cycles -= 260; PC = 0x25D6; }   /* 25D2: 3141004a */
    return 0x25D2;
}
static u32 run_25D6(void)
{
    { D(7) = 0xFu; cpu->cycles -= 4; PC = 0x25D8; }   /* 25D6: 7e0f */
    return 0x25D6;
}
static u32 run_25D8(void)
{
    { D(1) = 0x0u; }   /* 25D8: 7200 */
    { const u32 v = (u8)D(1); const u32 to = A(1) + 0; PUT8(to, v); }   /* 25DA: 13410000 */
    { const u32 v = (u8)D(1); const u32 to = A(1) + 1; PUT8(to, v); }   /* 25DE: 13410001 */
    { const u32 v = (u8)D(1); const u32 to = A(1) + 3; PUT8(to, v); }   /* 25E2: 13410003 */
    { const u32 v = D(1); const u32 to = A(1) + 4; PUT32(to, v); }   /* 25E6: 23410004 */
    { const u32 v = (u16)D(1); const u32 to = A(1) + 8; PUT16(to, v); }   /* 25EA: 33410008 */
    { D(1) = 0x7Fu; }   /* 25EE: 727f */
    { const u32 v = (u16)D(1); const u32 to = A(1) + 16; PUT16(to, v); }   /* 25F0: 33410010 */
    { const u32 v = (u16)D(1); const u32 to = A(1) + 18; PUT16(to, v); }   /* 25F4: 33410012 */
    { const u32 v = (u16)D(1); const u32 to = A(1) + 20; PUT16(to, v); }   /* 25F8: 33410014 */
    { const u32 v = (u16)D(1); const u32 to = A(1) + 24; PUT16(to, v); }   /* 25FC: 33410018 */
    { const u32 v = (u16)D(1); const u32 to = A(1) + 26; PUT16(to, v); }   /* 2600: 3341001a */
    { const u32 v = (u16)A(0); D(1) = (D(1) & 0xFFFF0000u) | (v); }   /* 2604: 3208 */
    { const u32 v = D(1); const u32 to = A(1) + 28; PUT32(to, v); }   /* 2606: 2341001c */
    { const u32 b = (u32)(s32)(s16)0x20u; A(1) += b; }   /* 260A: d2fc0020 */
    { cpu->cycles -= 174; PC = 0x2612; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x25D8; } }   /* 260E: 51cfffc8 */
    return 0x260E;
}
static u32 run_2612(void)
{
    { u32 a = A(7); D(0) = GET32(a); a += 4; D(1) = GET32(a); a += 4; D(2) = GET32(a); a += 4; D(3) = GET32(a); a += 4; D(4) = GET32(a); a += 4; D(5) = GET32(a); a += 4; D(6) = GET32(a); a += 4; D(7) = GET32(a); a += 4; A(0) = GET32(a); a += 4; A(1) = GET32(a); a += 4; A(7) = a; }   /* 2612: 4cdf03ff */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 2616: 1018 */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 2618: 1418 */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(3) = (D(3) & 0xFFFFFF00u) | (v); }   /* 261A: 1618 */
    { const u32 v = (u8)D(3); D(1) = (D(1) & 0xFFFFFF00u) | (v); C = 0; }   /* 261C: 1203 */
    { A(7) -= 4; PUT32(A(7), 0x2622u); cpu->cycles -= 134; PC = 0x24E6; }   /* 261E: 6100fec6 */
    return 0x261E;
}
static u32 run_2622(void)
{
    { cpu->cycles -= 6; PC = !(!C) ? 0x2632 : 0x2624; }   /* 2622: 650e */
    return 0x2622;
}
static u32 run_2624(void)
{
    { const u32 v = (u8)D(1); D(3) = (D(3) & 0xFFFFFF00u) | (v); }   /* 2624: 1601 */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 2626: 1218 */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 2628: 1418 */
    { const u32 v = A(2); A(0) = (u32)(s32)(s32)v; }   /* 262A: 204a */
    { D(7) = 0x0u; N = 0x0u >> 7 & 1; Z = 0x0u == 0; V = 0; C = 0; }   /* 262C: 7e00 */
    { A(7) -= 4; PUT32(A(7), 0x2632u); cpu->cycles -= 46; PC = 0x4B42; }   /* 262E: 61002512 */
    return 0x262E;
}
static u32 run_2632(void)
{
    { (void)GET16(0x7F4u); PUT16(0x7F4u, 0); }   /* 2632: 427807f4 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = v | b; N = r >> 15 & 1; Z = r == 0; V = 0; C = 0; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 2636: 8040 */
    { cpu->cycles -= 32; PC = GET32(A(7)); A(7) += 4; }   /* 2638: 4e75 */
    return 0x2638;
}
static u32 run_263A(void)
{
    { D(0) = 0x0u; }   /* 263A: 7000 */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 263C: 1018 */
    { const u32 b = 0x7u; const u32 v = (u16)D(0); const u32 r = (u16)(v - b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ b) & (v ^ r)) >> 15 & 1; C = v < b; }   /* 263E: 0c400007 */
    { cpu->cycles -= 30; PC = !C && !Z ? 0x26B0 : 0x2646; }   /* 2642: 6200006c */
    return 0x2642;
}
static u32 run_2646(void)
{
    { const u32 v = 0x781u; A(1) = (u32)(s32)(s16)v; }   /* 2646: 327c0781 */
    { const u32 b = (u32)(s32)(s16)(u16)D(0); A(1) += b; }   /* 264A: d2c0 */
    { const u32 b = (u32)(s32)(s16)(u16)D(0); A(1) += b; }   /* 264C: d2c0 */
    { const u32 a = A(1); (void)GET8(a); const u32 v = !(1) ? 0xFF : 0; PUT8(a, v); }   /* 264E: 51d1 */
    { A(7) -= 4; PUT32(A(7), 0x2654u); cpu->cycles -= 54; PC = 0x26FE; }   /* 2650: 610000ac */
    return 0x2650;
}
static u32 run_2654(void)
{
    { A(7) -= 4; PUT32(A(7), 0x2658u); cpu->cycles -= 18; PC = 0x54D4; }   /* 2654: 61002e7e */
    return 0x2654;
}
static u32 run_2658(void)
{
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 2658: 1218 */
    { const u32 v = (u16)D(0); D(3) = (D(3) & 0xFFFF0000u) | (v); }   /* 265A: 3600 */
    { A(7) -= 4; PUT32(A(7), 0x2660u); cpu->cycles -= 30; PC = 0x24E6; }   /* 265C: 6100fe88 */
    return 0x265C;
}
static u32 run_2660(void)
{
    { const u32 v = A(2); A(0) = (u32)(s32)(s32)v; }   /* 2660: 204a */
    { u32 a = A(7); a -= 4; PUT32(a, A(6)); a -= 4; PUT32(a, D(1)); a -= 4; PUT32(a, D(0)); A(7) = a; }   /* 2662: 48e7c002 */
    { D(7) = 0x5u; N = 0x5u >> 7 & 1; Z = 0x5u == 0; V = 0; C = 0; }   /* 2666: 7e05 */
    { A(7) -= 4; PUT32(A(7), 0x266Cu); cpu->cycles -= 58; PC = 0x4B42; }   /* 2668: 610024d8 */
    return 0x2668;
}
static u32 run_266C(void)
{
    { u32 a = A(7); D(0) = GET32(a); a += 4; D(1) = GET32(a); a += 4; A(6) = GET32(a); a += 4; A(7) = a; }   /* 266C: 4cdf4003 */
    { const u32 v = (u8)D(1); D(1) = (D(1) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 2670: 1201 */
    { cpu->cycles -= 42; PC = !N ? 0x26B0 : 0x2674; }   /* 2672: 6a3c */
    return 0x2672;
}
static u32 run_2674(void)
{
    { const u32 v = (u8)D(0); const u32 r = (u8)(v << 5), c = v >> 3 & 1; X = c; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 2674: eb08 */
    { const u32 v = 0x9900u; A(1) = (u32)(s32)(s32)v; }   /* 2676: 227c00009900 */
    { const u32 b = (u32)(s32)(s16)(u16)D(0); A(1) += b; }   /* 267C: d2c0 */
    { const u32 b = (u32)(s32)(s16)(u16)D(0); A(1) += b; }   /* 267E: d2c0 */
    { const u32 b = (u32)(s32)(s16)(u16)D(0); A(1) += b; }   /* 2680: d2c0 */
    { const u32 a = A(1) + 64; (void)GET16(a); PUT16(a, 0); N = 0u >> 15 & 1; Z = 0u == 0; V = 0; C = 0; }   /* 2682: 42690040 */
    cpu->cycles -= 68; PC = 0x2686; step_any();
    cpu->cycles -= 0; PC = 0x2688; step_any();
    return 0x2688;
}
static u32 run_268C(void)
{
    { D(1) = 0x0u; }   /* 268C: 7200 */
    { const u32 a = A(6) + 6208; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 268E: 122e1840 */
    { const u32 a = A(6) + 6208; const u32 v = GET8(a), b = 1; const u32 r = (u8)(v + b); PUT8(a, r); }   /* 2692: 522e1840 */
    { const u32 a = A(6) + 6656; A(0) = a; }   /* 2696: 41ee1a00 */
    { const u32 b = (u16)D(1), v = (u16)D(1); const u32 r = (u16)(v + b); D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 269A: d241 */
    { const u32 b = (u16)D(1), v = (u16)D(1); const u32 r = (u16)(v + b); X = r < v; D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 269C: d241 */
    { const u32 b = (u32)(s32)(s16)(u16)D(1); A(0) += b; }   /* 269E: d0c1 */
    { const u32 v = 0x3u; const u32 to = A(0); A(0) += 1; PUT8(to, v); }   /* 26A0: 10fc0003 */
    { const u32 v = (u8)D(0); const u32 to = A(0); A(0) += 1; PUT8(to, v); }   /* 26A4: 10c0 */
    { const u32 v = 0x78u; const u32 to = A(0); A(0) += 1; PUT8(to, v); }   /* 26A6: 10fc0078 */
    { const u32 v = 0x40u; const u32 to = A(0); A(0) += 1; PUT8(to, v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 26AA: 10fc0040 */
    cpu->cycles -= 100; PC = 0x26AE; step_any();
    return 0x26AE;
}
static u32 run_26B0(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 26B0: 4e75 */
    return 0x26B0;
}
static u32 run_26FE(void)
{
    { u32 a = A(7); a -= 4; PUT32(a, A(1)); a -= 4; PUT32(a, D(0)); A(7) = a; }   /* 26FE: 48e78040 */
    { const u32 v = 0x9900u; A(1) = (u32)(s32)(s32)v; }   /* 2702: 227c00009900 */
    { const u32 v = (u16)D(0); const u32 r = (u16)(v << 5), c = v >> 11 & 1; V = 0; C = c; X = c; N = r >> 15; Z = r == 0; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 2708: eb48 */
    { const u32 b = (u32)(s32)(s16)(u16)D(0); A(1) += b; }   /* 270A: d2c0 */
    { const u32 b = (u32)(s32)(s16)(u16)D(0); A(1) += b; }   /* 270C: d2c0 */
    { const u32 b = (u32)(s32)(s16)(u16)D(0); A(1) += b; }   /* 270E: d2c0 */
    { const u32 a = A(1) + 76; (void)GET8(a); const u32 v = !(1) ? 0xFF : 0; PUT8(a, v); }   /* 2710: 51e9004c */
    { u32 a = A(7); D(0) = GET32(a); a += 4; A(1) = GET32(a); a += 4; A(7) = a; }   /* 2714: 4cdf0201 */
    { cpu->cycles -= 128; PC = GET32(A(7)); A(7) += 4; }   /* 2718: 4e75 */
    return 0x2718;
}
static u32 run_271A(void)
{
    { u32 a = A(7); a -= 4; PUT32(a, A(2)); a -= 4; PUT32(a, A(1)); A(7) = a; }   /* 271A: 48e70060 */
    { const u32 v = 0x9900u; A(1) = (u32)(s32)(s32)v; }   /* 271E: 227c00009900 */
    { const u32 v = 0x780u; A(2) = (u32)(s32)(s16)v; }   /* 2724: 347c0780 */
    { D(0) = 0x0u; }   /* 2728: 7000 */
    { D(1) = 0x0u; }   /* 272A: 7200 */
    { D(2) = 0x0u; }   /* 272C: 7400 */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 272E: 1018 */
    { const u32 b = 0x7u; const u32 v = (u16)D(0); const u32 r = (u16)(v - b); Z = r == 0; C = v < b; }   /* 2730: 0c400007 */
    { cpu->cycles -= 82; PC = !C && !Z ? 0x2790 : 0x2738; }   /* 2734: 6200005a */
    return 0x2734;
}
static u32 run_2738(void)
{
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 2738: d040 */
    { const u32 b = (u32)(s32)(s16)(u16)D(0); A(2) += b; }   /* 273A: d4c0 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 273C: d040 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 273E: d040 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 2740: d040 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 2742: d040 */
    { const u32 b = (u32)(s32)(s16)(u16)D(0); A(1) += b; }   /* 2744: d2c0 */
    { const u32 b = (u32)(s32)(s16)(u16)D(0); A(1) += b; }   /* 2746: d2c0 */
    { const u32 b = (u32)(s32)(s16)(u16)D(0); A(1) += b; }   /* 2748: d2c0 */
    { const u32 v = (u16)D(0); const u32 r = (u16)(v << 4), c = v >> 12 & 1; X = c; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 274A: e948 */
    { D(1) = 0x0u; }   /* 274C: 7200 */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 274E: 1218 */
    { const u32 v = (u16)D(1); const u32 to = A(1) + 66; PUT16(to, v); }   /* 2750: 33410042 */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); Z = v == 0; }   /* 2754: 1418 */
    { cpu->cycles -= 104; PC = !(!Z) ? 0x2778 : 0x2758; }   /* 2756: 6720 */
    return 0x2756;
}
static u32 run_2758(void)
{
    { const u32 v = (u16)D(2); const u32 to = A(1) + 68; PUT16(to, v); }   /* 2758: 33420044 */
    { const u32 v = (u16)D(2); const u32 to = A(1) + 70; PUT16(to, v); }   /* 275C: 33420046 */
    { D(3) = 0x0u; }   /* 2760: 7600 */
    { D(2) = 0x1u; }   /* 2762: 7401 */
    { const u32 a = A(1) + 72; const u32 b = GET16(a), v = (u16)D(1); const u32 r = (u16)(v - b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ b) & (v ^ r)) >> 15 & 1; C = v < b; X = v < b; D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 2764: 92690048 */
    { cpu->cycles -= 54; PC = !(!Z) ? 0x2790 : 0x276C; }   /* 2768: 67000026 */
    return 0x2768;
}
static u32 run_276C(void)
{
    cpu->cycles -= 0; PC = 0x276C; step_any();
    { const u32 b = (u16)D(3), v = (u16)D(3); const u32 r = (u16)(v + b); D(3) = (D(3) & 0xFFFF0000u) | (r); }   /* 276E: d643 */
    { const u32 b = (u16)D(3), v = (u16)D(2); const u32 r = (u16)(v - b); X = v < b; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 2770: 9443 */
    { const u32 v = (u16)D(2); const u32 to = A(1) + 64; PUT16(to, v); }   /* 2772: 33420040 */
    { cpu->cycles -= 26; PC = 0x2790; }   /* 2776: 6018 */
    return 0x2776;
}
static u32 run_2778(void)
{
    { const u32 v = (u16)D(1); Z = v == 0; }   /* 2778: 4a41 */
    { cpu->cycles -= 10; PC = !(!Z) ? 0x2790 : 0x277C; }   /* 277A: 6714 */
    return 0x277A;
}
static u32 run_277C(void)
{
    { const u32 a = A(1) + 64; (void)GET16(a); PUT16(a, 0); }   /* 277C: 42690040 */
    { const u32 a = A(2); const u32 v = GET8(a), b = 1u << 2; PUT8(a, v & ~b); }   /* 2780: 08920002 */
    { const u32 a = A(1) + 66; const u32 v = GET16(a); D(1) = (D(1) & 0xFFFF0000u) | (v); }   /* 2784: 32290042 */
    { const u32 v = (u16)D(1); const u32 to = A(1) + 72; PUT16(to, v); }   /* 2788: 33410048 */
    { A(7) -= 4; PUT32(A(7), 0x2790u); cpu->cycles -= 74; PC = 0x280E; }   /* 278C: 61000080 */
    return 0x278C;
}
static u32 run_2790(void)
{
    { u32 a = A(7); A(1) = GET32(a); a += 4; A(2) = GET32(a); a += 4; A(7) = a; }   /* 2790: 4cdf0600 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = v | b; N = r >> 15 & 1; Z = r == 0; V = 0; C = 0; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 2794: 8040 */
    { cpu->cycles -= 40; PC = GET32(A(7)); A(7) += 4; }   /* 2796: 4e75 */
    return 0x2796;
}
static u32 run_2798(void)
{
    { D(0) = 0x0u; }   /* 2798: 7000 */
    { D(4) = 0x0u; }   /* 279A: 7800 */
    { D(7) = 0x7u; }   /* 279C: 7e07 */
    { const u32 v = 0x9900u; A(1) = (u32)(s32)(s32)v; }   /* 279E: 227c00009900 */
    { const u32 v = A(2); const u32 to = A(7) -= 4; PUT32(to, v); }   /* 27A4: 2f0a */
    { const u32 v = 0x780u; A(2) = (u32)(s32)(s16)v; cpu->cycles -= 44; PC = 0x27AA; }   /* 27A6: 347c0780 */
    return 0x27A6;
}
static u32 run_27AA(void)
{
    { const u32 a = A(1) + 76; const u32 v = GET8(a); Z = v == 0; }   /* 27AA: 4a29004c */
    { cpu->cycles -= 18; PC = !Z ? 0x27FC : 0x27B0; }   /* 27AE: 664c */
    return 0x27AE;
}
static u32 run_27B0(void)
{
    { const u32 a = A(1) + 64; const u32 v = GET16(a); D(1) = (D(1) & 0xFFFF0000u) | (v); Z = v == 0; }   /* 27B0: 32290040 */
    { cpu->cycles -= 18; PC = !(!Z) ? 0x27FC : 0x27B6; }   /* 27B4: 6746 */
    return 0x27B4;
}
static u32 run_27B6(void)
{
    { const u32 a = A(2); const u32 v = GET8(a); Z = v == 0; }   /* 27B6: 4a12 */
    { cpu->cycles -= 14; PC = !(!Z) ? 0x27BE : 0x27BA; }   /* 27B8: 6704 */
    return 0x27B8;
}
static u32 run_27BA(void)
{
    { const u32 a = A(2); const u32 v = GET8(a), b = 1u << 2; PUT8(a, v | b); cpu->cycles -= 16; PC = 0x27BE; }   /* 27BA: 08d20002 */
    return 0x27BA;
}
static u32 run_27BE(void)
{
    { const u32 a = A(1) + 70; const u32 v = GET16(a), b = 1; const u32 r = (u16)(v - b); Z = r == 0; PUT16(a, r); }   /* 27BE: 53690046 */
    { cpu->cycles -= 22; PC = !Z ? 0x27FC : 0x27C4; }   /* 27C2: 6638 */
    return 0x27C2;
}
static u32 run_27C4(void)
{
    { const u32 b = 0x8000u; const u32 v = (u16)D(1); const u32 r = (u16)(v - b); Z = r == 0; }   /* 27C4: 0c418000 */
    { cpu->cycles -= 14; PC = !(!Z) ? 0x27FC : 0x27CA; }   /* 27C8: 6732 */
    return 0x27C8;
}
static u32 run_27CA(void)
{
    { const u32 a = A(1) + 76; const u32 v = GET8(a); Z = v == 0; }   /* 27CA: 4a29004c */
    { cpu->cycles -= 18; PC = !Z ? 0x27FC : 0x27D0; }   /* 27CE: 662c */
    return 0x27CE;
}
static u32 run_27D0(void)
{
    { const u32 a = A(1) + 72; const u32 b = GET16(a), v = (u16)D(1); const u32 r = (u16)(v + b); D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 27D0: d2690048 */
    { const u32 v = (u16)D(1); const u32 to = A(1) + 72; PUT16(to, v); }   /* 27D4: 33410048 */
    { const u32 a = A(1) + 66; const u32 b = GET16(a), v = (u16)D(1); const u32 r = (u16)(v - b); Z = r == 0; }   /* 27D8: b2690042 */
    { cpu->cycles -= 42; PC = !Z ? 0x27F2 : 0x27DE; }   /* 27DC: 6614 */
    return 0x27DC;
}
static u32 run_27DE(void)
{
    { const u32 a = A(1) + 64; (void)GET16(a); PUT16(a, 0); }   /* 27DE: 42690040 */
    { const u32 a = A(2); const u32 v = GET8(a), b = 1u << 2; PUT8(a, v & ~b); }   /* 27E2: 08920002 */
    { const u32 v = (u16)D(1); Z = v == 0; }   /* 27E6: 4a41 */
    { cpu->cycles -= 42; PC = !Z ? 0x27F2 : 0x27EA; }   /* 27E8: 6608 */
    return 0x27E8;
}
static u32 run_27EA(void)
{
    { const u32 v = 0x8000u; const u32 to = A(1) + 74; PUT16(to, v); }   /* 27EA: 337c8000004a */
    { cpu->cycles -= 22; PC = 0x27FC; }   /* 27F0: 600a */
    return 0x27F0;
}
static u32 run_27F2(void)
{
    { A(7) -= 4; PUT32(A(7), 0x27F6u); cpu->cycles -= 18; PC = 0x280E; }   /* 27F2: 6100001a */
    return 0x27F2;
}
static u32 run_27F6(void)
{
    { const u32 a = A(1) + 68; const u32 v = GET16(a); const u32 to = A(1) + 70; PUT16(to, v); cpu->cycles -= 20; PC = 0x27FC; }   /* 27F6: 336900440046 */
    return 0x27F6;
}
static u32 run_27FC(void)
{
    { const u32 b = 0x200u; const u32 v = (u16)D(0); const u32 r = (u16)(v + b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 15 & 1; C = r < v; X = r < v; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 27FC: 06400200 */
    { const u32 b = (u32)(s32)(s16)0x60u; A(1) += b; }   /* 2800: d2fc0060 */
    { A(2) += 2; }   /* 2804: 544a */
    { cpu->cycles -= 38; PC = 0x280A; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x27AA; } }   /* 2806: 51cfffa2 */
    return 0x2806;
}
static u32 run_280A(void)
{
    { const u32 a = A(7); A(7) += 4; const u32 v = GET32(a); A(2) = (u32)(s32)(s32)v; }   /* 280A: 245f */
    { cpu->cycles -= 24; PC = GET32(A(7)); A(7) += 4; }   /* 280C: 4e75 */
    return 0x280C;
}
static u32 run_280E(void)
{
    { u32 a = A(7); a -= 4; PUT32(a, A(1)); a -= 4; PUT32(a, A(0)); a -= 4; PUT32(a, D(7)); a -= 4; PUT32(a, D(6)); a -= 4; PUT32(a, D(5)); a -= 4; PUT32(a, D(4)); a -= 4; PUT32(a, D(3)); a -= 4; PUT32(a, D(2)); a -= 4; PUT32(a, D(1)); a -= 4; PUT32(a, D(0)); A(7) = a; }   /* 280E: 48e7ffc0 */
    { const u32 v = D(0); D(1) = v; }   /* 2812: 2200 */
    { D(2) = 0x0u; }   /* 2814: 7400 */
    { D(3) = 0xFu; cpu->cycles -= 100; PC = 0x2818; }   /* 2816: 760f */
    return 0x2816;
}
static u32 run_2818(void)
{
    { const u32 a = A(6) + 26 + (u32)(s32)(s16)D(0); const u32 v = GET16(a); D(6) = (D(6) & 0xFFFF0000u) | (v); }   /* 2818: 3c36001a */
    { const u32 a = A(1) + 72; const u32 v = GET16(a); D(5) = (D(5) & 0xFFFF0000u) | (v); }   /* 281C: 3a290048 */
    { const u32 b = 0x80u; const u32 v = (u16)D(5); const u32 r = v ^ b; D(5) = (D(5) & 0xFFFF0000u) | (r); }   /* 2820: 0a450080 */
    { const u32 v = (u16)(s16)(s8)D(5); D(5) = (D(5) & 0xFFFF0000u) | (v); }   /* 2824: 4885 */
    { const u32 b = (u16)D(5), v = (u16)D(6); const u32 r = (u16)(v + b); N = r >> 15 & 1; D(6) = (D(6) & 0xFFFF0000u) | (r); }   /* 2826: dc45 */
    { cpu->cycles -= 48; PC = !(!N) ? 0x2832 : 0x282A; }   /* 2828: 6b08 */
    return 0x2828;
}
static u32 run_282A(void)
{
    { const u32 b = 0x100u; const u32 v = (u16)D(6); const u32 r = (u16)(v - b); C = v < b; }   /* 282A: 0c460100 */
    { cpu->cycles -= 14; PC = !C ? 0x2832 : 0x2830; }   /* 282E: 6402 */
    return 0x282E;
}
static u32 run_2830(void)
{
    { cpu->cycles -= 6; PC = 0x2836; }   /* 2830: 6004 */
    return 0x2830;
}
static u32 run_2832(void)
{
    { const u32 v = (u16)D(6); N = v >> 15 & 1; }   /* 2832: 4a46 */
    { const u32 v = !N ? 0xFF : 0; D(6) = (D(6) & 0xFFFFFF00u) | (v); cpu->cycles -= 8; PC = 0x2836; }   /* 2834: 5ac6 */
    return 0x2834;
}
static u32 run_2836(void)
{
    { const u32 v = (u8)D(6); const u32 r = (u8)~v; D(6) = (D(6) & 0xFFFFFF00u) | (r); }   /* 2836: 4606 */
    { D(7) = 0x1Fu; }   /* 2838: 7e1f */
    { D(4) = 0x0u; }   /* 283A: 7800 */
    { const u32 a = A(6) + 4096; A(0) = a; cpu->cycles -= 20; PC = 0x2840; }   /* 283C: 41ee1000 */
    return 0x283C;
}
static u32 run_2840(void)
{
    { const u32 a = A(0) + 6 + (u32)(s32)(s16)D(4); const u32 b = GET16(a), v = (u16)D(1); const u32 r = (u16)(v - b); Z = r == 0; }   /* 2840: b2704006 */
    { cpu->cycles -= 20; PC = !Z ? 0x2864 : 0x2846; }   /* 2844: 661e */
    return 0x2844;
}
static u32 run_2846(void)
{
    { const u32 a = A(0) + 2 + (u32)(s32)(s16)D(4); const u32 b = GET8(a), v = (u8)D(2); const u32 r = (u8)(v - b); Z = r == 0; }   /* 2846: b4304002 */
    { cpu->cycles -= 20; PC = !Z ? 0x2864 : 0x284C; }   /* 284A: 6618 */
    return 0x284A;
}
static u32 run_284C(void)
{
    { const u32 a = A(0) + 52 + (u32)(s32)(s16)D(4); const u32 v = GET8(a), b = 1u << 7; Z = !(v & b); }   /* 284C: 083000074034 */
    { cpu->cycles -= 24; PC = !Z ? 0x2864 : 0x2854; }   /* 2852: 6610 */
    return 0x2852;
}
static u32 run_2854(void)
{
    { const u32 a = A(0) + 5 + (u32)(s32)(s16)D(4); const u32 v = GET8(a), b = 1u << 0; Z = !(v & b); }   /* 2854: 083000004005 */
    { cpu->cycles -= 24; PC = !(!Z) ? 0x2864 : 0x285C; }   /* 285A: 6708 */
    return 0x285A;
}
static u32 run_285C(void)
{
    { const u32 v = (u16)D(4); const u32 r = v >> 1, c = v >> 0 & 1; D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 285C: e24c */
    { const u32 v = (u8)D(6); const u32 to = A(5) + 13 + (u32)(s32)(s16)D(4); PUT8(to, v); }   /* 285E: 1b86400d */
    { const u32 b = (u16)D(4), v = (u16)D(4); const u32 r = (u16)(v + b); D(4) = (D(4) & 0xFFFF0000u) | (r); cpu->cycles -= 26; PC = 0x2864; }   /* 2862: d844 */
    return 0x2862;
}
static u32 run_2864(void)
{
    { const u32 b = 0x40u; const u32 v = (u16)D(4); const u32 r = (u16)(v + b); D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 2864: 06440040 */
    { cpu->cycles -= 18; PC = 0x286C; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x2840; } }   /* 2868: 51cfffd6 */
    return 0x2868;
}
static u32 run_286C(void)
{
    { const u32 b = 0x20u; const u32 v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 286C: 06400020 */
    { const u32 v = (u16)D(2), b = 1; const u32 r = (u16)(v + b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 15 & 1; C = r < v; X = r < v; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 2870: 5242 */
    { cpu->cycles -= 22; PC = 0x2876; if (!(!(1))) { const u32 n = D(3) - 1 & 0xFFFF; D(3) = (D(3) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x2818; } }   /* 2872: 51cbffa4 */
    return 0x2872;
}
static u32 run_2876(void)
{
    { u32 a = A(7); D(0) = GET32(a); a += 4; D(1) = GET32(a); a += 4; D(2) = GET32(a); a += 4; D(3) = GET32(a); a += 4; D(4) = GET32(a); a += 4; D(5) = GET32(a); a += 4; D(6) = GET32(a); a += 4; D(7) = GET32(a); a += 4; A(0) = GET32(a); a += 4; A(1) = GET32(a); a += 4; A(7) = a; }   /* 2876: 4cdf03ff */
    { cpu->cycles -= 100; PC = GET32(A(7)); A(7) += 4; }   /* 287A: 4e75 */
    return 0x287A;
}
static u32 run_2EB0(void)
{
    { const u32 a = A(6) + 6210; const u32 v = GET8(a), b = 1; const u32 r = (u8)(v + b); PUT8(a, r); }   /* 2EB0: 522e1842 */
    { const u32 a = A(6) + 4096; A(4) = a; }   /* 2EB4: 49ee1000 */
    { D(1) = 0x0u; }   /* 2EB8: 7200 */
    { D(2) = 0x0u; }   /* 2EBA: 7400 */
    { D(3) = 0x0u; }   /* 2EBC: 7600 */
    { const u32 v = 0x8A00u; A(1) = (u32)(s32)(s32)v; }   /* 2EBE: 227c00008a00 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 2EC4: d040 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 2EC6: d040 */
    { const u32 b = (u32)(s32)(s16)(u16)D(0); A(1) += b; }   /* 2EC8: d2c0 */
    {  }   /* 2ECA: 4e71 */
    {  }   /* 2ECC: 4e71 */
    { const u32 a = A(1); A(1) += 1; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 2ECE: 1019 */
    { const u32 a = A(1); A(1) += 1; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 2ED0: 1219 */
    { const u32 v = (u8)D(1); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 2ED2: 1401 */
    { const u32 b = 0xE0u; const u32 v = (u16)D(2); const u32 r = v & b; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 2ED4: 024200e0 */
    { const u32 b = (u16)D(2), v = (u16)D(2); const u32 r = (u16)(v + b); D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 2ED8: d442 */
    { const u32 b = (u16)D(2), v = (u16)D(2); const u32 r = (u16)(v + b); D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 2EDA: d442 */
    { const u32 b = (u16)D(2), v = (u16)D(2); const u32 r = (u16)(v + b); D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 2EDC: d442 */
    { const u32 b = (u16)D(2), v = (u16)D(2); const u32 r = (u16)(v + b); X = r < v; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 2EDE: d442 */
    { const u32 v = (u16)D(2); const u32 to = A(6) + 6144; PUT16(to, v); }   /* 2EE0: 3d421800 */
    { const u32 b = 0x1Fu; const u32 v = (u16)D(1); const u32 r = v & b; D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 2EE4: 0241001f */
    { const u32 b = 0x10u; const u32 v = (u16)D(1); const u32 r = (u16)(v - b); C = v < b; }   /* 2EE8: 0c410010 */
    { cpu->cycles -= 150; PC = !C ? 0x2F10 : 0x2EEE; }   /* 2EEC: 6422 */
    return 0x2EEC;
}
static u32 run_2EEE(void)
{
    { const u32 v = (u16)D(1); D(2) = (D(2) & 0xFFFF0000u) | (v); }   /* 2EEE: 3401 */
    { const u32 v = (u16)D(2); const u32 r = (u16)(v << 5), c = v >> 11 & 1; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 2EF0: eb4a */
    { const u32 a = A(6) + 6144; const u32 b = GET16(a), v = (u16)D(2); const u32 r = (u16)(v + b); D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 2EF2: d46e1800 */
    { const u32 v = (u16)D(2); const u32 to = A(6) + 6154; PUT16(to, v); }   /* 2EF6: 3d42180a */
    { const u32 v = (u16)D(1); const u32 to = A(6) + 6146; PUT16(to, v); }   /* 2EFA: 3d411802 */
    { const u32 a = A(1); A(1) += 1; const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 2EFE: 1419 */
    { const u32 a = A(1); const u32 v = GET8(a); D(3) = (D(3) & 0xFFFFFF00u) | (v); }   /* 2F00: 1611 */
    { const u32 b = 0x7u; const u32 v = (u16)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 2F02: 02400007 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 15 & 1; C = r < v; X = r < v; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 2F06: d040 */
    { const u32 a = 0x2F0Au + 16 + (u32)(s32)(s16)D(0); const u32 v = GET16(a); A(1) = (u32)(s32)(s16)v; }   /* 2F08: 327b0010 */
    { const u32 a = A(1); A(7) -= 4; PUT32(A(7), 0x2F0Eu); cpu->cycles -= 110; PC = a; }   /* 2F0C: 4e91 */
    return 0x2F0C;
}
static u32 run_2F0E(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 2F0E: 4e75 */
    return 0x2F0E;
}
static u32 run_2F10(void)
{
    { const u32 v = 0x94u; D(0) = (D(0) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 2F10: 103c0094 */
    { A(7) -= 4; PUT32(A(7), 0x2F18u); cpu->cycles -= 26; PC = 0x5646; }   /* 2F14: 61002730 */
    return 0x2F14;
}
static u32 run_2F18(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 2F18: 4e75 */
    return 0x2F18;
}
static u32 run_2FAA(void)
{
    { const u32 v = (u16)D(2); D(4) = (D(4) & 0xFFFF0000u) | (v); }   /* 2FAA: 3802 */
    { const u32 b = 0x7Fu; const u32 v = (u16)D(2); const u32 r = v & b; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 2FAC: 0242007f */
    { const u32 b = (u16)D(2), v = (u16)D(2); const u32 r = (u16)(v + b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 15 & 1; C = r < v; X = r < v; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 2FB0: d442 */
    { const u32 a = 0x2FB4u + 4 + (u32)(s32)(s16)D(2); const u32 v = GET16(a); A(0) = (u32)(s32)(s16)v; }   /* 2FB2: 307b2004 */
    { const u32 a = A(0); cpu->cycles -= 34; PC = a; }   /* 2FB6: 4ed0 */
    return 0x2FB6;
}
static u32 run_3122(void)
{
    { const u32 a = A(6) + 6144; const u32 v = GET16(a); D(2) = (D(2) & 0xFFFF0000u) | (v); }   /* 3122: 342e1800 */
    { const u32 b = (u8)D(3), v = (u8)D(3); const u32 r = (u8)(v + b); D(3) = (D(3) & 0xFFFFFF00u) | (r); }   /* 3126: d603 */
    { const u32 b = 0xE0u; const u32 v = (u8)D(3); const u32 r = v & b; D(3) = (D(3) & 0xFFFFFF00u) | (r); }   /* 3128: 020300e0 */
    { D(7) = 0x1Fu; }   /* 312C: 7e1f */
    { D(4) = (D(4) & 0xFFFF0000u) | (0); }   /* 312E: 4244 */
    { const u32 a = A(6) + 4096; A(0) = a; cpu->cycles -= 40; PC = 0x3134; }   /* 3130: 41ee1000 */
    return 0x3130;
}
static u32 run_3134(void)
{
    { const u32 a = A(0) + 2 + (u32)(s32)(s16)D(4); const u32 b = GET8(a), v = (u8)D(1); const u32 r = (u8)(v - b); Z = r == 0; }   /* 3134: b2304002 */
    { cpu->cycles -= 20; PC = !Z ? 0x3166 : 0x313A; }   /* 3138: 662c */
    return 0x3138;
}
static u32 run_313A(void)
{
    { const u32 a = A(4) + 52 + (u32)(s32)(s16)D(4); const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; }   /* 313A: 10344034 */
    { cpu->cycles -= 24; PC = !(!N) ? 0x3166 : 0x3142; }   /* 313E: 6b000026 */
    return 0x313E;
}
static u32 run_3142(void)
{
    { const u32 a = A(0) + 6 + (u32)(s32)(s16)D(4); const u32 b = GET16(a), v = (u16)D(2); const u32 r = (u16)(v - b); Z = r == 0; }   /* 3142: b4704006 */
    { cpu->cycles -= 20; PC = !Z ? 0x3166 : 0x3148; }   /* 3146: 661e */
    return 0x3146;
}
static u32 run_3148(void)
{
    { const u32 a = A(0) + 8 + (u32)(s32)(s16)D(4); const u32 v = GET32(a); A(1) = (u32)(s32)(s32)v; }   /* 3148: 22704008 */
    { const u32 a = A(1) + 14; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); Z = v == 0; }   /* 314C: 1029000e */
    { cpu->cycles -= 36; PC = !(!Z) ? 0x3166 : 0x3152; }   /* 3150: 6714 */
    return 0x3150;
}
static u32 run_3152(void)
{
    { const u32 a = A(1) + 21; const u32 v = GET8(a); D(5) = (D(5) & 0xFFFFFF00u) | (v); }   /* 3152: 1a290015 */
    { const u32 v = (u8)D(3); D(3) = (D(3) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; }   /* 3156: 1603 */
    { cpu->cycles -= 22; PC = !(!N) ? 0x315E : 0x315A; }   /* 3158: 6b04 */
    return 0x3158;
}
static u32 run_315A(void)
{
    { const u32 b = 0x18u; const u32 v = (u8)D(5); const u32 r = v & b; D(5) = (D(5) & 0xFFFFFF00u) | (r); cpu->cycles -= 8; PC = 0x315E; }   /* 315A: 02050018 */
    return 0x315A;
}
static u32 run_315E(void)
{
    { const u32 v = (u16)D(4); const u32 r = v >> 1, c = v >> 0 & 1; D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 315E: e24c */
    { const u32 v = (u8)D(5); const u32 to = A(5) + 19 + (u32)(s32)(s16)D(4); PUT8(to, v); }   /* 3160: 1b854013 */
    { const u32 b = (u16)D(4), v = (u16)D(4); const u32 r = (u16)(v + b); D(4) = (D(4) & 0xFFFF0000u) | (r); cpu->cycles -= 26; PC = 0x3166; }   /* 3164: d844 */
    return 0x3164;
}
static u32 run_3166(void)
{
    { const u32 b = 0x40u; const u32 v = (u16)D(4); const u32 r = (u16)(v + b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 15 & 1; C = r < v; X = r < v; D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 3166: 06440040 */
    { cpu->cycles -= 18; PC = 0x316E; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x3134; } }   /* 316A: 51cfffc8 */
    return 0x316A;
}
static u32 run_316E(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 316E: 4e75 */
    return 0x316E;
}
static u32 run_317A(void)
{
    { u32 a = A(7); a -= 4; PUT32(a, A(6)); a -= 4; PUT32(a, A(5)); a -= 4; PUT32(a, A(4)); a -= 4; PUT32(a, A(3)); a -= 4; PUT32(a, A(2)); a -= 4; PUT32(a, A(1)); a -= 4; PUT32(a, A(0)); a -= 4; PUT32(a, D(7)); a -= 4; PUT32(a, D(6)); a -= 4; PUT32(a, D(5)); a -= 4; PUT32(a, D(4)); a -= 4; PUT32(a, D(3)); a -= 4; PUT32(a, D(2)); a -= 4; PUT32(a, D(1)); a -= 4; PUT32(a, D(0)); A(7) = a; }   /* 317A: 48e7fffe */
    { D(7) = 0x1Fu; }   /* 317E: 7e1f */
    { const u32 a = A(6) + 4096; A(4) = a; }   /* 3180: 49ee1000 */
    { const u32 v = 0x100000u; A(5) = (u32)(s32)(s32)v; cpu->cycles -= 152; PC = 0x318A; }   /* 3184: 2a7c00100000 */
    return 0x3184;
}
static u32 run_318A(void)
{
    { const u32 a = A(4) + 58; (void)GET16(a); PUT16(a, 0); }   /* 318A: 426c003a */
    { const u32 a = A(4) + 0; (void)GET8(a); PUT8(a, 0); }   /* 318E: 422c0000 */
    { const u32 a = A(5); const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 3192: 1015 */
    { const u32 b = 0x7u; const u32 v = (u8)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 3194: 02000007 */
    { const u32 b = 0x10u; const u32 v = (u8)D(0); const u32 r = v | b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 3198: 00000010 */
    { const u32 v = (u8)D(0); const u32 to = A(5); PUT8(to, v); }   /* 319C: 1a80 */
    { const u32 b = (u32)(s32)(s16)0x40u; A(4) += b; }   /* 319E: d8fc0040 */
    { const u32 b = (u32)(s32)(s16)0x20u; A(5) += b; }   /* 31A2: dafc0020 */
    { cpu->cycles -= 98; PC = 0x31AA; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x318A; } }   /* 31A6: 51cfffe2 */
    return 0x31A6;
}
static u32 run_31AA(void)
{
    { const u32 v = A(6); A(0) = (u32)(s32)(s32)v; }   /* 31AA: 204e */
    { D(7) = 0xFu; N = 0xFu >> 7 & 1; Z = 0xFu == 0; V = 0; C = 0; cpu->cycles -= 8; PC = 0x31AE; }   /* 31AC: 7e0f */
    return 0x31AC;
}
static u32 run_31AE(void)
{
    { const u32 a = A(0) + 3; (void)GET8(a); const u32 v = !(1) ? 0xFF : 0; PUT8(a, v); }   /* 31AE: 51e80003 */
    { const u32 b = (u32)(s32)(s16)0x20u; A(0) += b; }   /* 31B2: d0fc0020 */
    { cpu->cycles -= 38; PC = 0x31BA; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x31AE; } }   /* 31B6: 51cffff6 */
    return 0x31B6;
}
static u32 run_31BA(void)
{
    { u32 a = A(7); D(0) = GET32(a); a += 4; D(1) = GET32(a); a += 4; D(2) = GET32(a); a += 4; D(3) = GET32(a); a += 4; D(4) = GET32(a); a += 4; D(5) = GET32(a); a += 4; D(6) = GET32(a); a += 4; D(7) = GET32(a); a += 4; A(0) = GET32(a); a += 4; A(1) = GET32(a); a += 4; A(2) = GET32(a); a += 4; A(3) = GET32(a); a += 4; A(4) = GET32(a); a += 4; A(5) = GET32(a); a += 4; A(6) = GET32(a); a += 4; A(7) = a; }   /* 31BA: 4cdf7fff */
    { cpu->cycles -= 140; PC = GET32(A(7)); A(7) += 4; }   /* 31BE: 4e75 */
    return 0x31BE;
}
static u32 run_31D4(void)
{
    { const u32 b = 0x7Fu; const u32 v = (u16)D(3); const u32 r = v & b; D(3) = (D(3) & 0xFFFF0000u) | (r); }   /* 31D4: 0243007f */
    { const u32 a = A(6) + 6144; const u32 v = GET16(a); D(2) = (D(2) & 0xFFFF0000u) | (v); }   /* 31D8: 342e1800 */
    { const u32 v = (u16)D(1); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 31DC: 3001 */
    { const u32 v = (u16)D(0); const u32 r = (u16)(v << 5), c = v >> 11 & 1; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 31DE: eb48 */
    { const u32 b = (u16)D(2), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 31E0: d042 */
    { const u32 v = (u16)D(3); const u32 to = A(6) + 18 + (u32)(s32)(s16)D(0); PUT16(to, v); }   /* 31E2: 3d830012 */
    { const u32 a = A(6) + 20 + (u32)(s32)(s16)D(0); const u32 v = GET16(a); D(3) = (D(3) & 0xFFFF0000u) | (v); }   /* 31E6: 36360014 */
    { const u32 a = A(6) + 18 + (u32)(s32)(s16)D(0); const u32 v = GET16(a); D(4) = (D(4) & 0xFFFF0000u) | (v); }   /* 31EA: 38360012 */
    { const u32 b = (u16)D(4); const u32 r = (u16)D(3) * b; D(3) = r; }   /* 31EE: c6c4 */
    { const u32 v = (u16)D(3); const u32 r = v >> 7, c = v >> 6 & 1; D(3) = (D(3) & 0xFFFF0000u) | (r); }   /* 31F0: ee4b */
    { const u32 v = (u16)D(3); const u32 to = A(6) + 16 + (u32)(s32)(s16)D(0); PUT16(to, v); }   /* 31F2: 3d830010 */
    { D(7) = 0x1Fu; }   /* 31F6: 7e1f */
    { D(4) = 0x0u; }   /* 31F8: 7800 */
    { const u32 a = A(6) + 4096; A(0) = a; cpu->cycles -= 186; PC = 0x31FE; }   /* 31FA: 41ee1000 */
    return 0x31FA;
}
static u32 run_31FE(void)
{
    { const u32 a = A(0) + 6 + (u32)(s32)(s16)D(4); const u32 b = GET16(a), v = (u16)D(2); const u32 r = (u16)(v - b); Z = r == 0; }   /* 31FE: b4704006 */
    { cpu->cycles -= 20; PC = !Z ? 0x325A : 0x3204; }   /* 3202: 6656 */
    return 0x3202;
}
static u32 run_3204(void)
{
    { const u32 a = A(0) + 2 + (u32)(s32)(s16)D(4); const u32 b = GET8(a), v = (u8)D(1); const u32 r = (u8)(v - b); Z = r == 0; }   /* 3204: b2304002 */
    { cpu->cycles -= 20; PC = !Z ? 0x325A : 0x320A; }   /* 3208: 6650 */
    return 0x3208;
}
static u32 run_320A(void)
{
    { const u32 a = A(0) + 52 + (u32)(s32)(s16)D(4); const u32 v = GET8(a), b = 1u << 7; Z = !(v & b); }   /* 320A: 083000074034 */
    { cpu->cycles -= 24; PC = !Z ? 0x325A : 0x3212; }   /* 3210: 6648 */
    return 0x3210;
}
static u32 run_3212(void)
{
    { const u32 a = A(0) + 5 + (u32)(s32)(s16)D(4); const u32 v = GET8(a), b = 1u << 0; Z = !(v & b); }   /* 3212: 083000004005 */
    { cpu->cycles -= 24; PC = !(!Z) ? 0x325A : 0x321A; }   /* 3218: 6740 */
    return 0x3218;
}
static u32 run_321A(void)
{
    { u32 a = A(7); a -= 4; PUT32(a, A(1)); a -= 4; PUT32(a, D(2)); A(7) = a; }   /* 321A: 48e72040 */
    { const u32 a = A(0) + 54 + (u32)(s32)(s16)D(4); const u32 v = GET16(a); D(2) = (D(2) & 0xFFFF0000u) | (v); }   /* 321E: 34304036 */
    { const u32 a = A(6) + 16 + (u32)(s32)(s16)D(0); const u32 v = GET16(a); D(3) = (D(3) & 0xFFFF0000u) | (v); }   /* 3222: 36360010 */
    { const u32 b = (u16)D(2); const u32 r = (u16)D(3) * b; D(3) = r; }   /* 3226: c6c2 */
    { const u32 v = (u16)D(3); const u32 r = v >> 6, c = v >> 5 & 1; D(3) = (D(3) & 0xFFFF0000u) | (r); }   /* 3228: ec4b */
    { const u32 v = (u16)D(3); const u32 to = A(6) + 26 + (u32)(s32)(s16)D(0); PUT16(to, v); }   /* 322A: 3d83001a */
    { const u32 a = A(6) + 28 + (u32)(s32)(s16)D(0); const u32 v = GET32(a); A(1) = (u32)(s32)(s32)v; }   /* 322E: 2276001c */
    { const u32 a = A(1) + 72; const u32 v = GET16(a); D(2) = (D(2) & 0xFFFF0000u) | (v); }   /* 3232: 34290048 */
    { const u32 b = 0x80u; const u32 v = (u8)D(2); const u32 r = v ^ b; D(2) = (D(2) & 0xFFFFFF00u) | (r); }   /* 3236: 0a020080 */
    { const u32 v = (u16)(s16)(s8)D(2); D(2) = (D(2) & 0xFFFF0000u) | (v); }   /* 323A: 4882 */
    { const u32 b = (u16)D(2), v = (u16)D(3); const u32 r = (u16)(v + b); N = r >> 15 & 1; D(3) = (D(3) & 0xFFFF0000u) | (r); }   /* 323C: d642 */
    { cpu->cycles -= 186; PC = !(!N) ? 0x3248 : 0x3240; }   /* 323E: 6b08 */
    return 0x323E;
}
static u32 run_3240(void)
{
    { const u32 b = 0x100u; const u32 v = (u16)D(3); const u32 r = (u16)(v - b); C = v < b; }   /* 3240: 0c430100 */
    { cpu->cycles -= 14; PC = !C ? 0x3248 : 0x3246; }   /* 3244: 6402 */
    return 0x3244;
}
static u32 run_3246(void)
{
    { cpu->cycles -= 6; PC = 0x324C; }   /* 3246: 6004 */
    return 0x3246;
}
static u32 run_3248(void)
{
    { const u32 v = (u16)D(3); N = v >> 15 & 1; }   /* 3248: 4a43 */
    { const u32 v = !N ? 0xFF : 0; D(3) = (D(3) & 0xFFFFFF00u) | (v); cpu->cycles -= 8; PC = 0x324C; }   /* 324A: 5ac3 */
    return 0x324A;
}
static u32 run_324C(void)
{
    { const u32 v = (u8)D(3); const u32 r = (u8)~v; D(3) = (D(3) & 0xFFFFFF00u) | (r); }   /* 324C: 4603 */
    { u32 a = A(7); D(2) = GET32(a); a += 4; A(1) = GET32(a); a += 4; A(7) = a; }   /* 324E: 4cdf0204 */
    { const u32 v = (u16)D(4); const u32 r = v >> 1, c = v >> 0 & 1; D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 3252: e24c */
    { const u32 v = (u8)D(3); const u32 to = A(5) + 13 + (u32)(s32)(s16)D(4); PUT8(to, v); }   /* 3254: 1b83400d */
    { const u32 b = (u16)D(4), v = (u16)D(4); const u32 r = (u16)(v + b); D(4) = (D(4) & 0xFFFF0000u) | (r); cpu->cycles -= 54; PC = 0x325A; }   /* 3258: d844 */
    return 0x3258;
}
static u32 run_325A(void)
{
    { const u32 b = 0x40u; const u32 v = (u16)D(4); const u32 r = (u16)(v + b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 15 & 1; C = r < v; X = r < v; D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 325A: 06440040 */
    { cpu->cycles -= 18; PC = 0x3262; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x31FE; } }   /* 325E: 51cfff9e */
    return 0x325E;
}
static u32 run_3262(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 3262: 4e75 */
    return 0x3262;
}
static u32 run_3264(void)
{
    { const u32 b = 0x7Fu; const u32 v = (u8)D(3); const u32 r = v & b; D(3) = (D(3) & 0xFFFFFF00u) | (r); }   /* 3264: 0203007f */
    { const u32 v = (u8)D(3); const u32 r = v >> 2, c = v >> 1 & 1; D(3) = (D(3) & 0xFFFFFF00u) | (r); }   /* 3268: e40b */
    { const u32 b = 0x10u; const u32 v = (u8)D(3); const u32 r = (u8)(v - b); C = v < b; X = v < b; D(3) = (D(3) & 0xFFFFFF00u) | (r); }   /* 326A: 04030010 */
    { cpu->cycles -= 32; PC = !C ? 0x3276 : 0x3270; }   /* 326E: 6406 */
    return 0x326E;
}
static u32 run_3270(void)
{
    { const u32 v = (u8)D(3); const u32 r = (u8)~v; D(3) = (D(3) & 0xFFFFFF00u) | (r); }   /* 3270: 4603 */
    { const u32 b = 0x10u; const u32 v = (u8)D(3); const u32 r = (u8)(v + b); X = r < v; D(3) = (D(3) & 0xFFFFFF00u) | (r); cpu->cycles -= 12; PC = 0x3276; }   /* 3272: 06030010 */
    return 0x3272;
}
static u32 run_3276(void)
{
    { const u32 a = A(6) + 6154; const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 3276: 302e180a */
    { const u32 a = A(6) + 1 + (u32)(s32)(s16)D(0); const u32 v = GET8(a), b = 1u << 7; PUT8(a, v | b); }   /* 327A: 08f600070001 */
    { const u32 a = A(6) + 1 + (u32)(s32)(s16)D(0); const u32 v = GET8(a); D(4) = (D(4) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; V = 0; C = 0; }   /* 3280: 18360001 */
    { const u32 v = D(4), b = 1u << 6; Z = !(v & b); }   /* 3284: 08040006 */
    { cpu->cycles -= 62; PC = !(!Z) ? 0x329A : 0x328A; }   /* 3288: 6710 */
    return 0x3288;
}
static u32 run_328A(void)
{
    { const u32 a = A(6) + 6193; const u32 v = GET8(a), b = 1u << 7; Z = !(v & b); }   /* 328A: 082e00071831 */
    { cpu->cycles -= 22; PC = !Z ? 0x3296 : 0x3292; }   /* 3290: 6604 */
    return 0x3290;
}
static u32 run_3292(void)
{
    { cpu->cycles -= 10; PC = 0x32EE; }   /* 3292: 6000005a */
    return 0x3292;
}
static u32 run_3296(void)
{
    { D(3) = (D(3) & 0xFFFF0000u) | (0); }   /* 3296: 4243 */
    { cpu->cycles -= 10; PC = 0x32B2; }   /* 3298: 6018 */
    return 0x3298;
}
static u32 run_329A(void)
{
    { const u32 a = A(6) + 6193; const u32 v = GET8(a), b = 1u << 7; Z = !(v & b); }   /* 329A: 082e00071831 */
    { cpu->cycles -= 22; PC = !Z ? 0x3296 : 0x32A2; }   /* 32A0: 66f4 */
    return 0x32A0;
}
static u32 run_32A2(void)
{
    { const u32 b = 0x80u; const u32 v = (u8)D(3); const u32 r = v | b; D(3) = (D(3) & 0xFFFFFF00u) | (r); }   /* 32A2: 00030080 */
    { const u32 v = (u8)D(3); const u32 to = A(6) + 1 + (u32)(s32)(s16)D(0); PUT8(to, v); }   /* 32A6: 1d830001 */
    { const u32 b = 0x1Fu; const u32 v = (u8)D(3); const u32 r = v & b; D(3) = (D(3) & 0xFFFFFF00u) | (r); }   /* 32AA: 0203001f */
    { const u32 a = A(6) + 6144; const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); cpu->cycles -= 42; PC = 0x32B2; }   /* 32AE: 302e1800 */
    return 0x32AE;
}
static u32 run_32B2(void)
{
    { D(7) = 0x1Fu; }   /* 32B2: 7e1f */
    { D(4) = 0x0u; }   /* 32B4: 7800 */
    { const u32 a = A(6) + 4096; A(0) = a; cpu->cycles -= 16; PC = 0x32BA; }   /* 32B6: 41ee1000 */
    return 0x32B6;
}
static u32 run_32BA(void)
{
    { const u32 a = A(0) + 2 + (u32)(s32)(s16)D(4); const u32 b = GET8(a), v = (u8)D(1); const u32 r = (u8)(v - b); Z = r == 0; }   /* 32BA: b2304002 */
    { cpu->cycles -= 24; PC = !Z ? 0x32E6 : 0x32C2; }   /* 32BE: 66000026 */
    return 0x32BE;
}
static u32 run_32C2(void)
{
    { const u32 a = A(0) + 6 + (u32)(s32)(s16)D(4); const u32 b = GET16(a), v = (u16)D(0); const u32 r = (u16)(v - b); Z = r == 0; }   /* 32C2: b0704006 */
    { cpu->cycles -= 24; PC = !Z ? 0x32E6 : 0x32CA; }   /* 32C6: 6600001e */
    return 0x32C6;
}
static u32 run_32CA(void)
{
    { const u32 a = A(0) + 52 + (u32)(s32)(s16)D(4); const u32 v = GET8(a), b = 1u << 7; Z = !(v & b); }   /* 32CA: 083000074034 */
    { cpu->cycles -= 28; PC = !Z ? 0x32E6 : 0x32D4; }   /* 32D0: 66000014 */
    return 0x32D0;
}
static u32 run_32D4(void)
{
    { const u32 v = (u16)D(4); const u32 r = v >> 1, c = v >> 0 & 1; D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 32D4: e24c */
    { const u32 a = A(5) + 22 + (u32)(s32)(s16)D(4); const u32 v = GET8(a); D(5) = (D(5) & 0xFFFFFF00u) | (v); }   /* 32D6: 1a354016 */
    { const u32 b = 0xE0u; const u32 v = (u8)D(5); const u32 r = v & b; D(5) = (D(5) & 0xFFFFFF00u) | (r); }   /* 32DA: 020500e0 */
    { const u32 b = (u8)D(3), v = (u8)D(5); const u32 r = v | b; D(5) = (D(5) & 0xFFFFFF00u) | (r); }   /* 32DE: 8a03 */
    { const u32 v = (u8)D(5); const u32 to = A(5) + 22 + (u32)(s32)(s16)D(4); PUT8(to, v); }   /* 32E0: 1b854016 */
    { const u32 b = (u16)D(4), v = (u16)D(4); const u32 r = (u16)(v + b); D(4) = (D(4) & 0xFFFF0000u) | (r); cpu->cycles -= 52; PC = 0x32E6; }   /* 32E4: d844 */
    return 0x32E4;
}
static u32 run_32E6(void)
{
    { const u32 b = 0x40u; const u32 v = (u16)D(4); const u32 r = (u16)(v + b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 15 & 1; C = r < v; X = r < v; D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 32E6: 06440040 */
    { cpu->cycles -= 18; PC = 0x32EE; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x32BA; } }   /* 32EA: 51cfffce */
    return 0x32EA;
}
static u32 run_32EE(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 32EE: 4e75 */
    return 0x32EE;
}
static u32 run_3362(void)
{
    { const u32 v = GET8(0x422u), b = 1u << 1; Z = !(v & b); PUT8(0x422u, v | b); }   /* 3362: 08f800010422 */
    { cpu->cycles -= 32; PC = GET32(A(7)); A(7) += 4; }   /* 3368: 4e75 */
    return 0x3368;
}
static u32 run_336A(void)
{
    { const u32 v = GET8(0x422u), b = 1u << 2; Z = !(v & b); PUT8(0x422u, v | b); }   /* 336A: 08f800020422 */
    { cpu->cycles -= 32; PC = GET32(A(7)); A(7) += 4; }   /* 3370: 4e75 */
    return 0x3370;
}
static u32 run_3372(void)
{
    { const u32 v = GET8(0x422u), b = 1u << 3; Z = !(v & b); PUT8(0x422u, v | b); }   /* 3372: 08f800030422 */
    { cpu->cycles -= 32; PC = GET32(A(7)); A(7) += 4; }   /* 3378: 4e75 */
    return 0x3378;
}
static u32 run_337A(void)
{
    { const u32 v = GET8(0x422u), b = 1u << 4; Z = !(v & b); PUT8(0x422u, v | b); }   /* 337A: 08f800040422 */
    { cpu->cycles -= 32; PC = GET32(A(7)); A(7) += 4; }   /* 3380: 4e75 */
    return 0x3380;
}
static u32 run_3382(void)
{
    { const u32 v = GET8(0x422u), b = 1u << 5; Z = !(v & b); PUT8(0x422u, v | b); }   /* 3382: 08f800050422 */
    { cpu->cycles -= 32; PC = GET32(A(7)); A(7) += 4; }   /* 3388: 4e75 */
    return 0x3388;
}
static u32 run_338A(void)
{
    { const u32 v = GET8(0x421u), b = 1u << 3; Z = !(v & b); PUT8(0x421u, v | b); }   /* 338A: 08f800030421 */
    { cpu->cycles -= 32; PC = GET32(A(7)); A(7) += 4; }   /* 3390: 4e75 */
    return 0x3390;
}
static u32 run_3392(void)
{
    { const u32 v = GET8(0x421u), b = 1u << 6; Z = !(v & b); PUT8(0x421u, v | b); }   /* 3392: 08f800060421 */
    { cpu->cycles -= 32; PC = GET32(A(7)); A(7) += 4; }   /* 3398: 4e75 */
    return 0x3398;
}
static u32 run_339A(void)
{
    { const u32 b = 0x10u; const u32 v = (u8)D(3); const u32 r = (u8)(v - b); N = r >> 7 & 1; V = ((v ^ b) & (v ^ r)) >> 7 & 1; C = v < b; }   /* 339A: 0c030010 */
    { cpu->cycles -= 14; PC = !C ? 0x3392 : 0x33A0; }   /* 339E: 64f2 */
    return 0x339E;
}
static u32 run_33A0(void)
{
    { const u32 v = (u8)D(3); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 33A0: 1203 */
    { const u32 b = 0x20u; const u32 v = (u8)D(1); const u32 r = v | b; D(1) = (D(1) & 0xFFFFFF00u) | (r); }   /* 33A2: 00010020 */
    { D(3) = 0x30u; }   /* 33A6: 7630 */
    { A(0) = 0x500u; }   /* 33A8: 41f80500 */
    { D(7) = 0x1Fu; cpu->cycles -= 28; PC = 0x33AE; }   /* 33AC: 7e1f */
    return 0x33AC;
}
static u32 run_33AE(void)
{
    { const u32 a = A(0); const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; V = 0; C = 0; }   /* 33AE: 1010 */
    { cpu->cycles -= 14; PC = !(!N) ? 0x3362 : 0x33B2; }   /* 33B0: 6bb0 */
    return 0x33B0;
}
static u32 run_33B2(void)
{
    { const u32 b = (u8)D(0), v = (u8)D(1); const u32 r = (u8)(v - b); N = r >> 7 & 1; Z = r == 0; V = ((v ^ b) & (v ^ r)) >> 7 & 1; C = v < b; }   /* 33B2: b200 */
    { cpu->cycles -= 10; PC = !(!Z) ? 0x33C0 : 0x33B6; }   /* 33B4: 670a */
    return 0x33B4;
}
static u32 run_33B6(void)
{
    { const u32 a = A(0) + 8; A(0) = a; }   /* 33B6: 41e80008 */
    { cpu->cycles -= 18; PC = 0x33BE; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x33AE; } }   /* 33BA: 51cffff2 */
    return 0x33BA;
}
static u32 run_33BE(void)
{
    { cpu->cycles -= 6; PC = 0x3362; }   /* 33BE: 60a2 */
    return 0x33BE;
}
static u32 run_33C0(void)
{
    { const u32 v = GET8(0x422u), b = 1u << 1; PUT8(0x422u, v & ~b); }   /* 33C0: 08b800010422 */
    { const u32 a = A(0); A(0) += 4; const u32 v = GET32(a); D(0) = v; }   /* 33C6: 2018 */
    { const u32 b = 0xFFFFFu; const u32 v = D(0); const u32 r = v & b; D(0) = r; }   /* 33C8: 0280000fffff */
    { const u32 a = A(0); const u32 v = GET32(a); D(2) = v; N = v >> 31 & 1; V = 0; C = 0; }   /* 33CE: 2410 */
    { cpu->cycles -= 62; PC = !N ? 0x336A : 0x33D2; }   /* 33D0: 6a98 */
    return 0x33D0;
}
static u32 run_33D2(void)
{
    { const u32 v = GET8(0x422u), b = 1u << 2; PUT8(0x422u, v & ~b); }   /* 33D2: 08b800020422 */
    { const u32 b = 0xFFFFFu; const u32 v = D(2); const u32 r = v & b; D(2) = r; }   /* 33D8: 0282000fffff */
    { const u32 v = D(0); A(0) = (u32)(s32)(s32)v; }   /* 33DE: 2040 */
    { const u32 v = D(0); const u32 to = A(6) + 6232; PUT32(to, v); }   /* 33E0: 2d401858 */
    { A(1) = 0x500u; }   /* 33E4: 43f80500 */
    { D(7) = 0x1Fu; cpu->cycles -= 64; PC = 0x33EA; }   /* 33E8: 7e1f */
    return 0x33E8;
}
static u32 run_33EA(void)
{
    { const u32 a = A(1); const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; V = 0; C = 0; }   /* 33EA: 1011 */
    { cpu->cycles -= 14; PC = !(!N) ? 0x3372 : 0x33EE; }   /* 33EC: 6b84 */
    return 0x33EC;
}
static u32 run_33EE(void)
{
    { const u32 v = GET8(0x422u), b = 1u << 3; PUT8(0x422u, v & ~b); }   /* 33EE: 08b800030422 */
    { const u32 b = 0x70u; const u32 v = (u8)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 33F4: 02000070 */
    { const u32 b = (u8)D(0), v = (u8)D(3); const u32 r = (u8)(v - b); N = r >> 7 & 1; Z = r == 0; V = ((v ^ b) & (v ^ r)) >> 7 & 1; C = v < b; }   /* 33F8: b600 */
    { cpu->cycles -= 38; PC = !(!Z) ? 0x3408 : 0x33FC; }   /* 33FA: 670c */
    return 0x33FA;
}
static u32 run_33FC(void)
{
    { const u32 a = A(1) + 8; A(1) = a; }   /* 33FC: 43e90008 */
    { cpu->cycles -= 18; PC = 0x3404; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x33EA; } }   /* 3400: 51cfffe8 */
    return 0x3400;
}
static u32 run_3404(void)
{
    { cpu->cycles -= 10; PC = 0x3372; }   /* 3404: 6000ff6c */
    return 0x3404;
}
static u32 run_3408(void)
{
    { const u32 a = A(1); A(1) += 4; const u32 v = GET32(a); D(5) = v; }   /* 3408: 2a19 */
    { const u32 v = (u16)D(5); D(3) = (D(3) & 0xFFFF0000u) | (v); }   /* 340A: 3605 */
    { const u32 b = 0x1FFFu; const u32 v = (u16)D(3); const u32 r = v & b; N = r >> 15 & 1; Z = r == 0; V = 0; C = 0; D(3) = (D(3) & 0xFFFF0000u) | (r); }   /* 340C: 02431fff */
    { cpu->cycles -= 34; PC = !Z ? 0x337A : 0x3414; }   /* 3410: 6600ff68 */
    return 0x3410;
}
static u32 run_3414(void)
{
    { const u32 v = GET8(0x422u), b = 1u << 4; PUT8(0x422u, v & ~b); }   /* 3414: 08b800040422 */
    { const u32 b = 0xFE000u; const u32 v = D(5); const u32 r = v & b; D(5) = r; }   /* 341A: 0285000fe000 */
    { const u32 a = A(1); const u32 v = GET32(a); D(3) = v; }   /* 3420: 2611 */
    { const u32 b = 0xFFFFFu; const u32 v = D(3); const u32 r = v & b; D(3) = r; }   /* 3422: 0283000fffff */
    { const u32 b = 0x20041u; const u32 v = D(3); const u32 r = (u32)(v - b); N = r >> 31 & 1; V = ((v ^ b) & (v ^ r)) >> 31 & 1; C = v < b; }   /* 3428: 0c8300020041 */
    { cpu->cycles -= 78; PC = !C ? 0x338A : 0x3432; }   /* 342E: 6400ff5a */
    return 0x342E;
}
static u32 run_3432(void)
{
    { const u32 v = GET8(0x421u), b = 1u << 3; PUT8(0x421u, v & ~b); }   /* 3432: 08b800030421 */
    { const u32 v = D(5); const u32 to = A(6) + 6224; PUT32(to, v); }   /* 3438: 2d451850 */
    { const u32 v = D(3); const u32 to = A(6) + 6228; PUT32(to, v); }   /* 343C: 2d431854 */
    { const u32 a = A(0) + 34; const u32 v = GET8(a); const u32 to = A(6) + 6192; PUT8(to, v); }   /* 3440: 1d6800221830 */
    { const u32 v = 0x4000u; D(1) = v; }   /* 3446: 223c00004000 */
    { const u32 a = A(0) + 32; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 344C: 10280020 */
    { const u32 b = 0x3u; const u32 v = (u16)D(0); const u32 r = v & b; N = r >> 15 & 1; Z = r == 0; V = 0; C = 0; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 3450: 02400003 */
    { cpu->cycles -= 110; PC = !(!Z) ? 0x3458 : 0x3456; }   /* 3454: 6702 */
    return 0x3454;
}
static u32 run_3456(void)
{
    cpu->cycles -= 0; PC = 0x3456; step_any();
    return 0x3456;
}
static u32 run_3458(void)
{
    { const u32 b = 0x40u; const u32 v = D(1); const u32 r = (u32)(v + b); D(1) = r; }   /* 3458: 068100000040 */
    { D(4) = 0x0u; }   /* 345E: 7800 */
    { const u32 a = A(0) + 33; const u32 v = GET8(a); D(4) = (D(4) & 0xFFFFFF00u) | (v); Z = v == 0; }   /* 3460: 18280021 */
    { cpu->cycles -= 34; PC = !(!Z) ? 0x346A : 0x3466; }   /* 3464: 6704 */
    return 0x3464;
}
static u32 run_3466(void)
{
    { const u32 b = 0xA00u; const u32 r = (u16)D(4) * b; D(4) = r; cpu->cycles -= 54; PC = 0x346A; }   /* 3466: c8fc0a00 */
    return 0x3466;
}
static u32 run_346A(void)
{
    { const u32 b = D(4), v = D(1); const u32 r = (u32)(v + b); X = r < v; D(1) = r; }   /* 346A: d284 */
    { const u32 b = D(1), v = D(3); const u32 r = (u32)(v - b); N = r >> 31 & 1; V = ((v ^ b) & (v ^ r)) >> 31 & 1; C = v < b; }   /* 346C: b681 */
    { cpu->cycles -= 18; PC = !(!C) ? 0x3382 : 0x3472; }   /* 346E: 6500ff12 */
    return 0x346E;
}
static u32 run_3472(void)
{
    { const u32 v = GET8(0x422u), b = 1u << 5; PUT8(0x422u, v & ~b); }   /* 3472: 08b800050422 */
    { const u32 v = 0x8u; const u32 to = A(6) + 6194; PUT8(to, v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 3478: 1d7c00081832 */
    { cpu->cycles -= 48; PC = GET32(A(7)); A(7) += 4; }   /* 347E: 4e75 */
    return 0x347E;
}
static u32 run_3480(void)
{
    { const u32 b = 0x7Fu; const u32 v = (u16)D(2); const u32 r = v & b; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 3480: 0242007f */
    { const u32 b = 0x7Fu; const u32 v = (u16)D(3); const u32 r = v & b; D(3) = (D(3) & 0xFFFF0000u) | (r); }   /* 3484: 0243007f */
    { const u32 v = (u16)D(3); const u32 r = (u16)(v << 7), c = v >> 9 & 1; D(3) = (D(3) & 0xFFFF0000u) | (r); }   /* 3488: ef4b */
    { const u32 b = (u16)D(3), v = (u16)D(2); const u32 r = v | b; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 348A: 8443 */
    { const u32 b = 0x2000u; const u32 v = (u16)D(2); const u32 r = (u16)(v - b); D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 348C: 04422000 */
    { const u32 v = (u16)D(1); D(4) = (D(4) & 0xFFFF0000u) | (v); }   /* 3490: 3801 */
    { const u32 v = (u16)D(4); const u32 r = (u16)(v << 5), c = v >> 11 & 1; D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 3492: eb4c */
    { const u32 a = A(6) + 6144; const u32 b = GET16(a), v = (u16)D(4); const u32 r = (u16)(v + b); D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 3494: d86e1800 */
    { const u32 a = A(6) + 0 + (u32)(s32)(s16)D(4); const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 3498: 10364000 */
    { const u32 a = A(6) + 4 + (u32)(s32)(s16)D(4); const u32 v = GET32(a); A(2) = (u32)(s32)(s32)v; }   /* 349C: 24764004 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 34A0: d040 */
    { const u32 a = A(2) + 8 + (u32)(s32)(s16)D(0); const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 34A2: 30320008 */
    { const u32 a = A(2) + 0 + (u32)(s32)(s16)D(0); const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 34A6: 10320000 */
    { const u32 b = 0xFu; const u32 v = (u16)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 34AA: 0240000f */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 34AE: d040 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 15 & 1; C = r < v; X = r < v; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 34B0: d040 */
    { const u32 a = 0x34B4u + 2 + (u32)(s32)(s16)D(0); cpu->cycles -= 170; PC = a; }   /* 34B2: 4efb0002 */
    return 0x34B2;
}
static u32 run_34BE(void)
{
    { const u32 v = (u16)D(2); const u32 r = (u16)((s16)v >> 4), c = v >> 3 & 1; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 34BE: e842 */
    { cpu->cycles -= 20; PC = 0x3510; }   /* 34C0: 604e */
    return 0x34C0;
}
static u32 run_34CE(void)
{
    { const u32 v = (u16)D(2); const u32 r = (u16)((s16)v >> 3), c = v >> 2 & 1; X = c; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 34CE: e642 */
    { cpu->cycles -= 18; PC = 0x34EC; }   /* 34D0: 601a */
    return 0x34D0;
}
static u32 run_34E6(void)
{
    { const u32 v = (u16)D(2); const u32 r = (u16)((s16)v >> 2), c = v >> 1 & 1; X = c; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 34E6: e442 */
    { cpu->cycles -= 16; PC = 0x34EC; }   /* 34E8: 6002 */
    return 0x34E8;
}
static u32 run_34EC(void)
{
    { const u32 v = (u16)D(2); D(3) = (D(3) & 0xFFFF0000u) | (v); }   /* 34EC: 3602 */
    { D(4) = 0x1u; N = 0x1u >> 7 & 1; Z = 0x1u == 0; V = 0; C = 0; }   /* 34EE: 7801 */
    { cpu->cycles -= 14; PC = 0x350C; }   /* 34F0: 601a */
    return 0x34F0;
}
static u32 run_350C(void)
{
    cpu->cycles -= 0; PC = 0x350C; step_any();
    { const u32 b = (u16)D(3), v = (u16)D(2); const u32 r = (u16)(v + b); D(2) = (D(2) & 0xFFFF0000u) | (r); cpu->cycles -= 4; PC = 0x3510; }   /* 350E: d443 */
    return 0x350E;
}
static u32 run_3510(void)
{
    { const u32 a = A(6) + 6144; const u32 v = GET16(a); D(3) = (D(3) & 0xFFFF0000u) | (v); }   /* 3510: 362e1800 */
    { const u32 v = (u16)D(1); const u32 r = (u16)(v << 5), c = v >> 11 & 1; D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 3514: eb49 */
    { const u32 b = (u16)D(1), v = (u16)D(3); const u32 r = (u16)(v + b); X = r < v; D(3) = (D(3) & 0xFFFF0000u) | (r); }   /* 3516: d641 */
    { const u32 v = (u16)D(2); const u32 to = A(6) + 8 + (u32)(s32)(s16)D(3); PUT16(to, v); N = v >> 15 & 1; Z = v == 0; V = 0; C = 0; }   /* 3518: 3d823008 */
    { cpu->cycles -= 58; PC = GET32(A(7)); A(7) += 4; }   /* 351C: 4e75 */
    return 0x351C;
}
static u32 run_3574(void)
{
    { const u32 v = (u16)D(3); Z = v == 0; }   /* 3574: 4a43 */
    { cpu->cycles -= 14; PC = !(!Z) ? 0x3CAC : 0x357A; }   /* 3576: 67000734 */
    return 0x3576;
}
static u32 run_357A(void)
{
    { A(0) = 0x3C86u; }   /* 357A: 41fa070a */
    { const u32 v = (u8)D(1); const u32 to = A(0) + 0; PUT8(to, v); }   /* 357E: 11410000 */
    { const u32 v = (u8)D(2); const u32 to = A(0) + 1; PUT8(to, v); }   /* 3582: 11420001 */
    { const u32 v = (u16)D(3); const u32 to = A(0) + 2; PUT16(to, v); }   /* 3586: 31430002 */
    { D(0) = 0x0u; }   /* 358A: 7000 */
    { const u32 a = A(6) + 6154; const u32 v = GET16(a); D(6) = (D(6) & 0xFFFF0000u) | (v); }   /* 358C: 3c2e180a */
    { const u32 a = A(6) + 0 + (u32)(s32)(s16)D(6); const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 3590: 10366000 */
    { const u32 a = A(6) + 7680; A(2) = a; }   /* 3594: 45ee1e00 */
    { D(6) = (D(6) & 0xFFFF0000u) | (0); }   /* 3598: 4246 */
    { const u32 a = A(6) + 6192; const u32 v = GET8(a); D(6) = (D(6) & 0xFFFFFF00u) | (v); Z = v == 0; }   /* 359A: 1c2e1830 */
    { cpu->cycles -= 104; PC = !(!Z) ? 0x35E6 : 0x35A0; }   /* 359E: 6746 */
    return 0x359E;
}
static u32 run_35A0(void)
{
    { const u32 a = A(6) + 6188; const u32 v = GET32(a); A(1) = (u32)(s32)(s32)v; }   /* 35A0: 226e182c */
    { const u32 v = (u16)D(6), b = 1; const u32 r = (u16)(v - b); X = v < b; D(6) = (D(6) & 0xFFFF0000u) | (r); }   /* 35A4: 5346 */
    { const u32 b = 0x1Fu; const u32 v = (u16)D(6); const u32 r = v & b; D(6) = (D(6) & 0xFFFF0000u) | (r); cpu->cycles -= 28; PC = 0x35AA; }   /* 35A6: 0246001f */
    return 0x35A6;
}
static u32 run_35AA(void)
{
    { const u32 a = A(1); const u32 b = GET8(a), v = (u8)D(1); const u32 r = (u8)(v - b); Z = r == 0; }   /* 35AA: b211 */
    { cpu->cycles -= 14; PC = !Z ? 0x35DA : 0x35AE; }   /* 35AC: 662c */
    return 0x35AC;
}
static u32 run_35AE(void)
{
    { const u32 a = A(1) + 1; const u32 v = GET8(a); const u32 to = A(2) + 0; PUT8(to, v); }   /* 35AE: 156900010000 */
    { const u32 v = A(1); const u32 to = A(2) + 8; PUT32(to, v); }   /* 35B4: 25490008 */
    { const u32 a = A(2) + 6; (void)GET8(a); const u32 v = !(1) ? 0xFF : 0; PUT8(a, v); }   /* 35B8: 51ea0006 */
    { const u32 a = A(1) + 17; const u32 v = GET8(a); const u32 to = A(2) + 1; PUT8(to, v); }   /* 35BC: 156900110001 */
    { D(5) = (D(5) & 0xFFFF0000u) | (0); }   /* 35C2: 4245 */
    { const u32 a = A(1) + 16; const u32 v = GET8(a); D(5) = (D(5) & 0xFFFFFF00u) | (v); }   /* 35C4: 1a290010 */
    { const u32 v = (u16)D(5); const u32 r = (u16)(v << 4), c = v >> 12 & 1; D(5) = (D(5) & 0xFFFF0000u) | (r); }   /* 35C8: e94d */
    { const u32 v = (u16)D(5); const u32 to = A(2) + 4; PUT16(to, v); }   /* 35CA: 35450004 */
    { const u32 b = (u16)D(5), v = (u16)D(5); const u32 r = (u16)(v + b); D(5) = (D(5) & 0xFFFF0000u) | (r); }   /* 35CE: da45 */
    { const u32 a = A(2) + 4; const u32 v = GET16(a), b = (u16)D(5); const u32 r = (u16)(v + b); X = r < v; PUT16(a, r); }   /* 35D0: db6a0004 */
    { const u32 v = 0x0u; const u32 to = A(2) + 2; PUT16(to, v); cpu->cycles -= 150; PC = 0x35DA; }   /* 35D4: 357c00000002 */
    return 0x35D4;
}
static u32 run_35DA(void)
{
    { const u32 a = A(1) + 24; A(1) = a; }   /* 35DA: 43e90018 */
    { const u32 a = A(2) + 16; A(2) = a; }   /* 35DE: 45ea0010 */
    { cpu->cycles -= 26; PC = 0x35E6; if (!(!(1))) { const u32 n = D(6) - 1 & 0xFFFF; D(6) = (D(6) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x35AA; } }   /* 35E2: 51ceffc6 */
    return 0x35E2;
}
static u32 run_35E6(void)
{
    { const u32 a = A(6) + 6154; const u32 v = GET16(a); D(5) = (D(5) & 0xFFFF0000u) | (v); }   /* 35E6: 3a2e180a */
    { const u32 a = A(6) + 4 + (u32)(s32)(s16)D(5); const u32 v = GET32(a); D(6) = v; N = v >> 31 & 1; Z = v == 0; V = 0; C = 0; }   /* 35EA: 2c365004 */
    { cpu->cycles -= 40; PC = !(!Z) ? 0x3C70 : 0x35F2; }   /* 35EE: 67000680 */
    return 0x35EE;
}
static u32 run_35F2(void)
{
    { const u32 v = D(6); A(2) = (u32)(s32)(s32)v; }   /* 35F2: 2446 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); X = r < v; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 35F4: d040 */
    { const u32 a = A(2) + 8 + (u32)(s32)(s16)D(0); const u32 b = (u32)(s32)(s16)GET16(a); A(2) += b; }   /* 35F6: d4f20008 */
    { const u32 a = A(6) + 6400; A(1) = a; }   /* 35FA: 43ee1900 */
    { D(5) = 0x0u; }   /* 35FE: 7a00 */
    { D(6) = 0x0u; }   /* 3600: 7c00 */
    { const u32 a = A(2) + 2; const u32 v = GET8(a); D(7) = (D(7) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; V = 0; C = 0; }   /* 3602: 1e2a0002 */
    { cpu->cycles -= 64; PC = !(!N) ? 0x3C4E : 0x360A; }   /* 3606: 6b000646 */
    return 0x3606;
}
static u32 run_360A(void)
{
    { const u32 b = 0x7Fu; const u32 v = (u16)D(7); const u32 r = v & b; D(7) = (D(7) & 0xFFFF0000u) | (r); }   /* 360A: 0247007f */
    { D(0) = 0x4u; cpu->cycles -= 12; PC = 0x3610; }   /* 360E: 7004 */
    return 0x360E;
}
static u32 run_3610(void)
{
    { const u32 a = A(2) + 0 + (u32)(s32)(s16)D(0); const u32 b = GET8(a), v = (u8)D(2); const u32 r = (u8)(v - b); C = v < b; }   /* 3610: b4320000 */
    { cpu->cycles -= 20; PC = !(!C) ? 0x362C : 0x3616; }   /* 3614: 6516 */
    return 0x3614;
}
static u32 run_3616(void)
{
    { const u32 a = A(2) + 1 + (u32)(s32)(s16)D(0); const u32 b = GET8(a), v = (u8)D(2); const u32 r = (u8)(v - b); Z = r == 0; C = v < b; }   /* 3616: b4320001 */
    { cpu->cycles -= 20; PC = !C && !Z ? 0x362C : 0x361C; }   /* 361A: 6210 */
    return 0x361A;
}
static u32 run_361C(void)
{
    { const u32 v = A(2); const u32 to = A(1); PUT32(to, v); }   /* 361C: 228a */
    { const u32 a = A(1); A(1) += 4; const u32 v = GET32(a), b = D(0); const u32 r = (u32)(v + b); PUT32(a, r); }   /* 361E: d199 */
    { const u32 v = D(5); const u32 to = A(1); A(1) += 4; PUT32(to, v); }   /* 3620: 22c5 */
    { const u32 v = (u16)D(6), b = 1; const u32 r = (u16)(v + b); X = r < v; D(6) = (D(6) & 0xFFFF0000u) | (r); }   /* 3622: 5246 */
    { const u32 b = 0x21u; const u32 v = (u16)D(6); const u32 r = (u16)(v - b); N = r >> 15 & 1; V = ((v ^ b) & (v ^ r)) >> 15 & 1; C = v < b; }   /* 3624: 0c460021 */
    { cpu->cycles -= 66; PC = !C ? 0x3C56 : 0x362C; }   /* 3628: 6400062c */
    return 0x3628;
}
static u32 run_362C(void)
{
    { const u32 v = (u16)D(5), b = 1; const u32 r = (u16)(v + b); D(5) = (D(5) & 0xFFFF0000u) | (r); }   /* 362C: 5245 */
    { const u32 b = 0x20u; const u32 v = (u16)D(0); const u32 r = (u16)(v + b); X = r < v; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 362E: 06400020 */
    { cpu->cycles -= 22; PC = 0x3636; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x3610; } }   /* 3632: 51cfffdc */
    return 0x3632;
}
static u32 run_3636(void)
{
    { const u32 v = (u16)D(6); const u32 to = A(6) + 6180; PUT16(to, v); }   /* 3636: 3d461824 */
    { const u32 v = (u16)D(6); const u32 to = A(6) + 6184; PUT16(to, v); N = v >> 15 & 1; Z = v == 0; V = 0; C = 0; }   /* 363A: 3d461828 */
    { cpu->cycles -= 34; PC = !(!Z) ? 0x3C68 : 0x3642; }   /* 363E: 67000628 */
    return 0x363E;
}
static u32 run_3642(void)
{
    { const u32 a = A(6) + 6154; const u32 v = GET16(a); D(5) = (D(5) & 0xFFFF0000u) | (v); }   /* 3642: 3a2e180a */
    { const u32 a = A(6) + 11 + (u32)(s32)(s16)D(5); const u32 v = GET8(a); const u32 to = A(6) + 12 + (u32)(s32)(s16)D(5); PUT8(to, v); }   /* 3646: 1db6500b500c */
    { const u32 a = A(6) + 10 + (u32)(s32)(s16)D(5); const u32 v = GET8(a); const u32 to = A(6) + 11 + (u32)(s32)(s16)D(5); PUT8(to, v); }   /* 364C: 1db6500a500b */
    { const u32 v = (u8)D(2); const u32 to = A(6) + 10 + (u32)(s32)(s16)D(5); PUT8(to, v); }   /* 3652: 1d82500a */
    { const u32 v = (u8)D(3); const u32 to = A(6) + 13 + (u32)(s32)(s16)D(5); PUT8(to, v); }   /* 3656: 1d83500d */
    { const u32 a = A(6) + 4 + (u32)(s32)(s16)D(5); const u32 v = GET32(a); A(3) = (u32)(s32)(s32)v; }   /* 365A: 26765004 */
    { const u32 v = A(3); PUT32(0x3C8Au, v); }   /* 365E: 23cb00003c8a */
    { const u32 a = A(2) + 3; const u32 v = GET8(a); const u32 to = A(6) + 14 + (u32)(s32)(s16)D(5); PUT8(to, v); }   /* 3664: 1daa0003500e */
    { const u32 a = A(2); const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 366A: 1012 */
    { const u32 b = 0x70u; const u32 v = (u8)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 366C: 02000070 */
    { const u32 v = (u8)D(0); const u32 to = A(6) + 6165; PUT8(to, v); Z = v == 0; }   /* 3670: 1d401815 */
    { cpu->cycles -= 186; PC = !Z ? 0x3C78 : 0x3678; }   /* 3674: 66000602 */
    return 0x3674;
}
static u32 run_3678(void)
{
    { A(2) = 0x67ECu; }   /* 3678: 45fa3172 */
    { const u32 a = A(2); const u32 v = GET16(a), b = 1; const u32 r = (u16)(v + b); PUT16(a, r); }   /* 367C: 5252 */
    { const u32 a = A(6) + 6180; const u32 v = GET16(a); D(7) = (D(7) & 0xFFFF0000u) | (v); }   /* 367E: 3e2e1824 */
    { const u32 a = A(6) + 6400; A(3) = a; }   /* 3682: 47ee1900 */
    { const u32 a = A(3); const u32 v = GET32(a); A(2) = (u32)(s32)(s32)v; }   /* 3686: 2453 */
    { const u32 a = A(2) + 25; const u32 v = GET8(a), b = 1u << 7; Z = !(v & b); }   /* 3688: 082a00070019 */
    { cpu->cycles -= 78; PC = !(!Z) ? 0x378A : 0x3692; }   /* 368E: 670000fa */
    return 0x368E;
}
static u32 run_3692(void)
{
    { const u32 a = A(6) + 4096; A(4) = a; }   /* 3692: 49ee1000 */
    { const u32 v = 0x1Fu; D(6) = (D(6) & 0xFFFF0000u) | (v); }   /* 3696: 3c3c001f */
    { D(4) = 0x0u; }   /* 369A: 7800 */
    { D(5) = 0x0u; cpu->cycles -= 24; PC = 0x369E; }   /* 369C: 7a00 */
    return 0x369C;
}
static u32 run_369E(void)
{
    { const u32 a = A(4) + 58; const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 369E: 302c003a */
    { const u32 b = 0xFFC8u; const u32 v = (u16)D(0); const u32 r = v & b; Z = r == 0; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 36A2: 0240ffc8 */
    { cpu->cycles -= 26; PC = !Z ? 0x36B6 : 0x36A8; }   /* 36A6: 660e */
    return 0x36A6;
}
static u32 run_36A8(void)
{
    { const u32 v = (u16)D(5), b = 1; const u32 r = (u16)(v + b); D(5) = (D(5) & 0xFFFF0000u) | (r); }   /* 36A8: 5245 */
    { const u32 v = (u16)D(4); const u32 to = A(3) + 4; PUT16(to, v); }   /* 36AA: 37440004 */
    { A(3) += 8; }   /* 36AE: 504b */
    { const u32 b = (u16)D(5), v = (u16)D(7); const u32 r = (u16)(v - b); Z = r == 0; }   /* 36B0: be45 */
    { cpu->cycles -= 38; PC = !(!Z) ? 0x36D0 : 0x36B6; }   /* 36B2: 6700001c */
    return 0x36B2;
}
static u32 run_36B6(void)
{
    { const u32 b = 0x40u; const u32 v = (u16)D(4); const u32 r = (u16)(v + b); X = r < v; D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 36B6: 06440040 */
    { const u32 b = (u32)(s32)(s16)0x40u; A(4) += b; }   /* 36BA: d8fc0040 */
    { cpu->cycles -= 30; PC = 0x36C2; if (!(!(1))) { const u32 n = D(6) - 1 & 0xFFFF; D(6) = (D(6) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x369E; } }   /* 36BE: 51ceffde */
    return 0x36BE;
}
static u32 run_36C2(void)
{
    { const u32 a = A(6) + 4096; A(4) = a; }   /* 36C2: 49ee1000 */
    { const u32 v = 0x92u; D(0) = (D(0) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 36C6: 103c0092 */
    { A(7) -= 4; PUT32(A(7), 0x36CEu); cpu->cycles -= 34; PC = 0x5646; }   /* 36CA: 61001f7a */
    return 0x36CA;
}
static u32 run_36CE(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 36CE: 4e75 */
    return 0x36CE;
}
static u32 run_36D0(void)
{
    { const u32 a = A(6) + 4096; A(4) = a; }   /* 36D0: 49ee1000 */
    { const u32 a = A(6) + 6400; A(3) = a; cpu->cycles -= 16; PC = 0x36D8; }   /* 36D4: 47ee1900 */
    return 0x36D4;
}
static u32 run_36D8(void)
{
    { u32 a = A(7); a -= 4; PUT32(a, A(5)); a -= 4; PUT32(a, A(4)); A(7) = a; }   /* 36D8: 48e7000c */
    { const u32 a = A(3) + 4; const u32 v = GET16(a); D(4) = (D(4) & 0xFFFF0000u) | (v); }   /* 36DC: 382b0004 */
    { const u32 b = (u32)(s32)(s16)(u16)D(4); A(4) += b; }   /* 36E0: d8c4 */
    { const u32 v = (u16)D(4); const u32 r = v >> 1, c = v >> 0 & 1; D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 36E2: e24c */
    { const u32 b = (u32)(s32)(s16)(u16)D(4); A(5) += b; }   /* 36E4: dac4 */
    { const u32 b = (u16)D(4), v = (u16)D(4); const u32 r = (u16)(v + b); D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 36E6: d844 */
    { const u32 b = 0xFF08u; const u32 a = A(4) + 58; const u32 v = GET16(a); const u32 r = v | b; PUT16(a, r); }   /* 36E8: 006cff08003a */
    { const u32 v = 0x1000u; const u32 to = A(4) + 60; PUT16(to, v); }   /* 36EE: 397c1000003c */
    { A(7) -= 4; PUT32(A(7), 0x36F8u); cpu->cycles -= 118; PC = 0x38B2; }   /* 36F4: 610001bc */
    return 0x36F4;
}
static u32 run_36F8(void)
{
    { const u32 b = 0x1Fu; const u32 a = A(5) + 11; const u32 v = GET8(a); const u32 r = v | b; PUT8(a, r); }   /* 36F8: 002d001f000b */
    { u32 a = A(7); A(4) = GET32(a); a += 4; A(5) = GET32(a); a += 4; A(7) = a; }   /* 36FE: 4cdf3000 */
    { A(3) += 8; }   /* 3702: 504b */
    { const u32 v = (u16)D(7), b = 1; const u32 r = (u16)(v - b); Z = r == 0; D(7) = (D(7) & 0xFFFF0000u) | (r); }   /* 3704: 5347 */
    { cpu->cycles -= 62; PC = !Z ? 0x36D8 : 0x3708; }   /* 3706: 66d0 */
    return 0x3706;
}
static u32 run_3708(void)
{
    { const u32 a = A(6) + 6180; const u32 v = GET16(a); D(7) = (D(7) & 0xFFFF0000u) | (v); }   /* 3708: 3e2e1824 */
    { const u32 a = A(6) + 6400; A(3) = a; cpu->cycles -= 20; PC = 0x3710; }   /* 370C: 47ee1900 */
    return 0x370C;
}
static u32 run_3710(void)
{
    { const u32 a = A(3); const u32 v = GET32(a); A(2) = (u32)(s32)(s32)v; }   /* 3710: 2453 */
    { const u32 a = A(3) + 4; const u32 v = GET16(a); D(4) = (D(4) & 0xFFFF0000u) | (v); }   /* 3712: 382b0004 */
    { const u32 v = (u16)D(4); D(5) = (D(5) & 0xFFFF0000u) | (v); }   /* 3716: 3a04 */
    { const u32 v = (u16)D(5); const u32 r = v >> 1, c = v >> 0 & 1; D(5) = (D(5) & 0xFFFF0000u) | (r); }   /* 3718: e24d */
    { const u32 a = A(2) + 16; const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 371A: 302a0010 */
    { const u32 a = A(2) + 27; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 371E: 122a001b */
    { A(7) -= 4; PUT32(A(7), 0x3724u); cpu->cycles -= 74; PC = 0x3754; }   /* 3722: 6130 */
    return 0x3722;
}
static u32 run_3724(void)
{
    { const u32 b = (u16)D(3), v = (u16)D(0); const u32 r = v | b; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 3724: 8043 */
    { const u32 a = A(2) + 28; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 3726: 122a001c */
    { A(7) -= 4; PUT32(A(7), 0x372Cu); cpu->cycles -= 30; PC = 0x3754; }   /* 372A: 6128 */
    return 0x372A;
}
static u32 run_372C(void)
{
    { const u32 v = (u16)D(3); const u32 r = v >> 6, c = v >> 5 & 1; D(3) = (D(3) & 0xFFFF0000u) | (r); }   /* 372C: ec4b */
    { const u32 b = (u16)D(3), v = (u16)D(0); const u32 r = v | b; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 372E: 8043 */
    { const u32 v = (u16)D(0); const u32 to = A(5) + 14 + (u32)(s32)(s16)D(5); PUT16(to, v); }   /* 3730: 3b80500e */
    { const u32 a = A(5) + 0 + (u32)(s32)(s16)D(5); const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 3734: 10355000 */
    { const u32 b = 0x7u; const u32 v = (u8)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 3738: 02000007 */
    { const u32 b = 0x18u; const u32 v = (u8)D(0); const u32 r = v | b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 373C: 00000018 */
    { const u32 v = (u8)D(0); const u32 to = A(5) + 0 + (u32)(s32)(s16)D(5); PUT8(to, v); }   /* 3740: 1b805000 */
    { A(3) += 8; }   /* 3744: 504b */
    { const u32 v = (u16)D(7), b = 1; const u32 r = (u16)(v - b); Z = r == 0; X = v < b; D(7) = (D(7) & 0xFFFF0000u) | (r); }   /* 3746: 5347 */
    { cpu->cycles -= 98; PC = !Z ? 0x3710 : 0x374A; }   /* 3748: 66c6 */
    return 0x3748;
}
static u32 run_374A(void)
{
    { const u32 a = A(5); const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 374A: 1015 */
    { const u32 b = 0x10u; const u32 v = (u8)D(0); const u32 r = v | b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 374C: 00000010 */
    { const u32 v = (u8)D(0); const u32 to = A(5); PUT8(to, v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 3750: 1a80 */
    { cpu->cycles -= 36; PC = GET32(A(7)); A(7) += 4; }   /* 3752: 4e75 */
    return 0x3752;
}
static u32 run_3754(void)
{
    { const u32 v = (u8)D(1); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 3754: 1401 */
    { const u32 b = 0x7Fu; const u32 v = (u8)D(1); const u32 r = v & b; D(1) = (D(1) & 0xFFFFFF00u) | (r); }   /* 3756: 0201007f */
    { const u32 a = A(6) + 6400; A(0) = a; cpu->cycles -= 20; PC = 0x375E; }   /* 375A: 41ee1900 */
    return 0x375A;
}
static u32 run_375E(void)
{
    { const u32 a = A(0) + 7; const u32 b = GET8(a), v = (u8)D(1); const u32 r = (u8)(v - b); Z = r == 0; }   /* 375E: b2280007 */
    { cpu->cycles -= 18; PC = !(!Z) ? 0x3768 : 0x3764; }   /* 3762: 6704 */
    return 0x3762;
}
static u32 run_3764(void)
{
    { A(0) += 8; }   /* 3764: 5048 */
    { cpu->cycles -= 14; PC = 0x375E; }   /* 3766: 60f6 */
    return 0x3766;
}
static u32 run_3768(void)
{
    { const u32 a = A(0) + 4; const u32 v = GET16(a); D(3) = (D(3) & 0xFFFF0000u) | (v); }   /* 3768: 36280004 */
    { const u32 b = (u16)D(4), v = (u16)D(3); const u32 r = (u16)(v - b); X = v < b; D(3) = (D(3) & 0xFFFF0000u) | (r); }   /* 376C: 9644 */
    { const u32 b = 0x7C0u; const u32 v = (u16)D(3); const u32 r = v & b; D(3) = (D(3) & 0xFFFF0000u) | (r); }   /* 376E: 024307c0 */
    { const u32 b = 0x700u; const u32 v = (u16)D(3); const u32 r = (u16)(v - b); C = v < b; }   /* 3772: 0c430700 */
    { cpu->cycles -= 38; PC = !(!C) ? 0x377C : 0x3778; }   /* 3776: 6504 */
    return 0x3776;
}
static u32 run_3778(void)
{
    { const u32 b = 0x800u; const u32 v = (u16)D(3); const u32 r = (u16)(v + b); X = r < v; D(3) = (D(3) & 0xFFFF0000u) | (r); cpu->cycles -= 8; PC = 0x377C; }   /* 3778: 06430800 */
    return 0x3778;
}
static u32 run_377C(void)
{
    { const u32 v = (u8)D(2); D(2) = (D(2) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; }   /* 377C: 1402 */
    { cpu->cycles -= 10; PC = !N ? 0x3784 : 0x3780; }   /* 377E: 6a04 */
    return 0x377E;
}
static u32 run_3780(void)
{
    { const u32 b = 0x800u; const u32 v = (u16)D(3); const u32 r = (u16)(v + b); X = r < v; D(3) = (D(3) & 0xFFFF0000u) | (r); cpu->cycles -= 8; PC = 0x3784; }   /* 3780: 06430800 */
    return 0x3780;
}
static u32 run_3784(void)
{
    { const u32 b = 0xFC0u; const u32 v = (u16)D(3); const u32 r = v & b; N = r >> 15 & 1; Z = r == 0; V = 0; C = 0; D(3) = (D(3) & 0xFFFF0000u) | (r); }   /* 3784: 02430fc0 */
    { cpu->cycles -= 20; PC = GET32(A(7)); A(7) += 4; }   /* 3788: 4e75 */
    return 0x3788;
}
static u32 run_378A(void)
{
    { const u32 a = A(6) + 4096; A(4) = a; }   /* 378A: 49ee1000 */
    { const u32 v = 0x1Fu; D(6) = (D(6) & 0xFFFF0000u) | (v); }   /* 378E: 3c3c001f */
    { D(4) = 0x0u; }   /* 3792: 7800 */
    { D(1) = 0xFFFFFFFFu; }   /* 3794: 72ff */
    { D(2) = 0xFFFFFFFFu; }   /* 3796: 74ff */
    { const u32 v = GET16(0x3C86u); D(5) = (D(5) & 0xFFFF0000u) | (v); }   /* 3798: 3a3900003c86 */
    { const u32 a = A(6) + 6144; const u32 v = GET16(a); D(3) = (D(3) & 0xFFFF0000u) | (v); cpu->cycles -= 56; PC = 0x37A2; }   /* 379E: 362e1800 */
    return 0x379E;
}
static u32 run_37A2(void)
{
    { const u32 a = A(4) + 58; const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); Z = v == 0; }   /* 37A2: 302c003a */
    { cpu->cycles -= 22; PC = !(!Z) ? 0x3860 : 0x37AA; }   /* 37A6: 670000b8 */
    return 0x37A6;
}
static u32 run_37AA(void)
{
    { const u32 b = 0xFFCCu; const u32 v = (u16)D(0); const u32 r = v & b; Z = r == 0; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 37AA: 0240ffcc */
    { cpu->cycles -= 14; PC = !Z ? 0x37B2 : 0x37B0; }   /* 37AE: 6602 */
    return 0x37AE;
}
static u32 run_37B0(void)
{
    { const u32 v = (u16)D(4); D(1) = (D(1) & 0xFFFF0000u) | (v); cpu->cycles -= 4; PC = 0x37B2; }   /* 37B0: 3204 */
    return 0x37B0;
}
static u32 run_37B2(void)
{
    { const u32 a = A(4) + 6; const u32 b = GET16(a), v = (u16)D(3); const u32 r = (u16)(v - b); Z = r == 0; }   /* 37B2: b66c0006 */
    { cpu->cycles -= 18; PC = !Z ? 0x37DC : 0x37B8; }   /* 37B6: 6624 */
    return 0x37B6;
}
static u32 run_37B8(void)
{
    { const u32 b = 0xFFC0u; const u32 v = (u16)D(0); const u32 r = v & b; Z = r == 0; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 37B8: 0240ffc0 */
    { cpu->cycles -= 14; PC = !Z ? 0x37DC : 0x37BE; }   /* 37BC: 661e */
    return 0x37BC;
}
static u32 run_37BE(void)
{
    { const u32 v = (u16)D(4); D(2) = (D(2) & 0xFFFF0000u) | (v); }   /* 37BE: 3404 */
    { const u32 a = A(4) + 58; const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 37C0: 302c003a */
    { const u32 b = 0xFFC8u; const u32 v = (u16)D(0); const u32 r = v & b; Z = r == 0; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 37C4: 0240ffc8 */
    { cpu->cycles -= 30; PC = !Z ? 0x37DC : 0x37CA; }   /* 37C8: 6612 */
    return 0x37C8;
}
static u32 run_37CA(void)
{
    { const u32 a = A(4) + 2; const u32 b = GET16(a), v = (u16)D(5); const u32 r = (u16)(v - b); Z = r == 0; }   /* 37CA: ba6c0002 */
    { cpu->cycles -= 18; PC = !Z ? 0x37D6 : 0x37D0; }   /* 37CE: 6606 */
    return 0x37CE;
}
static u32 run_37D0(void)
{
    { const u32 v = D(1) << 16 | D(1) >> 16; D(1) = v; }   /* 37D0: 4841 */
    { const u32 v = (u16)D(4); D(1) = (D(1) & 0xFFFF0000u) | (v); }   /* 37D2: 3204 */
    { const u32 v = D(1) << 16 | D(1) >> 16; D(1) = v; cpu->cycles -= 12; PC = 0x37D6; }   /* 37D4: 4841 */
    return 0x37D4;
}
static u32 run_37D6(void)
{
    { const u32 v = D(2) << 16 | D(2) >> 16; D(2) = v; }   /* 37D6: 4842 */
    { const u32 v = (u16)D(4); D(2) = (D(2) & 0xFFFF0000u) | (v); }   /* 37D8: 3404 */
    { const u32 v = D(2) << 16 | D(2) >> 16; D(2) = v; cpu->cycles -= 12; PC = 0x37DC; }   /* 37DA: 4842 */
    return 0x37DA;
}
static u32 run_37DC(void)
{
    { const u32 b = 0x40u; const u32 v = (u16)D(4); const u32 r = (u16)(v + b); D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 37DC: 06440040 */
    { const u32 b = (u32)(s32)(s16)0x40u; A(4) += b; }   /* 37E0: d8fc0040 */
    { cpu->cycles -= 30; PC = 0x37E8; if (!(!(1))) { const u32 n = D(6) - 1 & 0xFFFF; D(6) = (D(6) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x37A2; } }   /* 37E4: 51ceffbc */
    return 0x37E4;
}
static u32 run_37E8(void)
{
    { const u32 v = (u16)D(1); D(4) = (D(4) & 0xFFFF0000u) | (v); N = v >> 15 & 1; }   /* 37E8: 3801 */
    { cpu->cycles -= 10; PC = !N ? 0x3860 : 0x37EC; }   /* 37EA: 6a74 */
    return 0x37EA;
}
static u32 run_37EC(void)
{
    { const u32 v = D(1) << 16 | D(1) >> 16; D(1) = v; }   /* 37EC: 4841 */
    { const u32 v = (u16)D(1); D(4) = (D(4) & 0xFFFF0000u) | (v); N = v >> 15 & 1; }   /* 37EE: 3801 */
    { cpu->cycles -= 14; PC = !N ? 0x3860 : 0x37F2; }   /* 37F0: 6a6e */
    return 0x37F0;
}
static u32 run_37F2(void)
{
    { const u32 v = D(2) << 16 | D(2) >> 16; D(2) = v; }   /* 37F2: 4842 */
    { const u32 v = (u16)D(2); D(4) = (D(4) & 0xFFFF0000u) | (v); N = v >> 15 & 1; }   /* 37F4: 3802 */
    { cpu->cycles -= 14; PC = !N ? 0x3860 : 0x37F8; }   /* 37F6: 6a68 */
    return 0x37F6;
}
static u32 run_37F8(void)
{
    { const u32 v = D(2) << 16 | D(2) >> 16; D(2) = v; }   /* 37F8: 4842 */
    { const u32 v = (u16)D(2); D(4) = (D(4) & 0xFFFF0000u) | (v); N = v >> 15 & 1; }   /* 37FA: 3802 */
    { cpu->cycles -= 14; PC = !(!N) ? 0x380C : 0x37FE; }   /* 37FC: 6b0e */
    return 0x37FC;
}
static u32 run_37FE(void)
{
    { cpu->cycles -= 6; PC = 0x3860; }   /* 37FE: 6060 */
    return 0x37FE;
}
static u32 run_380C(void)
{
    { const u32 a = A(6) + 4096; A(4) = a; }   /* 380C: 49ee1000 */
    { D(6) = 0x1Fu; }   /* 3810: 7c1f */
    { D(0) = 0x0u; }   /* 3812: 7000 */
    { D(1) = 0x0u; }   /* 3814: 7200 */
    { D(2) = 0x0u; }   /* 3816: 7400 */
    { D(4) = 0x0u; }   /* 3818: 7800 */
    { const u32 a = A(4) + 62; const u32 v = GET16(a); D(1) = (D(1) & 0xFFFF0000u) | (v); }   /* 381A: 322c003e */
    { D(3) = 0x0u; }   /* 381E: 7600 */
    { const u32 b = 0x1000u; const u32 v = (u16)D(1); const u32 r = (u16)(v - b); Z = r == 0; C = v < b; }   /* 3820: 0c411000 */
    { cpu->cycles -= 58; PC = !(!C && !Z) ? 0x382E : 0x3826; }   /* 3824: 6308 */
    return 0x3824;
}
static u32 run_3826(void)
{
    { const u32 b = 0xF000u; const u32 v = (u16)D(1); const u32 r = (u16)(v - b); C = v < b; }   /* 3826: 0c41f000 */
    { cpu->cycles -= 14; PC = !C ? 0x382E : 0x382C; }   /* 382A: 6402 */
    return 0x382A;
}
static u32 run_382C(void)
{
    { cpu->cycles -= 6; PC = 0x3834; }   /* 382C: 6006 */
    return 0x382C;
}
static u32 run_382E(void)
{
    { const u32 v = 0x8000u; D(3) = (D(3) & 0xFFFF0000u) | (v); }   /* 382E: 363c8000 */
    { const u32 b = (u16)D(3), v = (u16)D(1); const u32 r = (u16)(v + b); D(1) = (D(1) & 0xFFFF0000u) | (r); cpu->cycles -= 12; PC = 0x3834; }   /* 3832: d243 */
    return 0x3832;
}
static u32 run_3834(void)
{
    { const u32 a = A(4) + 62 + (u32)(s32)(s16)D(2); const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 3834: 3034203e */
    { const u32 b = (u16)D(3), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 3838: d043 */
    { const u32 b = (u16)D(1), v = (u16)D(0); const u32 r = (u16)(v - b); C = v < b; }   /* 383A: b041 */
    { cpu->cycles -= 28; PC = !(!C) ? 0x384E : 0x383E; }   /* 383C: 6510 */
    return 0x383C;
}
static u32 run_383E(void)
{
    { const u32 v = (u16)D(0); D(1) = (D(1) & 0xFFFF0000u) | (v); }   /* 383E: 3200 */
    { const u32 a = A(4) + 58 + (u32)(s32)(s16)D(2); const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 3840: 3034203a */
    { const u32 b = 0xFFC0u; const u32 v = (u16)D(0); const u32 r = v & b; Z = r == 0; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 3844: 0240ffc0 */
    { cpu->cycles -= 32; PC = !Z ? 0x384E : 0x384A; }   /* 3848: 6604 */
    return 0x3848;
}
static u32 run_384A(void)
{
    { const u32 v = (u16)D(2); D(4) = (D(4) & 0xFFFF0000u) | (v); }   /* 384A: 3802 */
    { cpu->cycles -= 10; PC = 0x3860; }   /* 384C: 6012 */
    return 0x384C;
}
static u32 run_384E(void)
{
    { const u32 b = 0x40u; const u32 v = (u16)D(2); const u32 r = (u16)(v + b); X = r < v; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 384E: 06420040 */
    { cpu->cycles -= 18; PC = 0x3856; if (!(!(1))) { const u32 n = D(6) - 1 & 0xFFFF; D(6) = (D(6) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x3834; } }   /* 3852: 51ceffe0 */
    return 0x3852;
}
static u32 run_3856(void)
{
    { const u32 v = 0x99u; D(0) = (D(0) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 3856: 103c0099 */
    { A(7) -= 4; PUT32(A(7), 0x385Eu); cpu->cycles -= 26; PC = 0x5646; }   /* 385A: 61001dea */
    return 0x385A;
}
static u32 run_385E(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 385E: 4e75 */
    return 0x385E;
}
static u32 run_3860(void)
{
    { const u32 a = A(6) + 4096; A(4) = a; }   /* 3860: 49ee1000 */
    { const u32 b = (u32)(s32)(s16)(u16)D(4); A(4) += b; }   /* 3864: d8c4 */
    { const u32 v = 0x100000u; A(5) = (u32)(s32)(s32)v; }   /* 3866: 2a7c00100000 */
    { const u32 v = (u16)D(4); const u32 r = v >> 1, c = v >> 0 & 1; D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 386C: e24c */
    { const u32 b = (u32)(s32)(s16)(u16)D(4); A(5) += b; }   /* 386E: dac4 */
    { const u32 b = (u16)D(4), v = (u16)D(4); const u32 r = (u16)(v + b); D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 3870: d844 */
    { const u32 b = 0x1Fu; const u32 a = A(5) + 11; const u32 v = GET8(a); const u32 r = v | b; PUT8(a, r); }   /* 3872: 002d001f000b */
    { const u32 b = 0x8u; const u32 a = A(4) + 58; const u32 v = GET16(a); const u32 r = v | b; PUT16(a, r); }   /* 3878: 006c0008003a */
    { const u32 v = 0x1000u; const u32 to = A(4) + 60; PUT16(to, v); }   /* 387E: 397c1000003c */
    { A(7) -= 4; PUT32(A(7), 0x3888u); cpu->cycles -= 122; PC = 0x38B2; }   /* 3884: 6100002c */
    return 0x3884;
}
static u32 run_3888(void)
{
    { const u32 a = A(5); const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 3888: 1015 */
    { const u32 b = 0x7u; const u32 v = (u8)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 388A: 02000007 */
    { const u32 b = 0x18u; const u32 v = (u8)D(0); const u32 r = v | b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 388E: 00000018 */
    { const u32 v = (u8)D(0); const u32 to = A(5); PUT8(to, v); }   /* 3892: 1a80 */
    { A(3) += 8; }   /* 3894: 504b */
    { const u32 v = (u16)D(7), b = 1; const u32 r = (u16)(v - b); Z = r == 0; X = v < b; D(7) = (D(7) & 0xFFFF0000u) | (r); }   /* 3896: 5347 */
    { cpu->cycles -= 50; PC = !(!Z) ? 0x389E : 0x389A; }   /* 3898: 6704 */
    return 0x3898;
}
static u32 run_389A(void)
{
    { cpu->cycles -= 10; PC = 0x378A; }   /* 389A: 6000feee */
    return 0x389A;
}
static u32 run_389E(void)
{
    { const u32 v = 0x100000u; A(5) = (u32)(s32)(s32)v; }   /* 389E: 2a7c00100000 */
    { const u32 a = A(6) + 4096; A(4) = a; }   /* 38A4: 49ee1000 */
    { const u32 a = A(5); const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 38A8: 1015 */
    { const u32 b = 0x10u; const u32 v = (u8)D(0); const u32 r = v | b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 38AA: 00000010 */
    { const u32 v = (u8)D(0); const u32 to = A(5); PUT8(to, v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 38AE: 1a80 */
    { cpu->cycles -= 56; PC = GET32(A(7)); A(7) += 4; }   /* 38B0: 4e75 */
    return 0x38B0;
}
static u32 run_38B2(void)
{
    { const u32 v = GET16(0x67ECu); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 38B2: 3039000067ec */
    { const u32 v = (u16)D(0); const u32 to = A(4) + 62; PUT16(to, v); }   /* 38B8: 3940003e */
    { const u32 a = A(5); const u32 v = GET8(a); D(5) = (D(5) & 0xFFFFFF00u) | (v); }   /* 38BC: 1a15 */
    { const u32 b = 0x7u; const u32 v = (u8)D(5); const u32 r = v & b; D(5) = (D(5) & 0xFFFFFF00u) | (r); }   /* 38BE: 02050007 */
    { const u32 b = 0x10u; const u32 v = (u8)D(5); const u32 r = v | b; D(5) = (D(5) & 0xFFFFFF00u) | (r); }   /* 38C2: 00050010 */
    { const u32 v = (u8)D(5); const u32 to = A(5); PUT8(to, v); }   /* 38C6: 1a85 */
    { const u32 a = A(6) + 6144; const u32 v = GET16(a); const u32 to = A(4) + 6; PUT16(to, v); }   /* 38C8: 396e18000006 */
    { const u32 v = GET16(0x3C86u); D(1) = (D(1) & 0xFFFF0000u) | (v); }   /* 38CE: 323900003c86 */
    { const u32 v = GET16(0x3C88u); D(3) = (D(3) & 0xFFFF0000u) | (v); }   /* 38D4: 363900003c88 */
    { const u32 v = (u16)D(1); const u32 to = A(4) + 2; PUT16(to, v); }   /* 38DA: 39410002 */
    { const u32 v = (u8)D(3); const u32 to = A(4) + 1; PUT8(to, v); }   /* 38DE: 19430001 */
    { const u32 a = A(3); const u32 v = GET32(a); A(2) = (u32)(s32)(s32)v; }   /* 38E2: 2453 */
    { const u32 a = A(2) + 16; const u32 v = GET16(a); D(6) = (D(6) & 0xFFFF0000u) | (v); }   /* 38E4: 3c2a0010 */
    { const u32 v = A(2); const u32 to = A(4) + 8; PUT32(to, v); }   /* 38E8: 294a0008 */
    { const u32 v = GET32(0x3C8Au); D(5) = v; }   /* 38EC: 2a3900003c8a */
    { const u32 a = A(2) + 2; const u32 b = GET32(a), v = D(5); const u32 r = (u32)(v + b); D(5) = r; }   /* 38F2: daaa0002 */
    { const u32 v = D(5); const u32 to = A(5); PUT32(to, v); }   /* 38F6: 2a85 */
    { const u32 v = (u16)D(6); const u32 to = A(5) + 14; PUT16(to, v); }   /* 38F8: 3b46000e */
    { const u32 a = A(2) + 6; const u32 v = GET32(a); const u32 to = A(5) + 4; PUT32(to, v); }   /* 38FC: 2b6a00060004 */
    { const u32 a = A(2) + 10; const u32 v = GET32(a); const u32 to = A(5) + 8; PUT32(to, v); }   /* 3902: 2b6a000a0008 */
    { const u32 a = A(2) + 14; const u32 v = GET8(a); D(6) = (D(6) & 0xFFFFFF00u) | (v); }   /* 3908: 1c2a000e */
    { const u32 a = A(2) + 20; const u32 v = GET16(a); D(5) = (D(5) & 0xFFFF0000u) | (v); }   /* 390C: 3a2a0014 */
    { const u32 v = (u8)D(6); const u32 to = A(5) + 12; PUT8(to, v); N = v >> 7 & 1; }   /* 3910: 1b46000c */
    { cpu->cycles -= 334; PC = !N ? 0x391A : 0x3916; }   /* 3914: 6a04 */
    return 0x3914;
}
static u32 run_3916(void)
{
    { const u32 b = 0xFF18u; const u32 v = (u16)D(5); const u32 r = v & b; D(5) = (D(5) & 0xFFFF0000u) | (r); cpu->cycles -= 8; PC = 0x391A; }   /* 3916: 0245ff18 */
    return 0x3916;
}
static u32 run_391A(void)
{
    { const u32 v = (u16)D(5); const u32 to = A(5) + 18; PUT16(to, v); }   /* 391A: 3b450012 */
    { const u32 a = A(2) + 22; const u32 v = GET16(a); const u32 to = A(5) + 20; PUT16(to, v); }   /* 391E: 3b6a00160014 */
    { const u32 a = A(2) + 24; const u32 v = GET8(a); D(6) = (D(6) & 0xFFFFFF00u) | (v); }   /* 3924: 1c2a0018 */
    { const u32 a = A(6) + 6193; const u32 v = GET8(a); D(5) = (D(5) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; }   /* 3928: 1a2e1831 */
    { cpu->cycles -= 62; PC = !N ? 0x3934 : 0x392E; }   /* 392C: 6a06 */
    return 0x392C;
}
static u32 run_392E(void)
{
    { const u32 b = 0xE0u; const u32 v = (u8)D(6); const u32 r = v & b; D(6) = (D(6) & 0xFFFFFF00u) | (r); }   /* 392E: 020600e0 */
    { cpu->cycles -= 14; PC = 0x3950; }   /* 3932: 601c */
    return 0x3932;
}
static u32 run_3934(void)
{
    { const u32 a = A(6) + 6154; const u32 v = GET16(a); D(5) = (D(5) & 0xFFFF0000u) | (v); }   /* 3934: 3a2e180a */
    { const u32 a = A(6) + 1 + (u32)(s32)(s16)D(5); const u32 v = GET8(a); D(5) = (D(5) & 0xFFFFFF00u) | (v); }   /* 3938: 1a365001 */
    { const u32 v = D(5), b = 1u << 6; Z = !(v & b); }   /* 393C: 08050006 */
    { cpu->cycles -= 40; PC = !Z ? 0x3946 : 0x3942; }   /* 3940: 6604 */
    return 0x3940;
}
static u32 run_3942(void)
{
    { const u32 v = (u8)D(5); D(5) = (D(5) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; }   /* 3942: 1a05 */
    { cpu->cycles -= 10; PC = !N ? 0x3950 : 0x3946; }   /* 3944: 6a0a */
    return 0x3944;
}
static u32 run_3946(void)
{
    { const u32 b = 0x1Fu; const u32 v = (u8)D(5); const u32 r = v & b; D(5) = (D(5) & 0xFFFFFF00u) | (r); }   /* 3946: 0205001f */
    { const u32 b = 0xE0u; const u32 v = (u8)D(6); const u32 r = v & b; D(6) = (D(6) & 0xFFFFFF00u) | (r); }   /* 394A: 020600e0 */
    { const u32 b = (u8)D(5), v = (u8)D(6); const u32 r = v | b; D(6) = (D(6) & 0xFFFFFF00u) | (r); cpu->cycles -= 20; PC = 0x3950; }   /* 394E: 8c05 */
    return 0x394E;
}
static u32 run_3950(void)
{
    { const u32 a = A(5) + 22; const u32 b = GET8(a), v = (u8)D(6); const u32 r = (u8)(v - b); Z = r == 0; }   /* 3950: bc2d0016 */
    { cpu->cycles -= 18; PC = !(!Z) ? 0x395A : 0x3956; }   /* 3954: 6704 */
    return 0x3954;
}
static u32 run_3956(void)
{
    { const u32 v = (u8)D(6); const u32 to = A(5) + 22; PUT8(to, v); cpu->cycles -= 12; PC = 0x395A; }   /* 3956: 1b460016 */
    return 0x3956;
}
static u32 run_395A(void)
{
    { const u32 v = (u8)D(6); const u32 to = A(4) + 4; PUT8(to, v); }   /* 395A: 19460004 */
    { D(6) = (D(6) & 0xFFFF0000u) | (0); }   /* 395E: 4246 */
    { const u32 a = A(2) + 2; const u32 v = GET8(a), b = 1u << 5; Z = !(v & b); }   /* 3960: 082a00050002 */
    { cpu->cycles -= 38; PC = !Z ? 0x398A : 0x3968; }   /* 3966: 6622 */
    return 0x3966;
}
static u32 run_3968(void)
{
    { const u32 a = A(2) + 23; const u32 v = GET8(a); D(6) = (D(6) & 0xFFFFFF00u) | (v); }   /* 3968: 1c2a0017 */
    { const u32 b = 0x7u; const u32 v = (u8)D(6); const u32 r = v & b; Z = r == 0; D(6) = (D(6) & 0xFFFFFF00u) | (r); }   /* 396C: 02060007 */
    { cpu->cycles -= 26; PC = !Z ? 0x398A : 0x3972; }   /* 3970: 6618 */
    return 0x3970;
}
static u32 run_3972(void)
{
    { const u32 a = A(2) + 24; const u32 v = GET8(a); D(6) = (D(6) & 0xFFFFFF00u) | (v); }   /* 3972: 1c2a0018 */
    { const u32 b = 0xE0u; const u32 v = (u8)D(6); const u32 r = v & b; Z = r == 0; D(6) = (D(6) & 0xFFFFFF00u) | (r); }   /* 3976: 020600e0 */
    { cpu->cycles -= 26; PC = !Z ? 0x398A : 0x397C; }   /* 397A: 660e */
    return 0x397A;
}
static u32 run_397C(void)
{
    { const u32 a = A(2) + 15; const u32 v = GET8(a); D(6) = (D(6) & 0xFFFFFF00u) | (v); }   /* 397C: 1c2a000f */
    { const u32 a = A(4) + 5; const u32 v = GET8(a), b = 1u << 0; PUT8(a, v & ~b); }   /* 3980: 08ac00000005 */
    { cpu->cycles -= 42; PC = 0x3AAA; }   /* 3986: 60000122 */
    return 0x3986;
}
static u32 run_398A(void)
{
    { const u32 a = A(4) + 5; const u32 v = GET8(a), b = 1u << 0; PUT8(a, v | b); }   /* 398A: 08ec00000005 */
    { const u32 a = A(4) + 1; const u32 v = GET8(a); D(6) = (D(6) & 0xFFFFFF00u) | (v); }   /* 3990: 1c2c0001 */
    { const u32 v = GET32(0x3C8Au); A(1) = (u32)(s32)(s32)v; }   /* 3994: 227900003c8a */
    { const u32 a = A(1) + 2; const u32 b = (u32)(s32)(s16)GET16(a); A(1) += b; }   /* 399A: d2e90002 */
    { D(5) = 0x0u; }   /* 399E: 7a00 */
    { const u32 a = A(2) + 29; const u32 v = GET8(a); D(5) = (D(5) & 0xFFFFFF00u) | (v); }   /* 39A0: 1a2a001d */
    { const u32 b = (u16)D(5), v = (u16)D(5); const u32 r = (u16)(v + b); D(5) = (D(5) & 0xFFFF0000u) | (r); }   /* 39A4: da45 */
    { const u32 b = (u32)(s32)(s32)D(5); A(1) += b; }   /* 39A6: d3c5 */
    { const u32 b = (u16)D(5), v = (u16)D(5); const u32 r = (u16)(v + b); D(5) = (D(5) & 0xFFFF0000u) | (r); }   /* 39A8: da45 */
    { const u32 b = (u16)D(5), v = (u16)D(5); const u32 r = (u16)(v + b); D(5) = (D(5) & 0xFFFF0000u) | (r); }   /* 39AA: da45 */
    { const u32 b = (u32)(s32)(s32)D(5); A(1) += b; }   /* 39AC: d3c5 */
    { D(1) = 0x0u; }   /* 39AE: 7200 */
    { D(2) = 0x0u; }   /* 39B0: 7400 */
    { const u32 a = A(1); A(1) += 1; const u32 v = GET8(a); D(3) = (D(3) & 0xFFFFFF00u) | (v); }   /* 39B2: 1619 */
    { const u32 a = A(1); const u32 b = GET8(a), v = (u8)D(6); const u32 r = (u8)(v - b); Z = r == 0; C = v < b; }   /* 39B4: bc11 */
    { cpu->cycles -= 142; PC = !(!C && !Z) ? 0x39D2 : 0x39B8; }   /* 39B6: 631a */
    return 0x39B6;
}
static u32 run_39B8(void)
{
    { const u32 a = A(1); A(1) += 1; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 39B8: 1219 */
    { const u32 a = A(1); A(1) += 1; const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 39BA: 1419 */
    { const u32 a = A(1); A(1) += 1; const u32 v = GET8(a); D(3) = (D(3) & 0xFFFFFF00u) | (v); }   /* 39BC: 1619 */
    { const u32 a = A(1); const u32 b = GET8(a), v = (u8)D(6); const u32 r = (u8)(v - b); Z = r == 0; C = v < b; }   /* 39BE: bc11 */
    { cpu->cycles -= 38; PC = !(!C && !Z) ? 0x39D2 : 0x39C2; }   /* 39C0: 6310 */
    return 0x39C0;
}
static u32 run_39C2(void)
{
    { const u32 a = A(1); A(1) += 1; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 39C2: 1219 */
    { const u32 a = A(1); A(1) += 1; const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 39C4: 1419 */
    { const u32 a = A(1); A(1) += 1; const u32 v = GET8(a); D(3) = (D(3) & 0xFFFFFF00u) | (v); }   /* 39C6: 1619 */
    { const u32 a = A(1); const u32 b = GET8(a), v = (u8)D(6); const u32 r = (u8)(v - b); Z = r == 0; C = v < b; }   /* 39C8: bc11 */
    { cpu->cycles -= 38; PC = !(!C && !Z) ? 0x39D2 : 0x39CC; }   /* 39CA: 6306 */
    return 0x39CA;
}
static u32 run_39CC(void)
{
    { const u32 a = A(1); A(1) += 1; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 39CC: 1219 */
    { const u32 a = A(1); A(1) += 1; const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 39CE: 1419 */
    { const u32 a = A(1); A(1) += 1; const u32 v = GET8(a); D(3) = (D(3) & 0xFFFFFF00u) | (v); cpu->cycles -= 24; PC = 0x39D2; }   /* 39D0: 1619 */
    return 0x39D0;
}
static u32 run_39D2(void)
{
    { const u32 b = (u8)D(1), v = (u8)D(6); const u32 r = (u8)(v - b); D(6) = (D(6) & 0xFFFFFF00u) | (r); }   /* 39D2: 9c01 */
    { const u32 v = (u8)D(3); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 39D4: 1203 */
    { const u32 b = 0x7u; const u32 v = (u16)D(1); const u32 r = v & b; D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 39D6: 02410007 */
    { const u32 b = (u16)D(1), v = (u16)D(1); const u32 r = (u16)(v + b); D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 39DA: d241 */
    { const u32 v = (u8)D(3); const u32 r = v >> 4, c = v >> 3 & 1; V = 0; C = c; X = c; N = r >> 7; Z = r == 0; D(3) = (D(3) & 0xFFFFFF00u) | (r); }   /* 39DC: e80b */
    { const u32 a = 0x39E0u + 2 + (u32)(s32)(s16)D(1); cpu->cycles -= 44; PC = a; }   /* 39DE: 4efb1002 */
    return 0x39DE;
}
static u32 run_39E4(void)
{
    { cpu->cycles -= 6; PC = 0x39FE; }   /* 39E4: 6018 */
    return 0x39E4;
}
static u32 run_39E6(void)
{
    { cpu->cycles -= 6; PC = 0x39F4; }   /* 39E6: 600c */
    return 0x39E6;
}
static u32 run_39E8(void)
{
    { cpu->cycles -= 6; PC = 0x3A32; }   /* 39E8: 6048 */
    return 0x39E8;
}
static u32 run_39F4(void)
{
    { const u32 b = (u8)D(2), v = (u8)D(6); const u32 r = (u8)(v + b); N = r >> 7 & 1; D(6) = (D(6) & 0xFFFFFF00u) | (r); }   /* 39F4: dc02 */
    { cpu->cycles -= 10; PC = 0x3A3E; }   /* 39F6: 6046 */
    return 0x39F6;
}
static u32 run_39FE(void)
{
    { cpu->cycles -= 6; PC = !(!C) ? 0x3A06 : 0x3A00; }   /* 39FE: 6506 */
    return 0x39FE;
}
static u32 run_3A00(void)
{
    cpu->cycles -= 0; PC = 0x3A00; step_any();
    { const u32 b = (u8)D(2), v = (u8)D(6); const u32 r = (u8)(v + b); N = r >> 7 & 1; D(6) = (D(6) & 0xFFFFFF00u) | (r); }   /* 3A02: dc02 */
    { cpu->cycles -= 10; PC = 0x3A3E; }   /* 3A04: 6038 */
    return 0x3A04;
}
static u32 run_3A06(void)
{
    { const u32 b = 0x7Fu; const u32 v = (u16)D(6); const u32 r = v & b; D(6) = (D(6) & 0xFFFF0000u) | (r); }   /* 3A06: 0246007f */
    { const u32 v = (u16)D(6); const u32 r = (u16)(v << 2), c = v >> 14 & 1; D(6) = (D(6) & 0xFFFF0000u) | (r); }   /* 3A0A: e54e */
    { const u32 v = (u16)D(6); D(1) = (D(1) & 0xFFFF0000u) | (v); }   /* 3A0C: 3206 */
    { const u32 b = (u16)D(1), v = (u16)D(6); const u32 r = (u16)(v + b); D(6) = (D(6) & 0xFFFF0000u) | (r); }   /* 3A0E: dc41 */
    { const u32 b = (u16)D(1), v = (u16)D(6); const u32 r = (u16)(v + b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 15 & 1; C = r < v; X = r < v; D(6) = (D(6) & 0xFFFF0000u) | (r); }   /* 3A10: dc41 */
    cpu->cycles -= 30; PC = 0x3A12; step_any();
    { const u32 v = (u16)D(6); const u32 r = v >> 3, c = v >> 2 & 1; D(6) = (D(6) & 0xFFFF0000u) | (r); }   /* 3A14: e64e */
    { const u32 b = (u8)D(2), v = (u8)D(6); const u32 r = (u8)(v + b); N = r >> 7 & 1; D(6) = (D(6) & 0xFFFFFF00u) | (r); }   /* 3A16: dc02 */
    { cpu->cycles -= 22; PC = 0x3A3E; }   /* 3A18: 6024 */
    return 0x3A18;
}
static u32 run_3A32(void)
{
    cpu->cycles -= 0; PC = 0x3A32; step_any();
    { const u32 b = (u8)D(2), v = (u8)D(6); const u32 r = (u8)(v + b); N = r >> 7 & 1; D(6) = (D(6) & 0xFFFFFF00u) | (r); }   /* 3A34: dc02 */
    { cpu->cycles -= 10; PC = 0x3A3E; }   /* 3A36: 6006 */
    return 0x3A36;
}
static u32 run_3A3E(void)
{
    { cpu->cycles -= 6; PC = !N ? 0x3A4A : 0x3A40; }   /* 3A3E: 6a0a */
    return 0x3A3E;
}
static u32 run_3A40(void)
{
    { D(2) = 0x0u; }   /* 3A40: 7400 */
    { const u32 b = (u8)D(6), v = (u8)D(6); const u32 r = (u8)(v + b); N = r >> 7 & 1; D(6) = (D(6) & 0xFFFFFF00u) | (r); }   /* 3A42: dc06 */
    { cpu->cycles -= 14; PC = !(!N) ? 0x3A48 : 0x3A46; }   /* 3A44: 6b02 */
    return 0x3A44;
}
static u32 run_3A46(void)
{
    { D(2) = 0x7Fu; cpu->cycles -= 4; PC = 0x3A48; }   /* 3A46: 747f */
    return 0x3A46;
}
static u32 run_3A48(void)
{
    { const u32 v = (u16)D(2); D(6) = (D(6) & 0xFFFF0000u) | (v); cpu->cycles -= 4; PC = 0x3A4A; }   /* 3A48: 3c02 */
    return 0x3A48;
}
static u32 run_3A4A(void)
{
    { const u32 a = A(6) + 6154; const u32 v = GET16(a); D(1) = (D(1) & 0xFFFF0000u) | (v); }   /* 3A4A: 322e180a */
    { const u32 b = 0x7Fu; const u32 v = (u16)D(6); const u32 r = v & b; Z = r == 0; D(6) = (D(6) & 0xFFFF0000u) | (r); }   /* 3A4E: 0246007f */
    { cpu->cycles -= 26; PC = !Z ? 0x3A56 : 0x3A54; }   /* 3A52: 6602 */
    return 0x3A52;
}
static u32 run_3A54(void)
{
    { const u32 v = (u16)D(6), b = 1; const u32 r = (u16)(v + b); D(6) = (D(6) & 0xFFFF0000u) | (r); cpu->cycles -= 4; PC = 0x3A56; }   /* 3A54: 5246 */
    return 0x3A54;
}
static u32 run_3A56(void)
{
    { D(5) = 0x0u; }   /* 3A56: 7a00 */
    { const u32 a = A(2) + 15; const u32 v = GET8(a); D(5) = (D(5) & 0xFFFFFF00u) | (v); }   /* 3A58: 1a2a000f */
    { const u32 v = (u8)D(5); const u32 r = (u8)~v; D(5) = (D(5) & 0xFFFFFF00u) | (r); }   /* 3A5C: 4605 */
    { const u32 a = A(6) + 14 + (u32)(s32)(s16)D(1); const u32 v = GET8(a); D(3) = (D(3) & 0xFFFFFF00u) | (v); Z = v == 0; }   /* 3A5E: 1636100e */
    { cpu->cycles -= 40; PC = !(!Z) ? 0x3A74 : 0x3A64; }   /* 3A62: 6710 */
    return 0x3A62;
}
static u32 run_3A64(void)
{
    { const u32 v = (u16)(s16)(s8)D(3); D(3) = (D(3) & 0xFFFF0000u) | (v); }   /* 3A64: 4883 */
    { const u32 b = (u16)D(3), v = (u16)D(5); const u32 r = (u16)(v + b); N = r >> 15 & 1; X = r < v; D(5) = (D(5) & 0xFFFF0000u) | (r); }   /* 3A66: da43 */
    { cpu->cycles -= 18; PC = !(!N) ? 0x3C5E : 0x3A6C; }   /* 3A68: 6b0001f4 */
    return 0x3A68;
}
static u32 run_3A6C(void)
{
    { const u32 b = 0x100u; const u32 v = (u16)D(5); const u32 r = (u16)(v - b); C = v < b; }   /* 3A6C: 0c450100 */
    { cpu->cycles -= 18; PC = !C ? 0x3C5E : 0x3A74; }   /* 3A70: 640001ec */
    return 0x3A70;
}
static u32 run_3A74(void)
{
    { const u32 b = (u16)D(5); const u32 r = (u16)D(6) * b; D(6) = r; }   /* 3A74: ccc5 */
    { const u32 v = (u16)D(6); const u32 r = v >> 8, c = v >> 7 & 1; D(6) = (D(6) & 0xFFFF0000u) | (r); }   /* 3A76: e04e */
    { const u32 v = (u16)D(6); const u32 to = A(4) + 54; PUT16(to, v); }   /* 3A78: 39460036 */
    { const u32 a = A(6) + 16 + (u32)(s32)(s16)D(1); const u32 v = GET16(a); D(5) = (D(5) & 0xFFFF0000u) | (v); }   /* 3A7C: 3a361010 */
    { const u32 b = (u16)D(5); const u32 r = (u16)D(6) * b; D(6) = r; }   /* 3A80: ccc5 */
    { const u32 v = (u16)D(6); const u32 r = v >> 6, c = v >> 5 & 1; D(6) = (D(6) & 0xFFFF0000u) | (r); }   /* 3A82: ec4e */
    { const u32 v = (u16)D(6); const u32 to = A(6) + 26 + (u32)(s32)(s16)D(1); PUT16(to, v); }   /* 3A84: 3d86101a */
    { const u32 a = A(6) + 28 + (u32)(s32)(s16)D(1); const u32 v = GET32(a); A(1) = (u32)(s32)(s32)v; }   /* 3A88: 2276101c */
    { const u32 a = A(1) + 72; const u32 v = GET16(a); D(5) = (D(5) & 0xFFFF0000u) | (v); }   /* 3A8C: 3a290048 */
    { const u32 b = 0x80u; const u32 v = (u16)D(5); const u32 r = v ^ b; Z = r == 0; D(5) = (D(5) & 0xFFFF0000u) | (r); }   /* 3A90: 0a450080 */
    { cpu->cycles -= 224; PC = !(!Z) ? 0x3AA8 : 0x3A96; }   /* 3A94: 6712 */
    return 0x3A94;
}
static u32 run_3A96(void)
{
    { const u32 v = (u16)(s16)(s8)D(5); D(5) = (D(5) & 0xFFFF0000u) | (v); }   /* 3A96: 4885 */
    { const u32 b = (u16)D(5), v = (u16)D(6); const u32 r = (u16)(v + b); N = r >> 15 & 1; D(6) = (D(6) & 0xFFFF0000u) | (r); }   /* 3A98: dc45 */
    { cpu->cycles -= 14; PC = !(!N) ? 0x3AA4 : 0x3A9C; }   /* 3A9A: 6b08 */
    return 0x3A9A;
}
static u32 run_3A9C(void)
{
    { const u32 b = 0x100u; const u32 v = (u16)D(6); const u32 r = (u16)(v - b); C = v < b; }   /* 3A9C: 0c460100 */
    { cpu->cycles -= 14; PC = !C ? 0x3AA4 : 0x3AA2; }   /* 3AA0: 6402 */
    return 0x3AA0;
}
static u32 run_3AA2(void)
{
    { cpu->cycles -= 6; PC = 0x3AA8; }   /* 3AA2: 6004 */
    return 0x3AA2;
}
static u32 run_3AA4(void)
{
    { const u32 v = (u16)D(6); N = v >> 15 & 1; }   /* 3AA4: 4a46 */
    { const u32 v = !N ? 0xFF : 0; D(6) = (D(6) & 0xFFFFFF00u) | (v); cpu->cycles -= 8; PC = 0x3AA8; }   /* 3AA6: 5ac6 */
    return 0x3AA6;
}
static u32 run_3AA8(void)
{
    { const u32 v = (u8)D(6); const u32 r = (u8)~v; D(6) = (D(6) & 0xFFFFFF00u) | (r); cpu->cycles -= 4; PC = 0x3AAA; }   /* 3AA8: 4606 */
    return 0x3AA8;
}
static u32 run_3AAA(void)
{
    { const u32 a = A(5) + 13; const u32 b = GET8(a), v = (u8)D(6); const u32 r = (u8)(v - b); Z = r == 0; }   /* 3AAA: bc2d000d */
    { cpu->cycles -= 18; PC = !(!Z) ? 0x3AB4 : 0x3AB0; }   /* 3AAE: 6704 */
    return 0x3AAE;
}
static u32 run_3AB0(void)
{
    { const u32 v = (u8)D(6); const u32 to = A(5) + 13; PUT8(to, v); cpu->cycles -= 12; PC = 0x3AB4; }   /* 3AB0: 1b46000d */
    return 0x3AB0;
}
static u32 run_3AB4(void)
{
    { const u32 a = A(4) + 0; const u32 v = GET8(a), b = 1u << 5; PUT8(a, v & ~b); }   /* 3AB4: 08ac00050000 */
    { const u32 a = A(2) + 2; const u32 v = GET8(a), b = 1u << 6; Z = !(v & b); }   /* 3ABA: 082a00060002 */
    { cpu->cycles -= 42; PC = !(!Z) ? 0x3AC6 : 0x3AC2; }   /* 3AC0: 6704 */
    return 0x3AC0;
}
static u32 run_3AC2(void)
{
    { A(7) -= 4; PUT32(A(7), 0x3AC6u); cpu->cycles -= 18; PC = 0x3B6E; }   /* 3AC2: 610000aa */
    return 0x3AC2;
}
static u32 run_3AC6(void)
{
    { D(5) = 0x0u; }   /* 3AC6: 7a00 */
    { const u32 a = A(4) + 0; const u32 v = GET8(a), b = 1u << 6; PUT8(a, v & ~b); }   /* 3AC8: 08ac00060000 */
    { const u32 a = A(2) + 2; const u32 v = GET8(a), b = 1u << 7; Z = !(v & b); }   /* 3ACE: 082a00070002 */
    { cpu->cycles -= 46; PC = !(!Z) ? 0x3ADA : 0x3AD6; }   /* 3AD4: 6704 */
    return 0x3AD4;
}
static u32 run_3AD6(void)
{
    { A(7) -= 4; PUT32(A(7), 0x3ADAu); cpu->cycles -= 18; PC = 0x3BF4; }   /* 3AD6: 6100011c */
    return 0x3AD6;
}
static u32 run_3ADA(void)
{
    { D(0) = 0x0u; }   /* 3ADA: 7000 */
    { const u32 a = A(4) + 2; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 3ADC: 102c0002 */
    { const u32 v = (u16)D(0); const u32 r = (u16)(v << 5), c = v >> 11 & 1; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 3AE0: eb48 */
    { const u32 a = A(4) + 6; const u32 b = GET16(a), v = (u16)D(0); const u32 r = v | b; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 3AE2: 806c0006 */
    { const u32 a = A(6) + 8 + (u32)(s32)(s16)D(0); const u32 b = GET16(a), v = (u16)D(5); const u32 r = (u16)(v + b); N = r >> 15 & 1; V = ((v ^ r) & (b ^ r)) >> 15 & 1; C = r < v; X = r < v; D(5) = (D(5) & 0xFFFF0000u) | (r); }   /* 3AE6: da760008 */
    { A(7) -= 4; PUT32(A(7), 0x3AEEu); cpu->cycles -= 76; PC = 0x3AF6; }   /* 3AEA: 6100000a */
    return 0x3AEA;
}
static u32 run_3AEE(void)
{
    { const u32 a = A(5) + 18; const u32 v = GET8(a), b = 1u << 7; Z = !(v & b); PUT8(a, v & ~b); }   /* 3AEE: 08ad00070012 */
    { cpu->cycles -= 32; PC = GET32(A(7)); A(7) += 4; }   /* 3AF4: 4e75 */
    return 0x3AF4;
}
static u32 run_3AF6(void)
{
    { D(6) = 0x0u; }   /* 3AF6: 7c00 */
    { D(2) = 0x0u; }   /* 3AF8: 7400 */
    { const u32 a = A(2) + 26; const u32 v = GET8(a); D(6) = (D(6) & 0xFFFFFF00u) | (v); }   /* 3AFA: 1c2a001a */
    { const u32 v = (u16)(s16)(s8)D(6); D(6) = (D(6) & 0xFFFF0000u) | (v); }   /* 3AFE: 4886 */
    { const u32 b = (u16)D(6), v = (u16)D(5); const u32 r = (u16)(v + b); D(5) = (D(5) & 0xFFFF0000u) | (r); }   /* 3B00: da46 */
    { const u32 v = (u16)D(5); D(6) = (D(6) & 0xFFFF0000u) | (v); }   /* 3B02: 3c05 */
    { const u32 v = (u16)D(6); const u32 r = v >> 8, c = v >> 7 & 1; D(6) = (D(6) & 0xFFFF0000u) | (r); }   /* 3B04: e04e */
    { const u32 a = A(4) + 3; const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 3B06: 142c0003 */
    { const u32 b = (u16)D(2), v = (u16)D(6); const u32 r = (u16)(v + b); D(6) = (D(6) & 0xFFFF0000u) | (r); }   /* 3B0A: dc42 */
    { const u32 b = 0x60u; const u32 v = (u16)D(6); const u32 r = (u16)(v + b); D(6) = (D(6) & 0xFFFF0000u) | (r); }   /* 3B0C: 06460060 */
    { const u32 a = A(2) + 25; const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 3B10: 142a0019 */
    { const u32 b = 0x7Fu; const u32 v = (u16)D(2); const u32 r = v & b; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 3B14: 0242007f */
    { const u32 b = (u16)D(2), v = (u16)D(6); const u32 r = (u16)(v - b); D(6) = (D(6) & 0xFFFF0000u) | (r); }   /* 3B18: 9c42 */
    { const u32 b = 0xFFu; const u32 v = (u16)D(6); const u32 r = v & b; D(6) = (D(6) & 0xFFFF0000u) | (r); }   /* 3B1A: 024600ff */
    { A(2) = 0x40A4u; }   /* 3B1E: 45fa0584 */
    { const u32 a = A(2) + 0 + (u32)(s32)(s16)D(6); const u32 v = GET8(a); D(6) = (D(6) & 0xFFFFFF00u) | (v); }   /* 3B22: 1c326000 */
    { const u32 v = (u16)D(6); const u32 r = (u16)(v << 7), c = v >> 9 & 1; D(6) = (D(6) & 0xFFFF0000u) | (r); }   /* 3B26: ef4e */
    { const u32 v = (u16)D(6); D(2) = (D(2) & 0xFFFF0000u) | (v); }   /* 3B28: 3406 */
    { const u32 b = 0x7800u; const u32 v = (u16)D(6); const u32 r = v & b; D(6) = (D(6) & 0xFFFF0000u) | (r); }   /* 3B2A: 02467800 */
    { const u32 b = (u16)D(2), v = (u16)D(2); const u32 r = (u16)(v + b); D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 3B2E: d442 */
    { const u32 v = (u8)D(5); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 3B30: 1405 */
    { const u32 b = 0xFFEu; const u32 v = (u16)D(2); const u32 r = v & b; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 3B32: 02420ffe */
    { const u32 v = (u16)D(2); const u32 r = v >> 1, c = v >> 0 & 1; X = c; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 3B36: e24a */
    { A(2) = 0x4164u; cpu->cycles -= 196; PC = 0x3B3C; }   /* 3B38: 45fa062a */
    return 0x3B38;
}
static u32 run_3B3C(void)
{
    { D(5) = 0x0u; }   /* 3B3C: 7a00 */
    { const u32 a = A(2) + 0 + (u32)(s32)(s16)D(2); const u32 v = GET8(a); D(5) = (D(5) & 0xFFFFFF00u) | (v); }   /* 3B3E: 1a322000 */
    { const u32 b = 0x1EFu; const u32 v = (u16)D(2); const u32 r = (u16)(v - b); C = v < b; }   /* 3B42: 0c4201ef */
    { cpu->cycles -= 32; PC = !(!C) ? 0x3B60 : 0x3B48; }   /* 3B46: 6518 */
    return 0x3B46;
}
static u32 run_3B48(void)
{
    { const u32 b = 0x383u; const u32 v = (u16)D(2); const u32 r = (u16)(v - b); C = v < b; }   /* 3B48: 0c420383 */
    { cpu->cycles -= 14; PC = !(!C) ? 0x3B5C : 0x3B4E; }   /* 3B4C: 650e */
    return 0x3B4C;
}
static u32 run_3B4E(void)
{
    { const u32 b = 0x4D9u; const u32 v = (u16)D(2); const u32 r = (u16)(v - b); C = v < b; }   /* 3B4E: 0c4204d9 */
    { cpu->cycles -= 14; PC = !(!C) ? 0x3B58 : 0x3B54; }   /* 3B52: 6504 */
    return 0x3B52;
}
static u32 run_3B54(void)
{
    { const u32 b = 0x100u; const u32 v = (u16)D(5); const u32 r = (u16)(v + b); D(5) = (D(5) & 0xFFFF0000u) | (r); cpu->cycles -= 8; PC = 0x3B58; }   /* 3B54: 06450100 */
    return 0x3B54;
}
static u32 run_3B58(void)
{
    { const u32 b = 0x100u; const u32 v = (u16)D(5); const u32 r = (u16)(v + b); D(5) = (D(5) & 0xFFFF0000u) | (r); cpu->cycles -= 8; PC = 0x3B5C; }   /* 3B58: 06450100 */
    return 0x3B58;
}
static u32 run_3B5C(void)
{
    { const u32 b = 0x100u; const u32 v = (u16)D(5); const u32 r = (u16)(v + b); X = r < v; D(5) = (D(5) & 0xFFFF0000u) | (r); cpu->cycles -= 8; PC = 0x3B60; }   /* 3B5C: 06450100 */
    return 0x3B5C;
}
static u32 run_3B60(void)
{
    { const u32 b = (u16)D(5), v = (u16)D(6); const u32 r = v | b; D(6) = (D(6) & 0xFFFF0000u) | (r); }   /* 3B60: 8c45 */
    { const u32 a = A(5) + 16; const u32 b = GET16(a), v = (u16)D(6); const u32 r = (u16)(v - b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ b) & (v ^ r)) >> 15 & 1; C = v < b; }   /* 3B62: bc6d0010 */
    { cpu->cycles -= 22; PC = !(!Z) ? 0x3B6C : 0x3B68; }   /* 3B66: 6704 */
    return 0x3B66;
}
static u32 run_3B68(void)
{
    { const u32 v = (u16)D(6); const u32 to = A(5) + 16; PUT16(to, v); N = v >> 15 & 1; Z = v == 0; V = 0; C = 0; cpu->cycles -= 12; PC = 0x3B6C; }   /* 3B68: 3b460010 */
    return 0x3B68;
}
static u32 run_3B6C(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 3B6C: 4e75 */
    return 0x3B6C;
}
static u32 run_3B6E(void)
{
    { A(0) = 0x47A8u; }   /* 3B6E: 41fa0c38 */
    { D(6) = 0x0u; }   /* 3B72: 7c00 */
    { const u32 v = D(6); const u32 to = A(4) + 12; PUT32(to, v); }   /* 3B74: 2946000c */
    { const u32 v = GET32(0x3C8Au); A(1) = (u32)(s32)(s32)v; }   /* 3B78: 227900003c8a */
    { const u32 a = A(1) + 6; const u32 v = GET16(a); D(6) = (D(6) & 0xFFFF0000u) | (v); }   /* 3B7E: 3c290006 */
    { const u32 b = (u32)(s32)(s32)D(6); A(1) += b; }   /* 3B82: d3c6 */
    { D(2) = 0x0u; }   /* 3B84: 7400 */
    { const u32 a = A(2) + 31; const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 3B86: 142a001f */
    { const u32 b = (u16)D(2), v = (u16)D(2); const u32 r = (u16)(v + b); D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 3B8A: d442 */
    { const u32 b = (u16)D(2), v = (u16)D(2); const u32 r = (u16)(v + b); D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 3B8C: d442 */
    { const u32 b = (u32)(s32)(s16)(u16)D(2); A(1) += b; }   /* 3B8E: d2c2 */
    { D(0) = 0x0u; }   /* 3B90: 7000 */
    { const u32 a = A(1); A(1) += 1; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 3B92: 1019 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 3B94: d040 */
    { const u32 a = A(0) + 0 + (u32)(s32)(s16)D(0); const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 3B96: 30300000 */
    { const u32 v = (u16)D(0); const u32 r = v >> 2, c = v >> 1 & 1; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 3B9A: e448 */
    { const u32 v = (u16)D(0); const u32 to = A(4) + 24; PUT16(to, v); }   /* 3B9C: 39400018 */
    { D(0) = 0x0u; }   /* 3BA0: 7000 */
    { const u32 a = A(1); A(1) += 1; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 3BA2: 1019 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 3BA4: d040 */
    { const u32 a = A(0) + 0 + (u32)(s32)(s16)D(0); const u32 v = GET16(a); D(6) = (D(6) & 0xFFFF0000u) | (v); }   /* 3BA6: 3c300000 */
    { const u32 v = D(6) << 16 | D(6) >> 16; D(6) = v; }   /* 3BAA: 4846 */
    { D(6) = (D(6) & 0xFFFF0000u) | (0); }   /* 3BAC: 4246 */
    { const u32 v = D(6); const u32 r = v >> 8, c = v >> 7 & 1; D(6) = r; cpu->cycles -= 212; PC = 0x3BB0; }   /* 3BAE: e08e */
    return 0x3BAE;
}
static u32 run_3BB0(void)
{
    { const u32 v = D(6); const u32 to = A(4) + 16; PUT32(to, v); }   /* 3BB0: 29460010 */
    { D(0) = 0x0u; }   /* 3BB4: 7000 */
    { const u32 a = A(1); A(1) += 1; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 3BB6: 1019 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 3BB8: d040 */
    { const u32 a = A(0) + 0 + (u32)(s32)(s16)D(0); const u32 v = GET16(a); D(2) = (D(2) & 0xFFFF0000u) | (v); }   /* 3BBA: 34300000 */
    { const u32 v = (u16)D(2); const u32 r = v >> 4, c = v >> 3 & 1; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 3BBE: e84a */
    { const u32 v = (u16)D(2); const u32 to = A(4) + 26; PUT16(to, v); }   /* 3BC0: 3942001a */
    { D(0) = 0x0u; }   /* 3BC4: 7000 */
    { const u32 a = A(1); const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 3BC6: 1011 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 3BC8: d040 */
    { const u32 a = A(0) + 0 + (u32)(s32)(s16)D(0); const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 3BCA: 30300000 */
    { const u32 v = (u16)D(0); const u32 r = v >> 6, c = v >> 5 & 1; Z = r == 0; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 3BCE: ec48 */
    { cpu->cycles -= 130; PC = !Z ? 0x3BDA : 0x3BD4; }   /* 3BD0: 66000008 */
    return 0x3BD0;
}
static u32 run_3BD4(void)
{
    { const u32 v = (u16)D(2); const u32 r = v >> 1, c = v >> 0 & 1; X = c; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 3BD4: e24a */
    { cpu->cycles -= 18; PC = 0x3BDE; }   /* 3BD6: 60000006 */
    return 0x3BD6;
}
static u32 run_3BDA(void)
{
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 3BDA: d040 */
    { const u32 v = (u16)D(0), b = 1; const u32 r = (u16)(v - b); X = v < b; D(0) = (D(0) & 0xFFFF0000u) | (r); cpu->cycles -= 8; PC = 0x3BDE; }   /* 3BDC: 5340 */
    return 0x3BDC;
}
static u32 run_3BDE(void)
{
    { const u32 v = (u16)D(2); const u32 to = A(4) + 28; PUT16(to, v); }   /* 3BDE: 3942001c */
    { const u32 v = (u16)D(0); const u32 to = A(4) + 30; PUT16(to, v); }   /* 3BE2: 3940001e */
    { const u32 a = A(4) + 16; const u32 v = GET32(a); const u32 to = A(4) + 20; PUT32(to, v); N = v >> 31 & 1; V = 0; C = 0; }   /* 3BE6: 296c00100014 */
    { const u32 a = A(4) + 0; const u32 v = GET8(a), b = 1u << 5; Z = !(v & b); PUT8(a, v | b); }   /* 3BEC: 08ec00050000 */
    { cpu->cycles -= 84; PC = GET32(A(7)); A(7) += 4; }   /* 3BF2: 4e75 */
    return 0x3BF2;
}
static u32 run_3BF4(void)
{
    { const u32 v = 0x1u; const u32 to = A(4) + 46; PUT8(to, v); }   /* 3BF4: 197c0001002e */
    { D(6) = 0x0u; }   /* 3BFA: 7c00 */
    { const u32 v = GET32(0x3C8Au); A(1) = (u32)(s32)(s32)v; }   /* 3BFC: 227900003c8a */
    { const u32 a = A(1) + 4; const u32 v = GET16(a); D(6) = (D(6) & 0xFFFF0000u) | (v); }   /* 3C02: 3c290004 */
    { const u32 b = (u32)(s32)(s32)D(6); A(1) += b; }   /* 3C06: d3c6 */
    { D(2) = 0x0u; }   /* 3C08: 7400 */
    { const u32 a = A(2) + 30; const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 3C0A: 142a001e */
    { const u32 b = (u16)D(2), v = (u16)D(2); const u32 r = (u16)(v + b); D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 3C0E: d442 */
    { const u32 b = (u32)(s32)(s16)(u16)D(2); A(1) += b; }   /* 3C10: d2c2 */
    { const u32 b = (u16)D(2), v = (u16)D(2); const u32 r = (u16)(v + b); D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 3C12: d442 */
    { const u32 b = (u16)D(2), v = (u16)D(2); const u32 r = (u16)(v + b); D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 3C14: d442 */
    { const u32 b = (u32)(s32)(s16)(u16)D(2); A(1) += b; }   /* 3C16: d2c2 */
    { const u32 v = A(1); const u32 to = A(4) + 48; PUT32(to, v); }   /* 3C18: 29490030 */
    { D(0) = 0x0u; }   /* 3C1C: 7000 */
    { const u32 a = A(1); A(1) += 1; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 3C1E: 1019 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 3C20: d040 */
    { A(0) = 0x47A8u; }   /* 3C22: 41fa0b84 */
    { const u32 a = A(0) + 0 + (u32)(s32)(s16)D(0); const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 3C26: 30300000 */
    { const u32 v = (u16)D(0); const u32 r = v >> 2, c = v >> 1 & 1; X = c; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 3C2A: e448 */
    { const u32 v = (u16)D(0); const u32 to = A(4) + 44; PUT16(to, v); }   /* 3C2C: 3940002c */
    { D(0) = 0x0u; }   /* 3C30: 7000 */
    { const u32 v = D(0); const u32 to = A(4) + 40; PUT32(to, v); }   /* 3C32: 29400028 */
    { const u32 v = D(0); const u32 to = A(4) + 36; PUT32(to, v); }   /* 3C36: 29400024 */
    { const u32 v = D(0); const u32 to = A(4) + 32; PUT32(to, v); cpu->cycles -= 232; PC = 0x3C3E; }   /* 3C3A: 29400020 */
    return 0x3C3A;
}
static u32 run_3C3E(void)
{
    { const u32 a = A(1); A(1) += 1; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 3C3E: 1019 */
    { A(7) -= 4; PUT32(A(7), 0x3C44u); cpu->cycles -= 26; PC = 0x49A8; }   /* 3C40: 61000d66 */
    return 0x3C40;
}
static u32 run_3C44(void)
{
    { const u32 v = (u16)D(0); D(5) = (D(5) & 0xFFFF0000u) | (v); N = v >> 15 & 1; V = 0; C = 0; }   /* 3C44: 3a00 */
    { const u32 a = A(4) + 0; const u32 v = GET8(a), b = 1u << 6; Z = !(v & b); PUT8(a, v | b); }   /* 3C46: 08ec00060000 */
    { cpu->cycles -= 36; PC = GET32(A(7)); A(7) += 4; }   /* 3C4C: 4e75 */
    return 0x3C4C;
}
static u32 run_3C4E(void)
{
    { const u32 v = GET8(0x417u), b = 1u << 5; Z = !(v & b); PUT8(0x417u, v | b); }   /* 3C4E: 08f800050417 */
    { cpu->cycles -= 32; PC = GET32(A(7)); A(7) += 4; }   /* 3C54: 4e75 */
    return 0x3C54;
}
static u32 run_3C56(void)
{
    { const u32 v = GET8(0x417u), b = 1u << 6; Z = !(v & b); PUT8(0x417u, v | b); }   /* 3C56: 08f800060417 */
    { cpu->cycles -= 32; PC = GET32(A(7)); A(7) += 4; }   /* 3C5C: 4e75 */
    return 0x3C5C;
}
static u32 run_3C5E(void)
{
    { const u32 v = 0x88u; D(0) = (D(0) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 3C5E: 103c0088 */
    { A(7) -= 4; PUT32(A(7), 0x3C66u); cpu->cycles -= 26; PC = 0x5646; }   /* 3C62: 610019e2 */
    return 0x3C62;
}
static u32 run_3C66(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 3C66: 4e75 */
    return 0x3C66;
}
static u32 run_3C68(void)
{
    { const u32 v = GET8(0x421u), b = 1u << 0; Z = !(v & b); PUT8(0x421u, v | b); }   /* 3C68: 08f800000421 */
    { cpu->cycles -= 32; PC = GET32(A(7)); A(7) += 4; }   /* 3C6E: 4e75 */
    return 0x3C6E;
}
static u32 run_3C70(void)
{
    { const u32 v = GET8(0x421u), b = 1u << 1; Z = !(v & b); PUT8(0x421u, v | b); }   /* 3C70: 08f800010421 */
    { cpu->cycles -= 32; PC = GET32(A(7)); A(7) += 4; }   /* 3C76: 4e75 */
    return 0x3C76;
}
static u32 run_3C78(void)
{
    { const u32 v = D(0); const u32 to = A(7) -= 4; PUT32(to, v); }   /* 3C78: 2f00 */
    { const u32 v = 0x8Au; D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 3C7A: 103c008a */
    { A(7) -= 4; PUT32(A(7), 0x3C82u); cpu->cycles -= 38; PC = 0x5646; }   /* 3C7E: 610019c6 */
    return 0x3C7E;
}
static u32 run_3C82(void)
{
    { const u32 a = A(7); A(7) += 4; const u32 v = GET32(a); D(0) = v; N = v >> 31 & 1; Z = v == 0; V = 0; C = 0; }   /* 3C82: 201f */
    { cpu->cycles -= 24; PC = GET32(A(7)); A(7) += 4; }   /* 3C84: 4e75 */
    return 0x3C84;
}
static u32 run_3CAC(void)
{
    { const u32 v = (u8)D(1); PUT8(0x3C86u, v); }   /* 3CAC: 13c100003c86 */
    { const u32 v = (u8)D(2); PUT8(0x3C87u, v); }   /* 3CB2: 13c200003c87 */
    { const u32 a = A(6) + 4096; A(4) = a; }   /* 3CB8: 49ee1000 */
    { u32 a = A(7); a -= 4; PUT32(a, A(5)); a -= 4; PUT32(a, A(4)); A(7) = a; }   /* 3CBC: 48e7000c */
    { D(0) = 0x0u; }   /* 3CC0: 7000 */
    { const u32 v = (u16)D(0); const u32 to = A(7) -= 2; PUT16(to, v); }   /* 3CC2: 3f00 */
    { D(7) = 0x1Fu; }   /* 3CC4: 7e1f */
    { D(4) = 0x0u; cpu->cycles -= 84; PC = 0x3CC8; }   /* 3CC6: 7800 */
    return 0x3CC6;
}
static u32 run_3CC8(void)
{
    { const u32 a = A(4) + 59; const u32 v = GET8(a), b = 1u << 3; Z = !(v & b); }   /* 3CC8: 082c0003003b */
    { cpu->cycles -= 22; PC = !(!Z) ? 0x3D30 : 0x3CD0; }   /* 3CCE: 6760 */
    return 0x3CCE;
}
static u32 run_3CD0(void)
{
    { const u32 a = A(4) + 6; const u32 v = GET16(a); D(6) = (D(6) & 0xFFFF0000u) | (v); }   /* 3CD0: 3c2c0006 */
    { const u32 a = A(6) + 6144; const u32 b = GET16(a), v = (u16)D(6); const u32 r = (u16)(v - b); Z = r == 0; }   /* 3CD4: bc6e1800 */
    { cpu->cycles -= 34; PC = !Z ? 0x3D30 : 0x3CDC; }   /* 3CD8: 66000056 */
    return 0x3CD8;
}
static u32 run_3CDC(void)
{
    { const u32 v = GET8(0x3C86u); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 3CDC: 103900003c86 */
    { const u32 a = A(4) + 2; const u32 b = GET8(a), v = (u8)D(0); const u32 r = (u8)(v - b); Z = r == 0; }   /* 3CE2: b02c0002 */
    { cpu->cycles -= 38; PC = !Z ? 0x3D30 : 0x3CEA; }   /* 3CE6: 66000048 */
    return 0x3CE6;
}
static u32 run_3CEA(void)
{
    { const u32 v = GET8(0x3C87u); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 3CEA: 103900003c87 */
    { const u32 a = A(4) + 3; const u32 b = GET8(a), v = (u8)D(0); const u32 r = (u8)(v - b); Z = r == 0; }   /* 3CF0: b02c0003 */
    { cpu->cycles -= 38; PC = !Z ? 0x3D30 : 0x3CF8; }   /* 3CF4: 6600003a */
    return 0x3CF4;
}
static u32 run_3CF8(void)
{
    { const u32 a = A(4) + 52; const u32 v = GET8(a); D(6) = (D(6) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; }   /* 3CF8: 1c2c0034 */
    { cpu->cycles -= 22; PC = !(!N) ? 0x3D30 : 0x3D00; }   /* 3CFC: 6b000032 */
    return 0x3CFC;
}
static u32 run_3D00(void)
{
    { const u32 a = A(6) + 6154; const u32 v = GET16(a); D(6) = (D(6) & 0xFFFF0000u) | (v); }   /* 3D00: 3c2e180a */
    { const u32 a = A(6) + 3 + (u32)(s32)(s16)D(6); const u32 v = GET8(a), b = 1u << 6; Z = !(v & b); }   /* 3D04: 083600066003 */
    { cpu->cycles -= 40; PC = !Z ? 0x3D26 : 0x3D0E; }   /* 3D0A: 6600001a */
    return 0x3D0A;
}
static u32 run_3D0E(void)
{
    { const u32 a = A(4) + 0; const u32 v = GET8(a), b = 1u << 6; Z = !(v & b); }   /* 3D0E: 082c00060000 */
    { cpu->cycles -= 22; PC = !(!Z) ? 0x3D1A : 0x3D16; }   /* 3D14: 6704 */
    return 0x3D14;
}
static u32 run_3D16(void)
{
    { A(7) -= 4; PUT32(A(7), 0x3D1Au); cpu->cycles -= 18; PC = 0x3DC0; }   /* 3D16: 610000a8 */
    return 0x3D16;
}
static u32 run_3D1A(void)
{
    { const u32 a = A(5); const u32 v = GET8(a); D(5) = (D(5) & 0xFFFFFF00u) | (v); }   /* 3D1A: 1a15 */
    { const u32 b = 0x7u; const u32 v = (u8)D(5); const u32 r = v & b; D(5) = (D(5) & 0xFFFFFF00u) | (r); }   /* 3D1C: 02050007 */
    { const u32 b = 0x10u; const u32 v = (u8)D(5); const u32 r = v | b; D(5) = (D(5) & 0xFFFFFF00u) | (r); }   /* 3D20: 00050010 */
    { const u32 v = (u8)D(5); const u32 to = A(5); PUT8(to, v); cpu->cycles -= 32; PC = 0x3D26; }   /* 3D24: 1a85 */
    return 0x3D24;
}
static u32 run_3D26(void)
{
    { const u32 a = A(4) + 59; const u32 v = GET8(a), b = 1u << 3; PUT8(a, v & ~b); }   /* 3D26: 08ac0003003b */
    { const u32 v = (u16)D(4); const u32 to = A(7) + 2; PUT16(to, v); cpu->cycles -= 32; PC = 0x3D30; }   /* 3D2C: 3f440002 */
    return 0x3D2C;
}
static u32 run_3D30(void)
{
    { const u32 b = 0x40u; const u32 v = (u16)D(4); const u32 r = (u16)(v + b); X = r < v; D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 3D30: 06440040 */
    { const u32 b = (u32)(s32)(s16)0x40u; A(4) += b; }   /* 3D34: d8fc0040 */
    { const u32 b = (u32)(s32)(s16)0x20u; A(5) += b; }   /* 3D38: dafc0020 */
    { cpu->cycles -= 42; PC = 0x3D40; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x3CC8; } }   /* 3D3C: 51cfff8a */
    return 0x3D3C;
}
static u32 run_3D40(void)
{
    { const u32 a = A(7); A(7) += 2; const u32 v = GET16(a); D(4) = (D(4) & 0xFFFF0000u) | (v); N = v >> 15 & 1; Z = v == 0; V = 0; C = 0; }   /* 3D40: 381f */
    { cpu->cycles -= 18; PC = !(!Z) ? 0x3DBA : 0x3D46; }   /* 3D42: 67000076 */
    return 0x3D42;
}
static u32 run_3D46(void)
{
    { const u32 v = GET8(0x3C86u); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 3D46: 123900003c86 */
    { const u32 a = A(6) + 7680; A(2) = a; }   /* 3D4C: 45ee1e00 */
    { D(6) = (D(6) & 0xFFFF0000u) | (0); }   /* 3D50: 4246 */
    { const u32 a = A(6) + 6192; const u32 v = GET8(a); D(6) = (D(6) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 3D52: 1c2e1830 */
    { cpu->cycles -= 46; PC = !(!Z) ? 0x3DBA : 0x3D58; }   /* 3D56: 6762 */
    return 0x3D56;
}
static u32 run_3D58(void)
{
    { const u32 a = A(6) + 6188; const u32 v = GET32(a); A(1) = (u32)(s32)(s32)v; }   /* 3D58: 226e182c */
    { const u32 v = (u16)D(6), b = 1; const u32 r = (u16)(v - b); X = v < b; D(6) = (D(6) & 0xFFFF0000u) | (r); }   /* 3D5C: 5346 */
    { const u32 b = 0x1Fu; const u32 v = (u16)D(6); const u32 r = v & b; D(6) = (D(6) & 0xFFFF0000u) | (r); cpu->cycles -= 28; PC = 0x3D62; }   /* 3D5E: 0246001f */
    return 0x3D5E;
}
static u32 run_3D62(void)
{
    { const u32 a = A(1); const u32 b = GET8(a), v = (u8)D(1); const u32 r = (u8)(v - b); N = r >> 7 & 1; Z = r == 0; V = ((v ^ b) & (v ^ r)) >> 7 & 1; C = v < b; }   /* 3D62: b211 */
    { cpu->cycles -= 14; PC = !Z ? 0x3DAE : 0x3D66; }   /* 3D64: 6648 */
    return 0x3D64;
}
static u32 run_3D66(void)
{
    { const u32 a = A(1) + 1; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 3D66: 10290001 */
    { const u32 b = 0x8u; const u32 v = (u8)D(0); const u32 r = (u8)(v - b); N = r >> 7 & 1; Z = r == 0; V = ((v ^ b) & (v ^ r)) >> 7 & 1; C = v < b; }   /* 3D6A: 0c000008 */
    { cpu->cycles -= 26; PC = !(!Z) ? 0x3DA8 : 0x3D70; }   /* 3D6E: 6738 */
    return 0x3D6E;
}
static u32 run_3D70(void)
{
    { cpu->cycles -= 6; PC = !(!C) ? 0x3DAE : 0x3D72; }   /* 3D70: 653c */
    return 0x3D70;
}
static u32 run_3D72(void)
{
    { const u32 v = 0x6u; const u32 to = A(2) + 6; PUT8(to, v); }   /* 3D72: 157c00060006 */
    { const u32 a = A(2) + 2; const u32 v = GET16(a); D(4) = (D(4) & 0xFFFF0000u) | (v); }   /* 3D78: 382a0002 */
    { const u32 a = A(1) + 15; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 3D7C: 1029000f */
    { const u32 v = (u16)D(0); const u32 r = (u16)(v << 8), c = v >> 8 & 1; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 3D80: e148 */
    { const u32 b = 0x8000u; const u32 v = (u16)D(0); const u32 r = (u16)(v + b); X = r < v; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 3D82: 06408000 */
    { const u32 v = (u16)D(0); const u32 to = A(2) + 14; PUT16(to, v); }   /* 3D86: 3540000e */
    { const u32 b = (u16)D(0), v = (u16)D(4); const u32 r = (u16)(v - b); C = v < b; }   /* 3D8A: b840 */
    { cpu->cycles -= 92; PC = !C ? 0x3D96 : 0x3D8E; }   /* 3D8C: 6408 */
    return 0x3D8C;
}
static u32 run_3D8E(void)
{
    { const u32 a = A(1) + 14; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; }   /* 3D8E: 1029000e */
    { cpu->cycles -= 18; PC = !N ? 0x3D9E : 0x3D94; }   /* 3D92: 6a0a */
    return 0x3D92;
}
static u32 run_3D94(void)
{
    { cpu->cycles -= 6; PC = 0x3D9C; }   /* 3D94: 6006 */
    return 0x3D94;
}
static u32 run_3D96(void)
{
    { const u32 a = A(1) + 14; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; }   /* 3D96: 1029000e */
    { cpu->cycles -= 18; PC = !(!N) ? 0x3D9E : 0x3D9C; }   /* 3D9A: 6b02 */
    return 0x3D9A;
}
static u32 run_3D9C(void)
{
    { const u32 v = (u8)D(0); const u32 none = 0; const u32 r = (u8)(none - v); X = none < v; D(0) = (D(0) & 0xFFFFFF00u) | (r); cpu->cycles -= 4; PC = 0x3D9E; }   /* 3D9C: 4400 */
    return 0x3D9C;
}
static u32 run_3D9E(void)
{
    { A(7) -= 4; PUT32(A(7), 0x3DA2u); cpu->cycles -= 18; PC = 0x476A; }   /* 3D9E: 610009ca */
    return 0x3D9E;
}
static u32 run_3DA2(void)
{
    { const u32 v = (u16)D(0); const u32 to = A(2) + 4; PUT16(to, v); N = v >> 15 & 1; Z = v == 0; V = 0; C = 0; }   /* 3DA2: 35400004 */
    { cpu->cycles -= 18; PC = 0x3DAE; }   /* 3DA6: 6006 */
    return 0x3DA6;
}
static u32 run_3DA8(void)
{
    { const u32 v = 0x0u; const u32 to = A(2) + 4; PUT16(to, v); N = v >> 15 & 1; Z = v == 0; V = 0; C = 0; cpu->cycles -= 16; PC = 0x3DAE; }   /* 3DA8: 357c00000004 */
    return 0x3DA8;
}
static u32 run_3DAE(void)
{
    { const u32 a = A(1) + 24; A(1) = a; }   /* 3DAE: 43e90018 */
    { const u32 a = A(2) + 16; A(2) = a; }   /* 3DB2: 45ea0010 */
    { cpu->cycles -= 26; PC = 0x3DBA; if (!(!(1))) { const u32 n = D(6) - 1 & 0xFFFF; D(6) = (D(6) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x3D62; } }   /* 3DB6: 51ceffaa */
    return 0x3DB6;
}
static u32 run_3DBA(void)
{
    { u32 a = A(7); A(4) = GET32(a); a += 4; A(5) = GET32(a); a += 4; A(7) = a; }   /* 3DBA: 4cdf3000 */
    { cpu->cycles -= 36; PC = GET32(A(7)); A(7) += 4; }   /* 3DBE: 4e75 */
    return 0x3DBE;
}
static u32 run_3DC0(void)
{
    { const u32 v = 0x6u; const u32 to = A(4) + 46; PUT8(to, v); }   /* 3DC0: 197c0006002e */
    { const u32 a = A(4) + 48; const u32 v = GET32(a); A(1) = (u32)(s32)(s32)v; }   /* 3DC6: 226c0030 */
    { A(1) += 8; }   /* 3DCA: 5049 */
    { const u32 a = A(1); A(1) += 1; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); Z = v == 0; }   /* 3DCC: 1019 */
    { cpu->cycles -= 54; PC = !(!Z) ? 0x3E12 : 0x3DD0; }   /* 3DCE: 6742 */
    return 0x3DCE;
}
static u32 run_3DD0(void)
{
    { A(7) -= 4; PUT32(A(7), 0x3DD4u); cpu->cycles -= 18; PC = 0x478A; }   /* 3DD0: 610009b8 */
    return 0x3DD0;
}
static u32 run_3DD4(void)
{
    { D(6) = 0x0u; }   /* 3DD4: 7c00 */
    { const u32 v = (u16)D(0); D(6) = (D(6) & 0xFFFF0000u) | (v); }   /* 3DD6: 3c00 */
    { const u32 v = D(6) << 16 | D(6) >> 16; D(6) = v; }   /* 3DD8: 4846 */
    { const u32 v = D(6); const u32 r = (u32)((s32)v >> 4), c = v >> 3 & 1; D(6) = r; }   /* 3DDA: e886 */
    { const u32 a = A(1); const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 3DDC: 1011 */
    { A(7) -= 4; PUT32(A(7), 0x3DE2u); cpu->cycles -= 52; PC = 0x49A8; }   /* 3DDE: 61000bc8 */
    return 0x3DDE;
}
static u32 run_3DE2(void)
{
    { D(5) = 0x0u; }   /* 3DE2: 7a00 */
    { const u32 v = (u16)D(0); D(5) = (D(5) & 0xFFFF0000u) | (v); }   /* 3DE4: 3a00 */
    { const u32 v = D(5) << 16 | D(5) >> 16; D(5) = v; }   /* 3DE6: 4845 */
    { const u32 v = 0x80000000u; D(0) = v; }   /* 3DE8: 203c80000000 */
    { const u32 v = D(5); const u32 to = A(4) + 40; PUT32(to, v); }   /* 3DEE: 29450028 */
    { const u32 b = D(0), v = D(5); const u32 r = (u32)(v + b); D(5) = r; }   /* 3DF2: da80 */
    { const u32 a = A(4) + 32; const u32 v = GET32(a); D(3) = v; }   /* 3DF4: 262c0020 */
    { const u32 b = D(0), v = D(3); const u32 r = (u32)(v + b); X = r < v; D(3) = r; }   /* 3DF8: d680 */
    { const u32 b = D(3), v = D(5); const u32 r = (u32)(v - b); Z = r == 0; C = v < b; }   /* 3DFA: ba83 */
    { cpu->cycles -= 74; PC = !(!Z) ? 0x3E12 : 0x3DFE; }   /* 3DFC: 6714 */
    return 0x3DFC;
}
static u32 run_3DFE(void)
{
    { cpu->cycles -= 6; PC = !C ? 0x3E06 : 0x3E00; }   /* 3DFE: 6406 */
    return 0x3DFE;
}
static u32 run_3E00(void)
{
    { const u32 v = D(6); D(6) = v; N = v >> 31 & 1; }   /* 3E00: 2c06 */
    { cpu->cycles -= 10; PC = !(!N) ? 0x3E0C : 0x3E04; }   /* 3E02: 6b08 */
    return 0x3E02;
}
static u32 run_3E04(void)
{
    { cpu->cycles -= 6; PC = 0x3E0A; }   /* 3E04: 6004 */
    return 0x3E04;
}
static u32 run_3E06(void)
{
    { const u32 v = D(6); D(6) = v; N = v >> 31 & 1; }   /* 3E06: 2c06 */
    { cpu->cycles -= 10; PC = !N ? 0x3E0C : 0x3E0A; }   /* 3E08: 6a02 */
    return 0x3E08;
}
static u32 run_3E0A(void)
{
    { const u32 v = D(6); const u32 none = 0; const u32 r = (u32)(none - v); X = none < v; D(6) = r; cpu->cycles -= 4; PC = 0x3E0C; }   /* 3E0A: 4486 */
    return 0x3E0A;
}
static u32 run_3E0C(void)
{
    { const u32 v = D(6); const u32 to = A(4) + 36; PUT32(to, v); N = v >> 31 & 1; Z = v == 0; V = 0; C = 0; }   /* 3E0C: 29460024 */
    { cpu->cycles -= 28; PC = GET32(A(7)); A(7) += 4; }   /* 3E10: 4e75 */
    return 0x3E10;
}
static u32 run_3E12(void)
{
    { const u32 a = A(4) + 46; const u32 v = GET8(a), b = 1; const u32 r = (u8)(v + b); N = r >> 7 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 7 & 1; C = r < v; X = r < v; PUT8(a, r); }   /* 3E12: 522c002e */
    { cpu->cycles -= 28; PC = GET32(A(7)); A(7) += 4; }   /* 3E16: 4e75 */
    return 0x3E16;
}
static u32 run_3E18(void)
{
    { u32 a = A(7); a -= 4; PUT32(a, A(1)); a -= 4; PUT32(a, A(0)); a -= 4; PUT32(a, D(7)); a -= 4; PUT32(a, D(6)); a -= 4; PUT32(a, D(5)); a -= 4; PUT32(a, D(4)); a -= 4; PUT32(a, D(3)); a -= 4; PUT32(a, D(2)); a -= 4; PUT32(a, D(1)); a -= 4; PUT32(a, D(0)); A(7) = a; }   /* 3E18: 48e7ffc0 */
    { const u32 v = 0x9900u; A(0) = (u32)(s32)(s32)v; }   /* 3E1C: 207c00009900 */
    { D(7) = 0x6u; }   /* 3E22: 7e06 */
    { D(5) = 0x0u; }   /* 3E24: 7a00 */
    { const u32 v = (u16)D(5); const u32 to = A(6) + 6144; PUT16(to, v); }   /* 3E26: 3d451800 */
    { const u32 v = (u16)D(5); const u32 to = A(6) + 6154; PUT16(to, v); cpu->cycles -= 132; PC = 0x3E2E; }   /* 3E2A: 3d45180a */
    return 0x3E2A;
}
static u32 run_3E2E(void)
{
    { D(1) = 0x0u; }   /* 3E2E: 7200 */
    { const u32 v = (u16)D(1); const u32 to = A(0) + 64; PUT16(to, v); }   /* 3E30: 31410040 */
    { const u32 v = (u16)D(1); const u32 to = A(0) + 66; PUT16(to, v); }   /* 3E34: 31410042 */
    { const u32 v = (u16)D(1); const u32 to = A(0) + 68; PUT16(to, v); }   /* 3E38: 31410044 */
    { const u32 v = (u16)D(1); const u32 to = A(0) + 70; PUT16(to, v); }   /* 3E3C: 31410046 */
    { const u32 v = 0x80u; const u32 to = A(0) + 72; PUT16(to, v); }   /* 3E40: 317c00800048 */
    { const u32 v = (u16)D(1); const u32 to = A(0) + 74; PUT16(to, v); }   /* 3E46: 3141004a */
    { D(6) = 0xFu; }   /* 3E4A: 7c0f */
    { const u32 v = (u16)D(5); D(4) = (D(4) & 0xFFFF0000u) | (v); cpu->cycles -= 88; PC = 0x3E4E; }   /* 3E4C: 3805 */
    return 0x3E4C;
}
static u32 run_3E4E(void)
{
    { D(1) = 0x7Fu; }   /* 3E4E: 727f */
    { const u32 v = (u16)D(1); const u32 to = A(6) + 16 + (u32)(s32)(s16)D(4); PUT16(to, v); }   /* 3E50: 3d814010 */
    { const u32 v = (u16)D(1); const u32 to = A(6) + 18 + (u32)(s32)(s16)D(4); PUT16(to, v); }   /* 3E54: 3d814012 */
    { const u32 v = (u16)D(1); const u32 to = A(6) + 20 + (u32)(s32)(s16)D(4); PUT16(to, v); }   /* 3E58: 3d814014 */
    { const u32 v = (u16)D(1); const u32 to = A(6) + 24 + (u32)(s32)(s16)D(4); PUT16(to, v); }   /* 3E5C: 3d814018 */
    { const u32 v = (u16)D(1); const u32 to = A(6) + 26 + (u32)(s32)(s16)D(4); PUT16(to, v); }   /* 3E60: 3d81401a */
    { const u32 v = (u16)A(0); D(1) = (D(1) & 0xFFFF0000u) | (v); }   /* 3E64: 3208 */
    { const u32 v = D(1); const u32 to = A(6) + 28 + (u32)(s32)(s16)D(4); PUT32(to, v); }   /* 3E66: 2d81401c */
    { const u32 b = 0x20u; const u32 v = (u16)D(4); const u32 r = (u16)(v + b); D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 3E6A: 06440020 */
    { cpu->cycles -= 114; PC = 0x3E72; if (!(!(1))) { const u32 n = D(6) - 1 & 0xFFFF; D(6) = (D(6) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x3E4E; } }   /* 3E6E: 51ceffde */
    return 0x3E6E;
}
static u32 run_3E72(void)
{
    { const u32 b = (u32)(s32)(s16)0x60u; A(0) += b; }   /* 3E72: d0fc0060 */
    { const u32 b = 0x200u; const u32 v = (u16)D(5); const u32 r = (u16)(v + b); X = r < v; D(5) = (D(5) & 0xFFFF0000u) | (r); }   /* 3E76: 06450200 */
    { cpu->cycles -= 30; PC = 0x3E7E; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x3E2E; } }   /* 3E7A: 51cfffb2 */
    return 0x3E7A;
}
static u32 run_3E7E(void)
{
    { A(1) = 0x500u; }   /* 3E7E: 43f80500 */
    { D(0) = 0x1Fu; cpu->cycles -= 12; PC = 0x3E84; }   /* 3E82: 701f */
    return 0x3E82;
}
static u32 run_3E84(void)
{
    { const u32 a = A(1); const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 3E84: 1211 */
    { const u32 b = 0x70u; const u32 v = (u8)D(1); const u32 r = v & b; N = r >> 7 & 1; Z = r == 0; V = 0; C = 0; D(1) = (D(1) & 0xFFFFFF00u) | (r); }   /* 3E86: 02010070 */
    { cpu->cycles -= 22; PC = !(!Z) ? 0x3E9A : 0x3E8C; }   /* 3E8A: 670e */
    return 0x3E8A;
}
static u32 run_3E8C(void)
{
    { A(1) += 8; }   /* 3E8C: 5049 */
    { cpu->cycles -= 18; PC = 0x3E92; if (!(!(1))) { const u32 n = D(0) - 1 & 0xFFFF; D(0) = (D(0) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x3E84; } }   /* 3E8E: 51c8fff4 */
    return 0x3E8E;
}
static u32 run_3E92(void)
{
    { const u32 v = GET8(0x423u), b = 1u << 2; Z = !(v & b); PUT8(0x423u, v | b); }   /* 3E92: 08f800020423 */
    { cpu->cycles -= 26; PC = 0x3EF2; }   /* 3E98: 6058 */
    return 0x3E98;
}
static u32 run_3E9A(void)
{
    { const u32 a = A(1); A(1) += 4; const u32 v = GET32(a); D(2) = v; }   /* 3E9A: 2419 */
    { const u32 b = 0xFFFFFu; const u32 v = D(2); const u32 r = v & b; D(2) = r; }   /* 3E9C: 0282000fffff */
    { D(1) = 0x0u; }   /* 3EA2: 7200 */
    { const u32 v = (u16)D(1); const u32 to = A(0) + 64; PUT16(to, v); }   /* 3EA4: 31410040 */
    { const u32 v = (u16)D(1); const u32 to = A(0) + 66; PUT16(to, v); }   /* 3EA8: 31410042 */
    { const u32 v = (u16)D(1); const u32 to = A(0) + 68; PUT16(to, v); }   /* 3EAC: 31410044 */
    { const u32 v = (u16)D(1); const u32 to = A(0) + 70; PUT16(to, v); }   /* 3EB0: 31410046 */
    { const u32 v = 0x80u; const u32 to = A(0) + 72; PUT16(to, v); }   /* 3EB4: 317c00800048 */
    { const u32 v = (u16)D(1); const u32 to = A(0) + 74; PUT16(to, v); }   /* 3EBA: 3141004a */
    { D(6) = 0xFu; }   /* 3EBE: 7c0f */
    { const u32 v = (u16)D(5); D(4) = (D(4) & 0xFFFF0000u) | (v); cpu->cycles -= 112; PC = 0x3EC2; }   /* 3EC0: 3805 */
    return 0x3EC0;
}
static u32 run_3EC2(void)
{
    { const u32 v = D(2); const u32 to = A(6) + 4 + (u32)(s32)(s16)D(4); PUT32(to, v); }   /* 3EC2: 2d824004 */
    { const u32 a = A(6) + 0 + (u32)(s32)(s16)D(4); (void)GET8(a); const u32 v = !(1) ? 0xFF : 0; PUT8(a, v); }   /* 3EC6: 51f64000 */
    { const u32 a = A(6) + 8 + (u32)(s32)(s16)D(4); (void)GET16(a); PUT16(a, 0); }   /* 3ECA: 42764008 */
    { D(1) = 0x7Fu; }   /* 3ECE: 727f */
    { const u32 v = (u16)D(1); const u32 to = A(6) + 16 + (u32)(s32)(s16)D(4); PUT16(to, v); }   /* 3ED0: 3d814010 */
    { const u32 v = (u16)D(1); const u32 to = A(6) + 18 + (u32)(s32)(s16)D(4); PUT16(to, v); }   /* 3ED4: 3d814012 */
    { const u32 v = (u16)D(1); const u32 to = A(6) + 20 + (u32)(s32)(s16)D(4); PUT16(to, v); }   /* 3ED8: 3d814014 */
    { const u32 v = (u16)D(1); const u32 to = A(6) + 24 + (u32)(s32)(s16)D(4); PUT16(to, v); }   /* 3EDC: 3d814018 */
    { const u32 v = (u16)D(1); const u32 to = A(6) + 26 + (u32)(s32)(s16)D(4); PUT16(to, v); }   /* 3EE0: 3d81401a */
    { const u32 v = (u16)A(0); D(1) = (D(1) & 0xFFFF0000u) | (v); }   /* 3EE4: 3208 */
    { const u32 v = D(1); const u32 to = A(6) + 28 + (u32)(s32)(s16)D(4); PUT32(to, v); }   /* 3EE6: 2d81401c */
    { const u32 b = 0x20u; const u32 v = (u16)D(4); const u32 r = (u16)(v + b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 15 & 1; C = r < v; X = r < v; D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 3EEA: 06440020 */
    { cpu->cycles -= 168; PC = 0x3EF2; if (!(!(1))) { const u32 n = D(6) - 1 & 0xFFFF; D(6) = (D(6) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x3EC2; } }   /* 3EEE: 51ceffd2 */
    return 0x3EEE;
}
static u32 run_3EF2(void)
{
    { u32 a = A(7); D(0) = GET32(a); a += 4; D(1) = GET32(a); a += 4; D(2) = GET32(a); a += 4; D(3) = GET32(a); a += 4; D(4) = GET32(a); a += 4; D(5) = GET32(a); a += 4; D(6) = GET32(a); a += 4; D(7) = GET32(a); a += 4; A(0) = GET32(a); a += 4; A(1) = GET32(a); a += 4; A(7) = a; }   /* 3EF2: 4cdf03ff */
    { cpu->cycles -= 100; PC = GET32(A(7)); A(7) += 4; }   /* 3EF6: 4e75 */
    return 0x3EF6;
}
static u32 run_3EF8(void)
{
    { const u32 v = 0x2u; const u32 to = A(5) + 1024; PUT8(to, v); }   /* 3EF8: 1b7c00020400 */
    { const u32 a = A(5) + 1029; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 3EFE: 102d0405 */
    { const u32 a = A(5) + 1029; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 3F02: 102d0405 */
    { const u32 a = A(5) + 1029; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 3F06: 102d0405 */
    { const u32 a = A(5) + 1029; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 3F0A: 102d0405 */
    { A(7) -= 4; PUT32(A(7), 0x3F12u); cpu->cycles -= 80; PC = 0x3FFCu; }   /* 3F0E: 4eba00ec */
    return 0x3F0E;
}
static u32 run_3F12(void)
{
    { A(7) -= 4; PUT32(A(7), 0x3F16u); cpu->cycles -= 16; PC = 0x4006u; }   /* 3F12: 4eba00f2 */
    return 0x3F12;
}
static u32 run_3F16(void)
{
    { A(7) -= 4; PUT32(A(7), 0x3F1Au); cpu->cycles -= 16; PC = 0x400Eu; }   /* 3F16: 4eba00f6 */
    return 0x3F16;
}
static u32 run_3F1A(void)
{
    { A(7) -= 4; PUT32(A(7), 0x3F1Eu); cpu->cycles -= 16; PC = 0x4016u; }   /* 3F1A: 4eba00fa */
    return 0x3F1A;
}
static u32 run_3F1E(void)
{
    { A(7) -= 4; PUT32(A(7), 0x3F22u); cpu->cycles -= 16; PC = 0x3F8Au; }   /* 3F1E: 4eba006a */
    return 0x3F1E;
}
static u32 run_3F22(void)
{
    { A(7) -= 4; PUT32(A(7), 0x3F26u); cpu->cycles -= 16; PC = 0x3F6Eu; }   /* 3F22: 4eba004a */
    return 0x3F22;
}
static u32 run_3F26(void)
{
    { A(7) -= 4; PUT32(A(7), 0x3F2Au); cpu->cycles -= 16; PC = 0x3F78u; }   /* 3F26: 4eba0050 */
    return 0x3F26;
}
static u32 run_3F2A(void)
{
    { const u32 v = 0xFu; const u32 to = A(5) + 1025; PUT8(to, v); }   /* 3F2A: 1b7c000f0401 */
    { const u32 v = 0xFu; PUT16(0x7F6u, v); }   /* 3F30: 31fc000f07f6 */
    { A(0) = 0x3F5Au; }   /* 3F36: 41fa0022 */
    { const u32 a = A(0); A(0) += 2; const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 3F3A: 3018 */
    { const u32 b = (u32)(s32)(s16)(u16)D(0); A(5) += b; }   /* 3F3C: dac0 */
    { const u32 a = A(0); A(0) += 2; const u32 v = GET16(a); D(7) = (D(7) & 0xFFFF0000u) | (v); cpu->cycles -= 64; PC = 0x3F40; }   /* 3F3E: 3e18 */
    return 0x3F3E;
}
static u32 run_3F40(void)
{
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); const u32 to = A(5); A(5) += 1; PUT8(to, v); }   /* 3F40: 1ad8 */
    { cpu->cycles -= 22; PC = 0x3F46; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x3F40; } }   /* 3F42: 51cffffc */
    return 0x3F42;
}
static u32 run_3F46(void)
{
    { A(5) = 0x100000u; }   /* 3F46: 4bf900100000 */
    { const u32 v = 0x4Eu; const u32 to = A(5) + 1048; PUT16(to, v); }   /* 3F4C: 3b7c004e0418 */
    { const u32 v = 0x40u; const u32 to = A(5) + 1058; PUT16(to, v); N = v >> 15 & 1; Z = v == 0; V = 0; C = 0; }   /* 3F52: 3b7c00400422 */
    { cpu->cycles -= 56; PC = GET32(A(7)); A(7) += 4; }   /* 3F58: 4e75 */
    return 0x3F58;
}
static u32 run_3F6E(void)
{
    { const u32 a = A(5) + 13; A(0) = a; }   /* 3F6E: 41ed000d */
    { const u32 v = 0xFFu; D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 3F72: 103c00ff */
    { cpu->cycles -= 22; PC = 0x3F7C; }   /* 3F76: 6004 */
    return 0x3F76;
}
static u32 run_3F78(void)
{
    { const u32 v = A(5); A(0) = (u32)(s32)(s32)v; }   /* 3F78: 204d */
    { D(0) = 0x10u; cpu->cycles -= 8; PC = 0x3F7C; }   /* 3F7A: 7010 */
    return 0x3F7A;
}
static u32 run_3F7C(void)
{
    { D(7) = 0x1Fu; cpu->cycles -= 4; PC = 0x3F7E; }   /* 3F7C: 7e1f */
    return 0x3F7C;
}
static u32 run_3F7E(void)
{
    { const u32 v = (u8)D(0); const u32 to = A(0); PUT8(to, v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 3F7E: 1080 */
    { const u32 a = A(0) + 32; A(0) = a; }   /* 3F80: 41e80020 */
    { cpu->cycles -= 26; PC = 0x3F88; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x3F7E; } }   /* 3F84: 51cffff8 */
    return 0x3F84;
}
static u32 run_3F88(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 3F88: 4e75 */
    return 0x3F88;
}
static u32 run_3F8A(void)
{
    { const u32 v = A(5); A(0) = (u32)(s32)(s32)v; }   /* 3F8A: 204d */
    { D(0) = 0x0u; }   /* 3F8C: 7000 */
    { const u32 v = 0xFFu; D(7) = (D(7) & 0xFFFF0000u) | (v); cpu->cycles -= 16; PC = 0x3F92; }   /* 3F8E: 3e3c00ff */
    return 0x3F8E;
}
static u32 run_3F92(void)
{
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); N = v >> 31 & 1; Z = v == 0; V = 0; C = 0; }   /* 3F92: 20c0 */
    { cpu->cycles -= 22; PC = 0x3F98; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x3F92; } }   /* 3F94: 51cffffc */
    return 0x3F94;
}
static u32 run_3F98(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 3F98: 4e75 */
    return 0x3F98;
}
static u32 run_3FD8(void)
{
    { const u32 a = A(5) + 23; A(1) = a; }   /* 3FD8: 43ed0017 */
    { D(7) = 0xFu; }   /* 3FDC: 7e0f */
    { D(0) = 0x0u; cpu->cycles -= 16; PC = 0x3FE0; }   /* 3FDE: 7000 */
    return 0x3FDE;
}
static u32 run_3FE0(void)
{
    { const u32 v = (u8)D(0); const u32 to = A(1); PUT8(to, v); }   /* 3FE0: 1280 */
    { const u32 a = A(1) + 32; A(1) = a; }   /* 3FE2: 43e90020 */
    { cpu->cycles -= 26; PC = 0x3FEA; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x3FE0; } }   /* 3FE6: 51cffff8 */
    return 0x3FE6;
}
static u32 run_3FEA(void)
{
    { const u32 v = D(0); const u32 to = A(6) + 6270; PUT32(to, v); }   /* 3FEA: 2d40187e */
    { const u32 v = D(0); const u32 to = A(6) + 6274; PUT32(to, v); }   /* 3FEE: 2d401882 */
    { const u32 v = D(0); const u32 to = A(6) + 6278; PUT32(to, v); }   /* 3FF2: 2d401886 */
    { const u32 v = D(0); const u32 to = A(6) + 6282; PUT32(to, v); N = v >> 31 & 1; Z = v == 0; V = 0; C = 0; }   /* 3FF6: 2d40188a */
    { cpu->cycles -= 76; PC = GET32(A(7)); A(7) += 4; }   /* 3FFA: 4e75 */
    return 0x3FFA;
}
static u32 run_3FFC(void)
{
    { const u32 a = A(5) + 2048; A(1) = a; }   /* 3FFC: 43ed0800 */
    { const u32 v = 0xFFu; D(7) = (D(7) & 0xFFFF0000u) | (v); }   /* 4000: 3e3c00ff */
    { cpu->cycles -= 22; PC = 0x401C; }   /* 4004: 6016 */
    return 0x4004;
}
static u32 run_4006(void)
{
    { const u32 a = A(5) + 1920; A(1) = a; }   /* 4006: 43ed0780 */
    { D(7) = 0x1Fu; }   /* 400A: 7e1f */
    { cpu->cycles -= 18; PC = 0x401C; }   /* 400C: 600e */
    return 0x400C;
}
static u32 run_400E(void)
{
    { const u32 a = A(5) + 1792; A(1) = a; }   /* 400E: 43ed0700 */
    { D(7) = 0x1Fu; }   /* 4012: 7e1f */
    { cpu->cycles -= 18; PC = 0x401C; }   /* 4014: 6006 */
    return 0x4014;
}
static u32 run_4016(void)
{
    { const u32 a = A(5) + 3072; A(1) = a; }   /* 4016: 43ed0c00 */
    { D(7) = 0x7Fu; cpu->cycles -= 12; PC = 0x401C; }   /* 401A: 7e7f */
    return 0x401A;
}
static u32 run_401C(void)
{
    { D(0) = 0x0u; cpu->cycles -= 4; PC = 0x401E; }   /* 401C: 7000 */
    return 0x401C;
}
static u32 run_401E(void)
{
    { const u32 v = D(0); const u32 to = A(1); A(1) += 4; PUT32(to, v); N = v >> 31 & 1; Z = v == 0; V = 0; C = 0; }   /* 401E: 22c0 */
    { cpu->cycles -= 22; PC = 0x4024; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x401E; } }   /* 4020: 51cffffc */
    return 0x4020;
}
static u32 run_4024(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 4024: 4e75 */
    return 0x4024;
}
static u32 run_4048(void)
{
    { const u32 v = 0xBF0u; D(7) = v; }   /* 4048: 2e3c00000bf0 */
    { D(0) = 0x0u; }   /* 404E: 7000 */
    { const u32 v = A(6); A(0) = (u32)(s32)(s32)v; cpu->cycles -= 20; PC = 0x4052; }   /* 4050: 204e */
    return 0x4050;
}
static u32 run_4052(void)
{
    { const u32 v = D(0); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 4052: 20c0 */
    { cpu->cycles -= 22; PC = 0x4058; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x4052; } }   /* 4054: 51cffffc */
    return 0x4054;
}
static u32 run_4058(void)
{
    { D(2) = 0x0u; }   /* 4058: 7400 */
    { const u32 a = A(6) + 6336; A(1) = a; }   /* 405A: 43ee18c0 */
    { D(7) = 0x3u; cpu->cycles -= 16; PC = 0x4060; }   /* 405E: 7e03 */
    return 0x405E;
}
static u32 run_4060(void)
{
    { D(6) = 0x7u; cpu->cycles -= 4; PC = 0x4062; }   /* 4060: 7c07 */
    return 0x4060;
}
static u32 run_4062(void)
{
    { const u32 b = 0x3Eu; const u32 v = (u16)D(2); const u32 r = v & b; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 4062: 0242003e */
    { const u32 v = (u16)D(0); const u32 to = A(1) + 0 + (u32)(s32)(s16)D(2); PUT16(to, v); }   /* 4066: 33802000 */
    { const u32 b = 0x40u; const u32 v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 406A: 06400040 */
    { const u32 v = (u16)D(2), b = 8; const u32 r = (u16)(v + b); D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 406E: 5042 */
    { cpu->cycles -= 44; PC = 0x4074; if (!(!(1))) { const u32 n = D(6) - 1 & 0xFFFF; D(6) = (D(6) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x4062; } }   /* 4070: 51cefff0 */
    return 0x4070;
}
static u32 run_4074(void)
{
    { const u32 b = 0x3Eu; const u32 v = (u16)D(2); const u32 r = (u16)(v - b); D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 4074: 0442003e */
    { cpu->cycles -= 18; PC = 0x407C; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x4060; } }   /* 4078: 51cfffe6 */
    return 0x4078;
}
static u32 run_407C(void)
{
    { const u32 v = 0x20u; const u32 to = A(6) + 6186; PUT16(to, v); }   /* 407C: 3d7c0020182a */
    { const u32 a = A(6) + 6288; A(3) = a; }   /* 4082: 47ee1890 */
    { D(0) = 0x0u; }   /* 4086: 7000 */
    { D(7) = 0xFu; cpu->cycles -= 32; PC = 0x408A; }   /* 4088: 7e0f */
    return 0x4088;
}
static u32 run_408A(void)
{
    { const u32 v = (u8)D(0); const u32 to = A(3); A(3) += 1; PUT8(to, v); }   /* 408A: 16c0 */
    { const u32 v = (u8)D(0), b = 1; const u32 r = (u8)(v + b); X = r < v; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 408C: 5200 */
    { cpu->cycles -= 22; PC = 0x4092; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x408A; } }   /* 408E: 51cffffa */
    return 0x408E;
}
static u32 run_4092(void)
{
    { const u32 a = A(6) + 8192; A(2) = a; }   /* 4092: 45ee2000 */
    { const u32 v = 0xFFu; D(7) = (D(7) & 0xFFFF0000u) | (v); }   /* 4096: 3e3c00ff */
    { D(0) = 0x0u; cpu->cycles -= 20; PC = 0x409C; }   /* 409A: 7000 */
    return 0x409A;
}
static u32 run_409C(void)
{
    { const u32 v = D(0); const u32 to = A(2); A(2) += 4; PUT32(to, v); N = v >> 31 & 1; Z = v == 0; V = 0; C = 0; }   /* 409C: 24c0 */
    { cpu->cycles -= 22; PC = 0x40A2; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x409C; } }   /* 409E: 51cffffc */
    return 0x409E;
}
static u32 run_40A2(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 40A2: 4e75 */
    return 0x40A2;
}
static u32 run_476A(void)
{
    { const u32 v = (u8)D(0); D(0) = (D(0) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; }   /* 476A: 1000 */
    { cpu->cycles -= 10; PC = !(!N) ? 0x477A : 0x476E; }   /* 476C: 6b0c */
    return 0x476C;
}
static u32 run_476E(void)
{
    { const u32 b = 0x7Fu; const u32 v = (u16)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 476E: 0240007f */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); X = r < v; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 4772: d040 */
    { const u32 a = 0x4776u + 50 + (u32)(s32)(s16)D(0); const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); N = v >> 15 & 1; Z = v == 0; V = 0; C = 0; }   /* 4774: 303b0032 */
    { cpu->cycles -= 38; PC = GET32(A(7)); A(7) += 4; }   /* 4778: 4e75 */
    return 0x4778;
}
static u32 run_477A(void)
{
    { const u32 v = (u8)D(0); const u32 none = 0; const u32 r = (u8)(none - v); D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 477A: 4400 */
    { const u32 b = 0x7Fu; const u32 v = (u16)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 477C: 0240007f */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 4780: d040 */
    { const u32 a = 0x4784u + 36 + (u32)(s32)(s16)D(0); const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 4782: 303b0024 */
    { const u32 v = (u16)D(0); const u32 none = 0; const u32 r = (u16)(none - v); N = r >> 15 & 1; Z = r == 0; V = ((none ^ v) & (none ^ r)) >> 15 & 1; C = none < v; X = none < v; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 4786: 4440 */
    { cpu->cycles -= 46; PC = GET32(A(7)); A(7) += 4; }   /* 4788: 4e75 */
    return 0x4788;
}
static u32 run_478A(void)
{
    { const u32 v = (u8)D(0); D(0) = (D(0) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; }   /* 478A: 1000 */
    { cpu->cycles -= 10; PC = !N ? 0x479C : 0x478E; }   /* 478C: 6a0e */
    return 0x478C;
}
static u32 run_478E(void)
{
    { const u32 b = 0x7Fu; const u32 v = (u16)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 478E: 0240007f */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 4792: d040 */
    { const u32 a = 0x4796u + 18 + (u32)(s32)(s16)D(0); const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 4794: 303b0012 */
    { const u32 v = (u16)D(0); const u32 none = 0; const u32 r = (u16)(none - v); N = r >> 15 & 1; Z = r == 0; V = ((none ^ v) & (none ^ r)) >> 15 & 1; C = none < v; X = none < v; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 4798: 4440 */
    { cpu->cycles -= 42; PC = GET32(A(7)); A(7) += 4; }   /* 479A: 4e75 */
    return 0x479A;
}
static u32 run_479C(void)
{
    { const u32 b = 0x7Fu; const u32 v = (u16)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 479C: 0240007f */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); X = r < v; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 47A0: d040 */
    { const u32 a = 0x47A4u + 4 + (u32)(s32)(s16)D(0); const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); N = v >> 15 & 1; Z = v == 0; V = 0; C = 0; }   /* 47A2: 303b0004 */
    { cpu->cycles -= 38; PC = GET32(A(7)); A(7) += 4; }   /* 47A6: 4e75 */
    return 0x47A6;
}
static u32 run_49A8(void)
{
    { const u32 b = 0xFFu; const u32 v = (u16)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 49A8: 024000ff */
    { const u32 b = (u8)D(0), v = (u8)D(0); const u32 r = (u8)(v + b); C = r < v; X = r < v; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 49AC: d000 */
    { cpu->cycles -= 18; PC = !(!C) ? 0x49B6 : 0x49B0; }   /* 49AE: 6506 */
    return 0x49AE;
}
static u32 run_49B0(void)
{
    { const u32 a = 0x49B2u + 14 + (u32)(s32)(s16)D(0); const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); N = v >> 15 & 1; Z = v == 0; V = 0; C = 0; }   /* 49B0: 303b000e */
    { cpu->cycles -= 26; PC = GET32(A(7)); A(7) += 4; }   /* 49B4: 4e75 */
    return 0x49B4;
}
static u32 run_49B6(void)
{
    { const u32 v = (u8)D(0); const u32 none = 0; const u32 r = (u8)(none - v); D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 49B6: 4400 */
    { const u32 a = 0x49BAu + 6 + (u32)(s32)(s16)D(0); const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 49B8: 303b0006 */
    { const u32 v = (u16)D(0); const u32 none = 0; const u32 r = (u16)(none - v); N = r >> 15 & 1; Z = r == 0; V = ((none ^ v) & (none ^ r)) >> 15 & 1; C = none < v; X = none < v; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 49BC: 4440 */
    { cpu->cycles -= 34; PC = GET32(A(7)); A(7) += 4; }   /* 49BE: 4e75 */
    return 0x49BE;
}
static u32 run_4B42(void)
{
    { A(7) -= 4; PUT32(A(7), 0x4B46u); cpu->cycles -= 18; PC = 0x555C; }   /* 4B42: 61000a18 */
    return 0x4B42;
}
static u32 run_4B46(void)
{
    { const u32 v = D(0); const u32 to = A(7) -= 4; PUT32(to, v); }   /* 4B46: 2f00 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 4B48: d040 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 4B4A: d040 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 4B4C: d040 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 4B4E: d040 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 4B50: d040 */
    { const u32 b = (u32)(s32)(s16)(u16)D(0); A(6) += b; }   /* 4B52: dcc0 */
    { const u32 b = (u32)(s32)(s16)(u16)D(0); A(6) += b; }   /* 4B54: dcc0 */
    { const u32 b = (u32)(s32)(s16)(u16)D(0); A(6) += b; }   /* 4B56: dcc0 */
    { const u32 a = A(7); A(7) += 4; const u32 v = GET32(a); D(0) = v; }   /* 4B58: 201f */
    { const u32 a = A(6) + 2; const u32 b = GET8(a), v = (u8)D(7); const u32 r = (u8)(v + b); D(7) = (D(7) & 0xFFFFFF00u) | (r); }   /* 4B5A: de2e0002 */
    { const u32 b = (u16)D(7), v = (u16)D(7); const u32 r = (u16)(v + b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 15 & 1; C = r < v; X = r < v; D(7) = (D(7) & 0xFFFF0000u) | (r); }   /* 4B5E: de47 */
    { const u32 a = 0x4B62u + 14 + (u32)(s32)(s16)D(7); const u32 v = GET16(a); A(2) = (u32)(s32)(s16)v; }   /* 4B60: 347b700e */
    { const u32 a = A(2); cpu->cycles -= 102; PC = a; }   /* 4B64: 4ed2 */
    return 0x4B64;
}
static u32 run_4B66(void)
{
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = v | b; N = r >> 15 & 1; Z = r == 0; V = 0; C = 0; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 4B66: 8040 */
    { cpu->cycles -= 16; PC = GET32(A(7)); A(7) += 4; }   /* 4B68: 4e75 */
    return 0x4B68;
}
static u32 run_4B6A(void)
{
    cpu->cycles -= 0; PC = 0x4B6A; step_any();
    return 0x4B6A;
}
static u32 run_4B6E(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 4B6E: 4e75 */
    return 0x4B6E;
}
static u32 run_4D18(void)
{
    { A(7) -= 4; PUT32(A(7), 0x4D1Cu); cpu->cycles -= 18; PC = 0x555C; }   /* 4D18: 61000842 */
    return 0x4D18;
}
static u32 run_4D1C(void)
{
    { u32 a = A(7); a -= 4; PUT32(a, A(7)); a -= 4; PUT32(a, A(6)); a -= 4; PUT32(a, A(5)); a -= 4; PUT32(a, A(4)); a -= 4; PUT32(a, A(3)); a -= 4; PUT32(a, A(2)); a -= 4; PUT32(a, A(1)); a -= 4; PUT32(a, A(0)); a -= 4; PUT32(a, D(7)); a -= 4; PUT32(a, D(6)); a -= 4; PUT32(a, D(5)); a -= 4; PUT32(a, D(4)); a -= 4; PUT32(a, D(3)); a -= 4; PUT32(a, D(2)); a -= 4; PUT32(a, D(1)); a -= 4; PUT32(a, D(0)); A(7) = a; }   /* 4D1C: 48e7ffff */
    { const u32 v = 0x480u; A(0) = (u32)(s32)(s16)v; }   /* 4D20: 307c0480 */
    { const u32 a = A(0) + 4; const u32 v = GET8(a); D(4) = (D(4) & 0xFFFFFF00u) | (v); }   /* 4D24: 18280004 */
    { const u32 b = 0xC0u; const u32 v = (u8)D(4); const u32 r = v & b; Z = r == 0; D(4) = (D(4) & 0xFFFFFF00u) | (r); }   /* 4D28: 020400c0 */
    { cpu->cycles -= 174; PC = !(!Z) ? 0x4D34 : 0x4D30; }   /* 4D2C: 67000006 */
    return 0x4D2C;
}
static u32 run_4D30(void)
{
    { A(7) -= 4; PUT32(A(7), 0x4D34u); cpu->cycles -= 18; PC = 0x5C32; }   /* 4D30: 61000f00 */
    return 0x4D30;
}
static u32 run_4D34(void)
{
    { u32 a = A(7); D(0) = GET32(a); a += 4; D(1) = GET32(a); a += 4; D(2) = GET32(a); a += 4; D(3) = GET32(a); a += 4; D(4) = GET32(a); a += 4; D(5) = GET32(a); a += 4; D(6) = GET32(a); a += 4; D(7) = GET32(a); a += 4; A(0) = GET32(a); a += 4; A(1) = GET32(a); a += 4; A(2) = GET32(a); a += 4; A(3) = GET32(a); a += 4; A(4) = GET32(a); a += 4; A(5) = GET32(a); a += 4; A(6) = GET32(a); a += 4; A(7) = GET32(a); a += 4; A(7) = a; }   /* 4D34: 4cdfffff */
    { const u32 a = A(4) + 2; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; }   /* 4D38: 102c0002 */
    { cpu->cycles -= 158; PC = !N ? 0x4D44 : 0x4D40; }   /* 4D3C: 6a000006 */
    return 0x4D3C;
}
static u32 run_4D40(void)
{
    { A(7) -= 4; PUT32(A(7), 0x4D44u); cpu->cycles -= 18; PC = 0x531A; }   /* 4D40: 610005d8 */
    return 0x4D40;
}
static u32 run_4D44(void)
{
    { A(7) -= 4; PUT32(A(7), 0x4D48u); cpu->cycles -= 18; PC = 0x5380; }   /* 4D44: 6100063a */
    return 0x4D44;
}
static u32 run_4D48(void)
{
    { const u32 v = 0x1Fu; D(7) = (D(7) & 0xFFFF0000u) | (v); N = v >> 15 & 1; Z = v == 0; V = 0; C = 0; cpu->cycles -= 8; PC = 0x4D4C; }   /* 4D48: 3e3c001f */
    return 0x4D48;
}
static u32 run_4D4C(void)
{
    { A(7) -= 4; PUT32(A(7), 0x4D50u); cpu->cycles -= 18; PC = 0x52AC; }   /* 4D4C: 6100055e */
    return 0x4D4C;
}
static u32 run_4D50(void)
{
    { const u32 a = A(5) + 12; A(5) = a; }   /* 4D50: 4bed000c */
    { cpu->cycles -= 18; PC = 0x4D58; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x4D4C; } }   /* 4D54: 51cffff6 */
    return 0x4D54;
}
static u32 run_4D58(void)
{
    { A(7) -= 4; PUT32(A(7), 0x4D5Cu); cpu->cycles -= 18; PC = 0x555C; }   /* 4D58: 61000802 */
    return 0x4D58;
}
static u32 run_4D5C(void)
{
    { A(7) -= 4; PUT32(A(7), 0x4D60u); cpu->cycles -= 18; PC = 0x506E; }   /* 4D5C: 61000310 */
    return 0x4D5C;
}
static u32 run_4D60(void)
{
    { const u32 a = A(6) + 96; A(6) = a; }   /* 4D60: 4dee0060 */
    { A(7) -= 4; PUT32(A(7), 0x4D68u); cpu->cycles -= 26; PC = 0x506E; }   /* 4D64: 61000308 */
    return 0x4D64;
}
static u32 run_4D68(void)
{
    { const u32 a = A(6) + 96; A(6) = a; }   /* 4D68: 4dee0060 */
    { A(7) -= 4; PUT32(A(7), 0x4D70u); cpu->cycles -= 26; PC = 0x506E; }   /* 4D6C: 61000300 */
    return 0x4D6C;
}
static u32 run_4D70(void)
{
    { const u32 a = A(6) + 96; A(6) = a; }   /* 4D70: 4dee0060 */
    { A(7) -= 4; PUT32(A(7), 0x4D78u); cpu->cycles -= 26; PC = 0x506E; }   /* 4D74: 610002f8 */
    return 0x4D74;
}
static u32 run_4D78(void)
{
    { const u32 a = A(6) + 96; A(6) = a; }   /* 4D78: 4dee0060 */
    { A(7) -= 4; PUT32(A(7), 0x4D80u); cpu->cycles -= 26; PC = 0x506E; }   /* 4D7C: 610002f0 */
    return 0x4D7C;
}
static u32 run_4D80(void)
{
    { const u32 a = A(6) + 96; A(6) = a; }   /* 4D80: 4dee0060 */
    { A(7) -= 4; PUT32(A(7), 0x4D88u); cpu->cycles -= 26; PC = 0x506E; }   /* 4D84: 610002e8 */
    return 0x4D84;
}
static u32 run_4D88(void)
{
    { const u32 a = A(6) + 96; A(6) = a; }   /* 4D88: 4dee0060 */
    { A(7) -= 4; PUT32(A(7), 0x4D90u); cpu->cycles -= 26; PC = 0x506E; }   /* 4D8C: 610002e0 */
    return 0x4D8C;
}
static u32 run_4D90(void)
{
    { const u32 a = A(6) + 96; A(6) = a; }   /* 4D90: 4dee0060 */
    { A(7) -= 4; PUT32(A(7), 0x4D98u); cpu->cycles -= 26; PC = 0x506E; }   /* 4D94: 610002d8 */
    return 0x4D94;
}
static u32 run_4D98(void)
{
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = v | b; N = r >> 15 & 1; Z = r == 0; V = 0; C = 0; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 4D98: 8040 */
    { cpu->cycles -= 16; PC = GET32(A(7)); A(7) += 4; }   /* 4D9A: 4e75 */
    return 0x4D9A;
}
static u32 run_4E64(void)
{
    { u32 a = A(7); a -= 4; PUT32(a, A(0)); a -= 4; PUT32(a, D(2)); a -= 4; PUT32(a, D(1)); a -= 4; PUT32(a, D(0)); A(7) = a; }   /* 4E64: 48e7e080 */
    { const u32 v = 0x0u; const u32 to = A(6); PUT8(to, v); }   /* 4E68: 1cbc0000 */
    { const u32 v = 0x1u; D(7) = (D(7) & 0xFFFFFF00u) | (v); }   /* 4E6C: 1e3c0001 */
    { A(7) -= 4; PUT32(A(7), 0x4E74u); cpu->cycles -= 78; PC = 0x5570; }   /* 4E70: 610006fe */
    return 0x4E70;
}
static u32 run_4E74(void)
{
    { const u32 v = 0x0u; const u32 to = A(6) + 32; PUT8(to, v); }   /* 4E74: 1d7c00000020 */
    { u32 a = A(7); D(0) = GET32(a); a += 4; D(1) = GET32(a); a += 4; D(2) = GET32(a); a += 4; A(0) = GET32(a); a += 4; A(7) = a; }   /* 4E7A: 4cdf0107 */
    { const u32 b = 0x7u; const u32 v = D(0); const u32 r = v & b; D(0) = r; }   /* 4E7E: 028000000007 */
    { const u32 b = 0x1Fu; const u32 v = D(1); const u32 r = v & b; D(1) = r; }   /* 4E84: 02810000001f */
    { const u32 b = 0x1u; const u32 v = D(2); const u32 r = v & b; D(2) = r; }   /* 4E8A: 028200000001 */
    { const u32 v = (u8)D(0); const u32 to = A(6) + 1; PUT8(to, v); }   /* 4E90: 1d400001 */
    { const u32 v = (u8)D(1); const u32 to = A(6) + 4; PUT8(to, v); }   /* 4E94: 1d410004 */
    { const u32 v = (u8)D(2); const u32 to = A(6) + 5; PUT8(to, v); }   /* 4E98: 1d420005 */
    { const u32 v = A(0); const u32 to = A(6) + 16; PUT32(to, v); }   /* 4E9C: 2d480010 */
    { const u32 v = 0x1u; const u32 to = A(6) + 2; PUT8(to, v); }   /* 4EA0: 1d7c00010002 */
    { const u32 a = A(6); const u32 v = GET8(a), b = 1u << 4; Z = !(v & b); }   /* 4EA6: 08160004 */
    { cpu->cycles -= 182; PC = !(!Z) ? 0x4EB4 : 0x4EAE; }   /* 4EAA: 67000008 */
    return 0x4EAA;
}
static u32 run_4EAE(void)
{
    { const u32 v = 0x2u; const u32 to = A(6) + 2; PUT8(to, v); cpu->cycles -= 16; PC = 0x4EB4; }   /* 4EAE: 1d7c00020002 */
    return 0x4EAE;
}
static u32 run_4EB4(void)
{
    { const u32 v = 0x0u; const u32 to = A(6) + 3; PUT8(to, v); }   /* 4EB4: 1d7c00000003 */
    { A(7) -= 4; PUT32(A(7), 0x4EBEu); cpu->cycles -= 34; PC = 0x560A; }   /* 4EBA: 6100074e */
    return 0x4EBA;
}
static u32 run_4EBE(void)
{
    { const u32 v = D(0); const u32 r = (u32)(v << 1), c = v >> 31 & 1; X = c; D(0) = r; }   /* 4EBE: e388 */
    { const u32 v = 0x700u; A(1) = (u32)(s32)(s16)v; }   /* 4EC0: 327c0700 */
    { const u32 b = (u32)(s32)(s32)D(0); A(1) += b; }   /* 4EC4: d3c0 */
    { const u32 a = A(1) + 128; A(2) = a; }   /* 4EC6: 45e90080 */
    { const u32 v = A(2); const u32 to = A(6) + 60; PUT32(to, v); }   /* 4ECA: 2d4a003c */
    { const u32 a = A(1) + 176; A(2) = a; }   /* 4ECE: 45e900b0 */
    { const u32 v = A(2); const u32 to = A(6) + 56; PUT32(to, v); }   /* 4ED2: 2d4a0038 */
    { const u32 v = 0x0u; const u32 to = A(2); PUT16(to, v); }   /* 4ED6: 34bc0000 */
    { const u32 a = A(0); const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 4EDA: 3010 */
    { const u32 b = 0x18u; const u32 v = (u16)D(0); const u32 r = (u16)(v - b); C = v < b; }   /* 4EDC: 0c400018 */
    { cpu->cycles -= 110; PC = !(!C) ? 0x4FCE : 0x4EE4; }   /* 4EE0: 650000ec */
    return 0x4EE0;
}
static u32 run_4EE4(void)
{
    { const u32 b = 0x3C1u; const u32 v = (u16)D(0); const u32 r = (u16)(v - b); C = v < b; }   /* 4EE4: 0c4003c1 */
    { cpu->cycles -= 18; PC = !C ? 0x4FCE : 0x4EEC; }   /* 4EE8: 640000e4 */
    return 0x4EE8;
}
static u32 run_4EEC(void)
{
    { const u32 v = (u16)D(0); const u32 to = A(6) + 6; PUT16(to, v); }   /* 4EEC: 3d400006 */
    { const u32 v = 0x0u; const u32 to = A(6) + 32; PUT8(to, v); }   /* 4EF0: 1d7c00000020 */
    { D(0) = 0x2u; }   /* 4EF6: 7002 */
    { D(1) = 0; }   /* 4EF8: 4281 */
    { const u32 a = A(6) + 1; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 4EFA: 122e0001 */
    { const u32 a = A(6) + 16; const u32 v = GET32(a); A(0) = (u32)(s32)(s32)v; }   /* 4EFE: 206e0010 */
    { u32 a = A(7); a -= 4; PUT32(a, A(6)); a -= 4; PUT32(a, A(5)); a -= 4; PUT32(a, A(4)); A(7) = a; }   /* 4F02: 48e7000e */
    { A(7) -= 4; PUT32(A(7), 0x4F0Au); cpu->cycles -= 114; PC = 0x579A; }   /* 4F06: 61000892 */
    return 0x4F06;
}
static u32 run_4F0A(void)
{
    { u32 a = A(7); A(4) = GET32(a); a += 4; A(5) = GET32(a); a += 4; A(6) = GET32(a); a += 4; A(7) = a; }   /* 4F0A: 4cdf7000 */
    { const u32 b = 0x0u; const u32 v = (u8)D(0); const u32 r = (u8)(v - b); Z = r == 0; }   /* 4F0E: 0c000000 */
    { cpu->cycles -= 50; PC = !(!Z) ? 0x4F1A : 0x4F16; }   /* 4F12: 67000006 */
    return 0x4F12;
}
static u32 run_4F16(void)
{
    { cpu->cycles -= 10; PC = 0x4FE2; }   /* 4F16: 600000ca */
    return 0x4F16;
}
static u32 run_4F1A(void)
{
    { const u32 b = 0x30D40u; const u32 v = D(2); const u32 r = (u32)(v - b); C = v < b; }   /* 4F1A: 0c8200030d40 */
    { cpu->cycles -= 22; PC = !(!C) ? 0x4FEA : 0x4F24; }   /* 4F20: 650000c8 */
    return 0x4F20;
}
static u32 run_4F24(void)
{
    { const u32 b = 0x16E361u; const u32 v = D(2); const u32 r = (u32)(v - b); C = v < b; }   /* 4F24: 0c820016e361 */
    { cpu->cycles -= 22; PC = !C ? 0x4FEA : 0x4F2E; }   /* 4F2A: 640000be */
    return 0x4F2A;
}
static u32 run_4F2E(void)
{
    { const u32 v = D(1); const u32 to = A(6) + 12; PUT32(to, v); }   /* 4F2E: 2d41000c */
    { const u32 v = D(2); const u32 to = A(6) + 8; PUT32(to, v); }   /* 4F32: 2d420008 */
    { const u32 v = D(1); const u32 r = (u32)(v << 8), c = v >> 24 & 1; X = c; D(1) = r; }   /* 4F36: e189 */
    { const u32 v = D(1); const u32 to = A(6) + 28; PUT32(to, v); }   /* 4F38: 2d41001c */
    { const u32 a = A(6) + 6; const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); N = v >> 15 & 1; Z = v == 0; V = 0; C = 0; }   /* 4F3C: 302e0006 */
    cpu->cycles -= 82; PC = 0x4F40; step_any();
    { const u32 v = 0x7D000u; D(0) = v; N = v >> 31 & 1; Z = v == 0; V = 0; C = 0; }   /* 4F42: 203c0007d000 */
    cpu->cycles -= 12; PC = 0x4F48; step_any();
    { const u32 b = 0xFFFFu; const u32 v = D(0); const u32 r = v & b; D(0) = r; }   /* 4F4A: 02800000ffff */
    { const u32 v = D(0); const u32 to = A(6) + 20; PUT32(to, v); }   /* 4F50: 2d400014 */
    { const u32 v = D(0); const u32 to = A(6) + 48; PUT32(to, v); }   /* 4F54: 2d400030 */
    { D(0) = 0x0u; }   /* 4F58: 7000 */
    { const u32 v = (u8)D(0); const u32 to = A(6) + 33; PUT8(to, v); }   /* 4F5A: 1d400021 */
    { const u32 v = (u16)D(0); const u32 to = A(6) + 54; PUT16(to, v); }   /* 4F5E: 3d400036 */
    { D(0) = 0x1u; }   /* 4F62: 7001 */
    { D(1) = 0; }   /* 4F64: 4281 */
    { const u32 a = A(6) + 1; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 4F66: 122e0001 */
    { const u32 a = A(6) + 16; const u32 v = GET32(a); A(0) = (u32)(s32)(s32)v; }   /* 4F6A: 206e0010 */
    { u32 a = A(7); a -= 4; PUT32(a, A(6)); a -= 4; PUT32(a, A(5)); a -= 4; PUT32(a, A(4)); A(7) = a; }   /* 4F6E: 48e7000e */
    { A(7) -= 4; PUT32(A(7), 0x4F76u); cpu->cycles -= 158; PC = 0x579A; }   /* 4F72: 61000826 */
    return 0x4F72;
}
static u32 run_4F76(void)
{
    { u32 a = A(7); A(4) = GET32(a); a += 4; A(5) = GET32(a); a += 4; A(6) = GET32(a); a += 4; A(7) = a; }   /* 4F76: 4cdf7000 */
    { const u32 b = 0x0u; const u32 v = (u8)D(0); const u32 r = (u8)(v - b); Z = r == 0; }   /* 4F7A: 0c000000 */
    { cpu->cycles -= 50; PC = !(!Z) ? 0x4F8E : 0x4F82; }   /* 4F7E: 6700000e */
    return 0x4F7E;
}
static u32 run_4F82(void)
{
    { const u32 b = 0x1u; const u32 v = (u8)D(0); const u32 r = (u8)(v - b); Z = r == 0; }   /* 4F82: 0c000001 */
    { cpu->cycles -= 18; PC = !(!Z) ? 0x4FD8 : 0x4F8A; }   /* 4F86: 67000050 */
    return 0x4F86;
}
static u32 run_4F8A(void)
{
    { cpu->cycles -= 10; PC = 0x4FE2; }   /* 4F8A: 60000056 */
    return 0x4F8A;
}
static u32 run_4F8E(void)
{
    { const u32 b = 0xF0u; const u32 v = (u8)D(3); const u32 r = v & b; D(3) = (D(3) & 0xFFFFFF00u) | (r); }   /* 4F8E: 020300f0 */
    { const u32 v = (u8)D(3); const u32 to = A(6) + 45; PUT8(to, v); }   /* 4F92: 1d43002d */
    { const u32 v = (u8)D(4); const u32 to = A(6) + 47; PUT8(to, v); }   /* 4F96: 1d44002f */
    { const u32 v = D(4) << 16 | D(4) >> 16; D(4) = v; }   /* 4F9A: 4844 */
    { const u32 v = (u8)D(4); const u32 to = A(6) + 46; PUT8(to, v); }   /* 4F9C: 1d44002e */
    { const u32 v = D(1); const u32 r = (u32)(v << 8), c = v >> 24 & 1; D(1) = r; }   /* 4FA0: e189 */
    { const u32 v = D(2); const u32 r = (u32)(v << 8), c = v >> 24 & 1; D(2) = r; }   /* 4FA2: e18a */
    { const u32 v = D(1); const u32 to = A(6) + 24; PUT32(to, v); }   /* 4FA4: 2d410018 */
    { const u32 v = D(2); const u32 to = A(6) + 40; PUT32(to, v); }   /* 4FA8: 2d420028 */
    { const u32 v = (u16)D(0); const u32 r = v >> 8, c = v >> 7 & 1; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 4FAC: e048 */
    { const u32 v = (u16)D(0); D(3) = (D(3) & 0xFFFF0000u) | (v); }   /* 4FAE: 3600 */
    { const u32 b = 0xFu; const u32 v = (u8)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 4FB0: 0200000f */
    { const u32 a = A(6) + 45; const u32 v = GET8(a), b = (u8)D(0); const u32 r = v | b; PUT8(a, r); }   /* 4FB4: 812e002d */
    { const u32 v = (u16)D(3); const u32 r = v >> 4, c = v >> 3 & 1; X = c; D(3) = (D(3) & 0xFFFF0000u) | (r); }   /* 4FB8: e84b */
    { const u32 b = 0x1u; const u32 v = (u8)D(3); const u32 r = v & b; D(3) = (D(3) & 0xFFFFFF00u) | (r); }   /* 4FBA: 02030001 */
    { const u32 v = (u8)D(3); const u32 to = A(6) + 44; PUT8(to, v); }   /* 4FBE: 1d43002c */
    { const u32 b = 0x10u; const u32 a = A(6); const u32 v = GET8(a); const u32 r = v & b; PUT8(a, r); }   /* 4FC2: 02160010 */
    { const u32 b = 0x80u; const u32 a = A(6); const u32 v = GET8(a); const u32 r = v | b; PUT8(a, r); }   /* 4FC6: 00160080 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = v | b; N = r >> 15 & 1; Z = r == 0; V = 0; C = 0; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 4FCA: 8040 */
    { cpu->cycles -= 256; PC = GET32(A(7)); A(7) += 4; }   /* 4FCC: 4e75 */
    return 0x4FCC;
}
static u32 run_4FCE(void)
{
    { const u32 v = 0x80u; const u32 to = A(6) + 3; PUT8(to, v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 4FCE: 1d7c00800003 */
    { cpu->cycles -= 26; PC = 0x4FFE; }   /* 4FD4: 60000028 */
    return 0x4FD4;
}
static u32 run_4FD8(void)
{
    { const u32 v = 0x82u; const u32 to = A(6) + 3; PUT8(to, v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 4FD8: 1d7c00820003 */
    { cpu->cycles -= 26; PC = 0x4FFE; }   /* 4FDE: 6000001e */
    return 0x4FDE;
}
static u32 run_4FE2(void)
{
    { const u32 v = (u8)D(0); const u32 to = A(6) + 3; PUT8(to, v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 4FE2: 1d400003 */
    { cpu->cycles -= 22; PC = 0x4FFE; }   /* 4FE6: 60000016 */
    return 0x4FE6;
}
static u32 run_4FEA(void)
{
    { const u32 v = 0x83u; const u32 to = A(6) + 3; PUT8(to, v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 4FEA: 1d7c00830003 */
    { cpu->cycles -= 26; PC = 0x4FFE; }   /* 4FF0: 6000000c */
    return 0x4FF0;
}
static u32 run_4FFE(void)
{
    { A(7) -= 4; PUT32(A(7), 0x5002u); cpu->cycles -= 18; PC = 0x5628; }   /* 4FFE: 61000628 */
    return 0x4FFE;
}
static u32 run_5002(void)
{
    { cpu->cycles -= 10; PC = 0x4B6A; }   /* 5002: 6000fb66 */
    return 0x5002;
}
static u32 run_502E(void)
{
    { const u32 v = 0x0u; const u32 to = A(6); PUT8(to, v); }   /* 502E: 1cbc0000 */
    { const u32 v = 0x1u; D(7) = (D(7) & 0xFFFFFF00u) | (v); }   /* 5032: 1e3c0001 */
    { A(7) -= 4; PUT32(A(7), 0x503Au); cpu->cycles -= 38; PC = 0x5570; }   /* 5036: 61000538 */
    return 0x5036;
}
static u32 run_503A(void)
{
    { const u32 v = 0x0u; const u32 to = A(6) + 2; PUT8(to, v); }   /* 503A: 1d7c00000002 */
    { const u32 v = 0x0u; const u32 to = A(6) + 3; PUT8(to, v); }   /* 5040: 1d7c00000003 */
    { A(7) -= 4; PUT32(A(7), 0x504Au); cpu->cycles -= 50; PC = 0x560A; }   /* 5046: 610005c2 */
    return 0x5046;
}
static u32 run_504A(void)
{
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = v | b; N = r >> 15 & 1; Z = r == 0; V = 0; C = 0; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 504A: 8040 */
    { cpu->cycles -= 16; PC = GET32(A(7)); A(7) += 4; }   /* 504C: 4e75 */
    return 0x504C;
}
static u32 run_506E(void)
{
    { const u32 a = A(6); const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 506E: 1016 */
    { cpu->cycles -= 18; PC = !N ? 0x528E : 0x5074; }   /* 5070: 6a00021c */
    return 0x5070;
}
static u32 run_5074(void)
{
    { const u32 b = (u8)D(0), v = (u8)D(0); const u32 r = (u8)(v + b); N = r >> 7 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 7 & 1; C = r < v; X = r < v; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 5074: d000 */
    { cpu->cycles -= 14; PC = !(!N) ? 0x528E : 0x507A; }   /* 5076: 6b000216 */
    return 0x5076;
}
static u32 run_507A(void)
{
    { const u32 a = A(6) + 74; const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 507A: 302e004a */
    { const u32 b = 0x8000u; const u32 v = (u16)D(0); const u32 r = (u16)(v - b); Z = r == 0; }   /* 507E: 0c408000 */
    { cpu->cycles -= 30; PC = !(!Z) ? 0x5262 : 0x5086; }   /* 5082: 670001de */
    return 0x5082;
}
static u32 run_5086(void)
{
    { const u32 a = A(6) + 20; const u32 v = GET32(a); D(0) = v; }   /* 5086: 202e0014 */
    { const u32 a = A(6) + 28; const u32 v = GET32(a), b = D(0); const u32 r = (u32)(v - b); C = v < b; X = v < b; PUT32(a, r); }   /* 508A: 91ae001c */
    { cpu->cycles -= 50; PC = !C ? 0x515E : 0x5092; }   /* 508E: 640000ce */
    return 0x508E;
}
static u32 run_5092(void)
{
    { D(0) = 0x3u; }   /* 5092: 7003 */
    { D(1) = 0; }   /* 5094: 4281 */
    { const u32 a = A(6) + 1; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 5096: 122e0001 */
    { u32 a = A(7); a -= 4; PUT32(a, A(6)); a -= 4; PUT32(a, A(5)); a -= 4; PUT32(a, A(4)); A(7) = a; }   /* 509A: 48e7000e */
    { A(7) -= 4; PUT32(A(7), 0x50A2u); cpu->cycles -= 70; PC = 0x579A; }   /* 509E: 610006fa */
    return 0x509E;
}
static u32 run_50A2(void)
{
    { u32 a = A(7); A(4) = GET32(a); a += 4; A(5) = GET32(a); a += 4; A(6) = GET32(a); a += 4; A(7) = a; }   /* 50A2: 4cdf7000 */
    { const u32 v = (u8)D(0); D(0) = (D(0) & 0xFFFFFF00u) | (v); Z = v == 0; }   /* 50A6: 1000 */
    { cpu->cycles -= 46; PC = !(!Z) ? 0x50BC : 0x50AC; }   /* 50A8: 67000012 */
    return 0x50A8;
}
static u32 run_50AC(void)
{
    { const u32 b = 0x2u; const u32 v = (u8)D(0); const u32 r = (u8)(v - b); Z = r == 0; C = v < b; }   /* 50AC: 0c000002 */
    { cpu->cycles -= 18; PC = !(!C) ? 0x515E : 0x50B4; }   /* 50B0: 650000ac */
    return 0x50B0;
}
static u32 run_50B4(void)
{
    { cpu->cycles -= 10; PC = !(!Z) ? 0x50BC : 0x50B8; }   /* 50B4: 67000006 */
    return 0x50B4;
}
static u32 run_50B8(void)
{
    { cpu->cycles -= 10; PC = 0x5290; }   /* 50B8: 600001d6 */
    return 0x50B8;
}
static u32 run_50BC(void)
{
    { const u32 b = 0x30D40u; const u32 v = D(2); const u32 r = (u32)(v - b); C = v < b; }   /* 50BC: 0c8200030d40 */
    { cpu->cycles -= 22; PC = !(!C) ? 0x5298 : 0x50C6; }   /* 50C2: 650001d4 */
    return 0x50C2;
}
static u32 run_50C6(void)
{
    { const u32 b = 0x16E361u; const u32 v = D(2); const u32 r = (u32)(v - b); C = v < b; }   /* 50C6: 0c820016e361 */
    { cpu->cycles -= 22; PC = !C ? 0x5298 : 0x50D0; }   /* 50CC: 640001ca */
    return 0x50CC;
}
static u32 run_50D0(void)
{
    { const u32 v = D(1); const u32 to = A(6) + 12; PUT32(to, v); }   /* 50D0: 2d41000c */
    { const u32 v = D(1); const u32 r = (u32)(v << 8), c = v >> 24 & 1; X = c; D(1) = r; }   /* 50D4: e189 */
    { const u32 v = D(1); const u32 to = A(6) + 28; PUT32(to, v); }   /* 50D6: 2d41001c */
    { const u32 a = A(6) + 33; const u32 v = GET8(a); N = v >> 7 & 1; Z = v == 0; }   /* 50DA: 4a2e0021 */
    { cpu->cycles -= 76; PC = !(!Z) ? 0x513E : 0x50E2; }   /* 50DE: 6700005e */
    return 0x50DE;
}
static u32 run_50E2(void)
{
    { cpu->cycles -= 10; PC = !N ? 0x515E : 0x50E6; }   /* 50E2: 6a00007a */
    return 0x50E2;
}
static u32 run_50E6(void)
{
    { const u32 a = A(6) + 6; const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); N = v >> 15 & 1; Z = v == 0; V = 0; C = 0; }   /* 50E6: 302e0006 */
    cpu->cycles -= 12; PC = 0x50EA; step_any();
    { const u32 v = 0x7D000u; D(0) = v; N = v >> 31 & 1; Z = v == 0; V = 0; C = 0; }   /* 50EC: 203c0007d000 */
    cpu->cycles -= 12; PC = 0x50F2; step_any();
    { const u32 b = 0xFFFFu; const u32 v = D(0); const u32 r = v & b; D(0) = r; }   /* 50F4: 02800000ffff */
    { const u32 v = D(0); const u32 to = A(6) + 48; PUT32(to, v); }   /* 50FA: 2d400030 */
    { const u32 a = A(6) + 54; const u32 v = GET16(a); D(2) = (D(2) & 0xFFFF0000u) | (v); }   /* 50FE: 342e0036 */
    { const u32 v = (u16)D(2); N = v >> 15 & 1; }   /* 5102: 4a42 */
    { cpu->cycles -= 54; PC = !N ? 0x5128 : 0x5108; }   /* 5104: 6a000022 */
    return 0x5104;
}
static u32 run_5108(void)
{
    { const u32 v = (u16)D(2); const u32 none = 0; const u32 r = (u16)(none - v); D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 5108: 4442 */
    { const u32 b = 0x1000u; const u32 v = (u16)D(2); const u32 r = (u16)(v + b); X = r < v; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 510A: 06421000 */
    { const u32 a = A(6) + 48; const u32 v = GET32(a); D(7) = v; }   /* 510E: 2e2e0030 */
    { const u32 v = 0x1000u; D(6) = (D(6) & 0xFFFF0000u) | (v); }   /* 5112: 3c3c1000 */
    { const u32 b = (u16)D(6); const u32 r = (u16)D(7) * b; D(7) = r; N = r >> 31 & 1; Z = r == 0; V = 0; C = 0; }   /* 5116: cec6 */
    cpu->cycles -= 86; PC = 0x5118; step_any();
    { const u32 b = 0xFFFFu; const u32 v = D(7); const u32 r = v & b; D(7) = r; }   /* 511A: 02870000ffff */
    { const u32 v = D(7); const u32 to = A(6) + 20; PUT32(to, v); }   /* 5120: 2d470014 */
    { cpu->cycles -= 38; PC = 0x515E; }   /* 5124: 60000038 */
    return 0x5124;
}
static u32 run_5128(void)
{
    { const u32 b = 0x1000u; const u32 v = (u16)D(2); const u32 r = (u16)(v + b); D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 5128: 06421000 */
    { const u32 a = A(6) + 48; const u32 v = GET32(a); D(7) = v; }   /* 512C: 2e2e0030 */
    { const u32 b = (u16)D(2); const u32 r = (u16)D(7) * b; D(7) = r; }   /* 5130: cec2 */
    { const u32 v = D(7); const u32 r = v >> 8, c = v >> 7 & 1; D(7) = r; }   /* 5132: e08f */
    { const u32 v = D(7); const u32 r = v >> 4, c = v >> 3 & 1; D(7) = r; }   /* 5134: e88f */
    { const u32 v = D(7); const u32 to = A(6) + 20; PUT32(to, v); }   /* 5136: 2d470014 */
    { cpu->cycles -= 136; PC = 0x515E; }   /* 513A: 60000022 */
    return 0x513A;
}
static u32 run_513E(void)
{
    { const u32 v = D(2); const u32 to = A(6) + 8; PUT32(to, v); }   /* 513E: 2d420008 */
    { const u32 a = A(6) + 6; const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); N = v >> 15 & 1; Z = v == 0; V = 0; C = 0; }   /* 5142: 302e0006 */
    cpu->cycles -= 28; PC = 0x5146; step_any();
    { const u32 v = 0x7D000u; D(0) = v; N = v >> 31 & 1; Z = v == 0; V = 0; C = 0; }   /* 5148: 203c0007d000 */
    cpu->cycles -= 12; PC = 0x514E; step_any();
    { const u32 b = 0xFFFFu; const u32 v = D(0); const u32 r = v & b; D(0) = r; }   /* 5150: 02800000ffff */
    { const u32 v = D(0); const u32 to = A(6) + 20; PUT32(to, v); }   /* 5156: 2d400014 */
    { const u32 v = D(0); const u32 to = A(6) + 48; PUT32(to, v); cpu->cycles -= 44; PC = 0x515E; }   /* 515A: 2d400030 */
    return 0x515A;
}
static u32 run_515E(void)
{
    { const u32 a = A(6) + 52; const u32 v = GET8(a), b = 1; const u32 r = (u8)(v - b); N = r >> 7 & 1; V = ((v ^ b) & (v ^ r)) >> 7 & 1; C = v < b; X = v < b; PUT8(a, r); }   /* 515E: 532e0034 */
    { cpu->cycles -= 26; PC = !C ? 0x5172 : 0x5166; }   /* 5162: 6400000e */
    return 0x5162;
}
static u32 run_5166(void)
{
    { const u32 v = 0x31u; const u32 to = A(6) + 52; PUT8(to, v); }   /* 5166: 1d7c00310034 */
    { const u32 a = A(6) + 56; const u32 v = GET32(a); A(0) = (u32)(s32)(s32)v; }   /* 516C: 206e0038 */
    { const u32 a = A(0); const u32 v = GET16(a), b = 1; const u32 r = (u16)(v + b); N = r >> 15 & 1; V = ((v ^ r) & (b ^ r)) >> 15 & 1; C = r < v; X = r < v; PUT16(a, r); cpu->cycles -= 44; PC = 0x5172; }   /* 5170: 5250 */
    return 0x5170;
}
static u32 run_5172(void)
{
    { const u32 a = A(6); const u32 v = GET8(a), b = 1u << 0; Z = !(v & b); }   /* 5172: 08160000 */
    { cpu->cycles -= 22; PC = !Z ? 0x528E : 0x517A; }   /* 5176: 66000116 */
    return 0x5176;
}
static u32 run_517A(void)
{
    { const u32 a = A(6) + 20; const u32 v = GET32(a); D(0) = v; }   /* 517A: 202e0014 */
    { const u32 a = A(6) + 24; const u32 v = GET32(a), b = D(0); const u32 r = (u32)(v - b); N = r >> 31 & 1; Z = r == 0; V = ((v ^ b) & (v ^ r)) >> 31 & 1; C = v < b; X = v < b; PUT32(a, r); }   /* 517E: 91ae0018 */
    { cpu->cycles -= 50; PC = !(!Z) ? 0x518A : 0x5186; }   /* 5182: 67000006 */
    return 0x5182;
}
static u32 run_5186(void)
{
    { cpu->cycles -= 10; PC = !C ? 0x528E : 0x518A; }   /* 5186: 64000106 */
    return 0x5186;
}
static u32 run_518A(void)
{
    { const u32 a = A(6) + 45; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 518A: 102e002d */
    { const u32 a = A(6) + 46; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 518E: 122e002e */
    { const u32 a = A(6) + 47; const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 5192: 142e002f */
    { const u32 a = A(6) + 44; const u32 v = GET8(a); D(3) = (D(3) & 0xFFFFFF00u) | (v); }   /* 5196: 162e002c */
    { A(7) -= 4; PUT32(A(7), 0x519Eu); cpu->cycles -= 66; PC = 0x56A8; }   /* 519A: 6100050c */
    return 0x519A;
}
static u32 run_519E(void)
{
    { const u32 b = 0x90u; const u32 v = (u8)D(0); const u32 r = (u8)(v - b); Z = r == 0; }   /* 519E: 0c000090 */
    { cpu->cycles -= 18; PC = !Z ? 0x51BA : 0x51A6; }   /* 51A2: 66000016 */
    return 0x51A2;
}
static u32 run_51A6(void)
{
    { const u32 a = A(6) + 45; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 51A6: 102e002d */
    { const u32 a = A(6) + 40; const u32 v = GET32(a); D(4) = v; }   /* 51AA: 282e0028 */
    { const u32 a = A(6) + 24; const u32 b = GET32(a), v = D(4); const u32 r = (u32)(v + b); X = r < v; D(4) = r; }   /* 51AE: d8ae0018 */
    { A(7) -= 4; PUT32(A(7), 0x51B6u); cpu->cycles -= 62; PC = 0x565E; }   /* 51B2: 610004aa */
    return 0x51B2;
}
static u32 run_51B6(void)
{
    { const u32 a = A(6) + 32; const u32 v = GET8(a), b = 1; const u32 r = (u8)(v + b); X = r < v; PUT8(a, r); cpu->cycles -= 16; PC = 0x51BA; }   /* 51B6: 522e0020 */
    return 0x51B6;
}
static u32 run_51BA(void)
{
    { D(0) = 0x0u; }   /* 51BA: 7000 */
    { D(1) = 0; }   /* 51BC: 4281 */
    { const u32 a = A(6) + 1; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 51BE: 122e0001 */
    { u32 a = A(7); a -= 4; PUT32(a, A(6)); a -= 4; PUT32(a, A(5)); a -= 4; PUT32(a, A(4)); A(7) = a; }   /* 51C2: 48e7000e */
    { A(7) -= 4; PUT32(A(7), 0x51CAu); cpu->cycles -= 70; PC = 0x579A; }   /* 51C6: 610005d2 */
    return 0x51C6;
}
static u32 run_51CA(void)
{
    { u32 a = A(7); A(4) = GET32(a); a += 4; A(5) = GET32(a); a += 4; A(6) = GET32(a); a += 4; A(7) = a; }   /* 51CA: 4cdf7000 */
    { const u32 b = 0x0u; const u32 v = (u8)D(0); const u32 r = (u8)(v - b); Z = r == 0; }   /* 51CE: 0c000000 */
    { cpu->cycles -= 50; PC = !(!Z) ? 0x51F2 : 0x51D6; }   /* 51D2: 6700001e */
    return 0x51D2;
}
static u32 run_51D6(void)
{
    { const u32 b = 0x1u; const u32 v = (u8)D(0); const u32 r = (u8)(v - b); Z = r == 0; }   /* 51D6: 0c000001 */
    { cpu->cycles -= 18; PC = !(!Z) ? 0x51E2 : 0x51DE; }   /* 51DA: 67000006 */
    return 0x51DA;
}
static u32 run_51DE(void)
{
    { cpu->cycles -= 10; PC = 0x5290; }   /* 51DE: 600000b0 */
    return 0x51DE;
}
static u32 run_51E2(void)
{
    { const u32 a = A(6); const u32 v = GET8(a), b = 1u << 0; PUT8(a, v | b); }   /* 51E2: 08d60000 */
    { const u32 a = A(6) + 32; const u32 v = GET8(a); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 51E6: 4a2e0020 */
    { cpu->cycles -= 38; PC = !(!Z) ? 0x5276 : 0x51EE; }   /* 51EA: 6700008a */
    return 0x51EA;
}
static u32 run_51EE(void)
{
    { cpu->cycles -= 10; PC = 0x528E; }   /* 51EE: 6000009e */
    return 0x51EE;
}
static u32 run_51F2(void)
{
    { const u32 b = 0xF0u; const u32 v = (u8)D(3); const u32 r = v & b; D(3) = (D(3) & 0xFFFFFF00u) | (r); }   /* 51F2: 020300f0 */
    { const u32 v = (u8)D(3); const u32 to = A(6) + 45; PUT8(to, v); }   /* 51F6: 1d43002d */
    { const u32 v = (u8)D(4); const u32 to = A(6) + 47; PUT8(to, v); }   /* 51FA: 1d44002f */
    { const u32 v = D(4) << 16 | D(4) >> 16; D(4) = v; }   /* 51FE: 4844 */
    { const u32 v = (u8)D(4); const u32 to = A(6) + 46; PUT8(to, v); }   /* 5200: 1d44002e */
    { const u32 v = (u16)D(0); const u32 r = v >> 8, c = v >> 7 & 1; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 5204: e048 */
    { const u32 v = (u16)D(0); D(3) = (D(3) & 0xFFFF0000u) | (v); }   /* 5206: 3600 */
    { const u32 b = 0xFu; const u32 v = (u8)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 5208: 0200000f */
    { const u32 a = A(6) + 45; const u32 v = GET8(a), b = (u8)D(0); const u32 r = v | b; PUT8(a, r); }   /* 520C: 812e002d */
    { const u32 v = (u16)D(3); const u32 r = v >> 4, c = v >> 3 & 1; D(3) = (D(3) & 0xFFFF0000u) | (r); }   /* 5210: e84b */
    { const u32 b = 0x1u; const u32 v = (u8)D(3); const u32 r = v & b; D(3) = (D(3) & 0xFFFFFF00u) | (r); }   /* 5212: 02030001 */
    { const u32 v = (u8)D(3); const u32 to = A(6) + 44; PUT8(to, v); }   /* 5216: 1d43002c */
    { const u32 v = D(2); const u32 r = (u32)(v << 8), c = v >> 24 & 1; D(2) = r; }   /* 521A: e18a */
    { const u32 v = D(2); const u32 to = A(6) + 40; PUT32(to, v); }   /* 521C: 2d420028 */
    { const u32 v = D(1); const u32 r = (u32)(v << 8), c = v >> 24 & 1; D(1) = r; }   /* 5220: e189 */
    { const u32 a = A(6) + 24; const u32 v = GET32(a), b = D(1); const u32 r = (u32)(v + b); N = r >> 31 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 31 & 1; C = r < v; X = r < v; PUT32(a, r); }   /* 5222: d3ae0018 */
    { cpu->cycles -= 226; PC = !(!Z) ? 0x522E : 0x522A; }   /* 5226: 67000006 */
    return 0x5226;
}
static u32 run_522A(void)
{
    { cpu->cycles -= 10; PC = !N ? 0x528E : 0x522E; }   /* 522A: 6a000062 */
    return 0x522A;
}
static u32 run_522E(void)
{
    { const u32 a = A(6) + 45; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 522E: 102e002d */
    { const u32 a = A(6) + 46; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 5232: 122e002e */
    { const u32 a = A(6) + 47; const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 5236: 142e002f */
    { const u32 a = A(6) + 44; const u32 v = GET8(a); D(3) = (D(3) & 0xFFFFFF00u) | (v); }   /* 523A: 162e002c */
    { A(7) -= 4; PUT32(A(7), 0x5242u); cpu->cycles -= 66; PC = 0x56A8; }   /* 523E: 61000468 */
    return 0x523E;
}
static u32 run_5242(void)
{
    { const u32 b = 0x90u; const u32 v = (u8)D(0); const u32 r = (u8)(v - b); Z = r == 0; }   /* 5242: 0c000090 */
    { cpu->cycles -= 18; PC = !Z ? 0x525E : 0x524A; }   /* 5246: 66000016 */
    return 0x5246;
}
static u32 run_524A(void)
{
    { const u32 a = A(6) + 45; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 524A: 102e002d */
    { const u32 a = A(6) + 40; const u32 v = GET32(a); D(4) = v; }   /* 524E: 282e0028 */
    { const u32 a = A(6) + 24; const u32 b = GET32(a), v = D(4); const u32 r = (u32)(v + b); X = r < v; D(4) = r; }   /* 5252: d8ae0018 */
    { A(7) -= 4; PUT32(A(7), 0x525Au); cpu->cycles -= 62; PC = 0x565E; }   /* 5256: 61000406 */
    return 0x5256;
}
static u32 run_525A(void)
{
    { const u32 a = A(6) + 32; const u32 v = GET8(a), b = 1; const u32 r = (u8)(v + b); X = r < v; PUT8(a, r); cpu->cycles -= 16; PC = 0x525E; }   /* 525A: 522e0020 */
    return 0x525A;
}
static u32 run_525E(void)
{
    { cpu->cycles -= 10; PC = 0x51BA; }   /* 525E: 6000ff5a */
    return 0x525E;
}
static u32 run_5262(void)
{
    { const u32 a = A(6) + 64; (void)GET16(a); PUT16(a, 0); }   /* 5262: 426e0040 */
    { const u32 a = A(6) + 66; (void)GET16(a); PUT16(a, 0); }   /* 5266: 426e0042 */
    { const u32 a = A(6) + 68; (void)GET16(a); PUT16(a, 0); }   /* 526A: 426e0044 */
    { const u32 a = A(6) + 70; (void)GET16(a); PUT16(a, 0); }   /* 526E: 426e0046 */
    { const u32 a = A(6) + 72; (void)GET16(a); PUT16(a, 0); cpu->cycles -= 80; PC = 0x5276; }   /* 5272: 426e0048 */
    return 0x5272;
}
static u32 run_5276(void)
{
    { const u32 v = 0x0u; const u32 to = A(6) + 3; PUT8(to, v); cpu->cycles -= 16; PC = 0x527C; }   /* 5276: 1d7c00000003 */
    return 0x5276;
}
static u32 run_527C(void)
{
    { const u32 v = 0x0u; const u32 to = A(6) + 2; PUT8(to, v); }   /* 527C: 1d7c00000002 */
    { const u32 v = 0x0u; const u32 to = A(6); PUT8(to, v); }   /* 5282: 1cbc0000 */
    { A(7) -= 4; PUT32(A(7), 0x528Au); cpu->cycles -= 46; PC = 0x560A; }   /* 5286: 61000382 */
    return 0x5286;
}
static u32 run_528A(void)
{
    { const u32 a = A(6) + 74; (void)GET16(a); PUT16(a, 0); N = 0u >> 15 & 1; Z = 0u == 0; V = 0; C = 0; cpu->cycles -= 16; PC = 0x528E; }   /* 528A: 426e004a */
    return 0x528A;
}
static u32 run_528E(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 528E: 4e75 */
    return 0x528E;
}
static u32 run_5290(void)
{
    { const u32 v = (u8)D(0); const u32 to = A(6) + 3; PUT8(to, v); }   /* 5290: 1d400003 */
    { cpu->cycles -= 22; PC = 0x52A2; }   /* 5294: 6000000c */
    return 0x5294;
}
static u32 run_5298(void)
{
    { const u32 v = 0x83u; const u32 to = A(6) + 3; PUT8(to, v); }   /* 5298: 1d7c00830003 */
    { cpu->cycles -= 26; PC = 0x52A2; }   /* 529E: 60000002 */
    return 0x529E;
}
static u32 run_52A2(void)
{
    { const u32 v = 0x1u; D(7) = (D(7) & 0xFFFFFF00u) | (v); }   /* 52A2: 1e3c0001 */
    { A(7) -= 4; PUT32(A(7), 0x52AAu); cpu->cycles -= 26; PC = 0x5570; }   /* 52A6: 610002c8 */
    return 0x52A6;
}
static u32 run_52AA(void)
{
    { cpu->cycles -= 6; PC = 0x527C; }   /* 52AA: 60d0 */
    return 0x52AA;
}
static u32 run_52AC(void)
{
    { const u32 a = A(5); const u32 v = GET8(a), b = 1u << 7; Z = !(v & b); }   /* 52AC: 08150007 */
    { cpu->cycles -= 22; PC = !(!Z) ? 0x5318 : 0x52B4; }   /* 52B0: 67000066 */
    return 0x52B0;
}
static u32 run_52B4(void)
{
    { const u32 a = A(5) + 8; const u32 v = GET32(a); A(6) = (u32)(s32)(s32)v; }   /* 52B4: 2c6d0008 */
    { const u32 a = A(6); const u32 v = GET8(a), b = 1u << 6; Z = !(v & b); }   /* 52B8: 08160006 */
    { cpu->cycles -= 38; PC = !Z ? 0x5318 : 0x52C0; }   /* 52BC: 6600005a */
    return 0x52BC;
}
static u32 run_52C0(void)
{
    { const u32 a = A(6) + 20; const u32 v = GET32(a); D(0) = v; }   /* 52C0: 202e0014 */
    { const u32 a = A(5) + 4; const u32 v = GET32(a), b = D(0); const u32 r = (u32)(v - b); N = r >> 31 & 1; Z = r == 0; V = ((v ^ b) & (v ^ r)) >> 31 & 1; C = v < b; X = v < b; PUT32(a, r); }   /* 52C4: 91ad0004 */
    { cpu->cycles -= 50; PC = !(!Z) ? 0x52D0 : 0x52CC; }   /* 52C8: 67000006 */
    return 0x52C8;
}
static u32 run_52CC(void)
{
    { cpu->cycles -= 10; PC = !N ? 0x5318 : 0x52D0; }   /* 52CC: 6a00004a */
    return 0x52CC;
}
static u32 run_52D0(void)
{
    { const u32 a = A(5) + 1; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 52D0: 102d0001 */
    { const u32 a = A(5) + 2; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 52D4: 122d0002 */
    { const u32 a = A(5) + 3; const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 52D8: 142d0003 */
    { const u32 a = A(5) + 0; const u32 v = GET8(a); D(3) = (D(3) & 0xFFFFFF00u) | (v); }   /* 52DC: 162d0000 */
    { const u32 b = 0x1u; const u32 v = (u8)D(3); const u32 r = v & b; D(3) = (D(3) & 0xFFFFFF00u) | (r); }   /* 52E0: 02030001 */
    { const u32 b = 0xFu; const u32 v = (u8)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 52E4: 0200000f */
    { const u32 b = 0x80u; const u32 v = (u8)D(0); const u32 r = v | b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 52E8: 00000080 */
    { A(7) -= 4; PUT32(A(7), 0x52F0u); cpu->cycles -= 90; PC = 0x56A8; }   /* 52EC: 610003ba */
    return 0x52EC;
}
static u32 run_52F0(void)
{
    { const u32 a = A(5); const u32 v = GET8(a), b = 1u << 7; PUT8(a, v & ~b); }   /* 52F0: 08950007 */
    { const u32 a = A(6) + 32; const u32 v = GET8(a), b = 1; const u32 r = (u8)(v - b); N = r >> 7 & 1; Z = r == 0; V = ((v ^ b) & (v ^ r)) >> 7 & 1; C = v < b; X = v < b; PUT8(a, r); }   /* 52F4: 532e0020 */
    { cpu->cycles -= 42; PC = !Z ? 0x5318 : 0x52FC; }   /* 52F8: 6600001e */
    return 0x52F8;
}
static u32 run_52FC(void)
{
    { const u32 a = A(6); const u32 v = GET8(a), b = 1u << 0; Z = !(v & b); }   /* 52FC: 08160000 */
    { cpu->cycles -= 22; PC = !(!Z) ? 0x5318 : 0x5304; }   /* 5300: 67000016 */
    return 0x5300;
}
static u32 run_5304(void)
{
    { const u32 v = 0x0u; const u32 to = A(6); PUT8(to, v); }   /* 5304: 1cbc0000 */
    { const u32 v = 0x0u; const u32 to = A(6) + 2; PUT8(to, v); }   /* 5308: 1d7c00000002 */
    { const u32 v = 0x0u; const u32 to = A(6) + 3; PUT8(to, v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 530E: 1d7c00000003 */
    { A(7) -= 4; PUT32(A(7), 0x5318u); cpu->cycles -= 62; PC = 0x560A; }   /* 5314: 610002f4 */
    return 0x5314;
}
static u32 run_5318(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 5318: 4e75 */
    return 0x5318;
}
static u32 run_531A(void)
{
    { const u32 a = A(4) + 3; const u32 v = GET8(a), b = 1; const u32 r = (u8)(v - b); N = r >> 7 & 1; Z = r == 0; V = ((v ^ b) & (v ^ r)) >> 7 & 1; C = v < b; X = v < b; PUT8(a, r); }   /* 531A: 532c0003 */
    { cpu->cycles -= 26; PC = !C ? 0x537E : 0x5322; }   /* 531E: 6400005e */
    return 0x531E;
}
static u32 run_5322(void)
{
    { const u32 v = 0x7u; const u32 to = A(4) + 3; PUT8(to, v); }   /* 5322: 197c00070003 */
    { const u32 v = 0x700u; A(2) = (u32)(s32)(s16)v; }   /* 5328: 347c0700 */
    { const u32 v = 0x100EE0u; A(0) = (u32)(s32)(s32)v; }   /* 532C: 207c00100ee0 */
    { const u32 a = A(2) + 144; A(1) = a; }   /* 5332: 43ea0090 */
    { A(7) -= 4; PUT32(A(7), 0x533Au); cpu->cycles -= 62; PC = 0x571A; }   /* 5336: 610003e2 */
    return 0x5336;
}
static u32 run_533A(void)
{
    { const u32 v = 0x100EE2u; A(0) = (u32)(s32)(s32)v; }   /* 533A: 207c00100ee2 */
    { const u32 a = A(2) + 146; A(1) = a; }   /* 5340: 43ea0092 */
    { A(7) -= 4; PUT32(A(7), 0x5348u); cpu->cycles -= 38; PC = 0x571A; }   /* 5344: 610003d4 */
    return 0x5344;
}
static u32 run_5348(void)
{
    { const u32 v = 0x100ED2u; A(0) = (u32)(s32)(s32)v; }   /* 5348: 207c00100ed2 */
    { const u32 a = A(2) + 148; A(1) = a; }   /* 534E: 43ea0094 */
    { A(7) -= 4; PUT32(A(7), 0x5356u); cpu->cycles -= 38; PC = 0x571A; }   /* 5352: 610003c6 */
    return 0x5352;
}
static u32 run_5356(void)
{
    { const u32 v = (u16)D(0); const u32 to = A(2) + 150; PUT16(to, v); }   /* 5356: 35400096 */
    { const u32 v = 0x100ED4u; A(0) = (u32)(s32)(s32)v; }   /* 535A: 207c00100ed4 */
    { const u32 a = A(2) + 152; A(1) = a; }   /* 5360: 43ea0098 */
    { A(7) -= 4; PUT32(A(7), 0x5368u); cpu->cycles -= 50; PC = 0x571A; }   /* 5364: 610003b4 */
    return 0x5364;
}
static u32 run_5368(void)
{
    { const u32 v = (u16)D(0); const u32 to = A(2) + 154; PUT16(to, v); }   /* 5368: 3540009a */
    { const u32 v = 0x100ED6u; A(0) = (u32)(s32)(s32)v; }   /* 536C: 207c00100ed6 */
    { const u32 a = A(2) + 156; A(1) = a; }   /* 5372: 43ea009c */
    { A(7) -= 4; PUT32(A(7), 0x537Au); cpu->cycles -= 50; PC = 0x571A; }   /* 5376: 610003a2 */
    return 0x5376;
}
static u32 run_537A(void)
{
    { const u32 v = (u16)D(0); const u32 to = A(2) + 158; PUT16(to, v); N = v >> 15 & 1; Z = v == 0; V = 0; C = 0; cpu->cycles -= 12; PC = 0x537E; }   /* 537A: 3540009e */
    return 0x537A;
}
static u32 run_537E(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 537E: 4e75 */
    return 0x537E;
}
static u32 run_5380(void)
{
    { const u32 a = A(4) + 4; const u32 v = GET8(a), b = 1; const u32 r = (u8)(v - b); N = r >> 7 & 1; Z = r == 0; V = ((v ^ b) & (v ^ r)) >> 7 & 1; C = v < b; X = v < b; PUT8(a, r); }   /* 5380: 532c0004 */
    { cpu->cycles -= 26; PC = !C ? 0x53F2 : 0x5388; }   /* 5384: 6400006c */
    return 0x5384;
}
static u32 run_5388(void)
{
    { const u32 v = 0x7u; const u32 to = A(4) + 4; PUT8(to, v); }   /* 5388: 197c00070004 */
    { const u32 v = 0x7000u; A(0) = (u32)(s32)(s32)v; }   /* 538E: 207c00007000 */
    { const u32 b = (u32)(s32)(s32)0x1890u; A(0) += b; }   /* 5394: d1fc00001890 */
    { const u32 v = 0x700u; A(1) = (u32)(s32)(s16)v; }   /* 539A: 327c0700 */
    { const u32 b = (u32)(s32)(s32)0xA0u; A(1) += b; }   /* 539E: d3fc000000a0 */
    { D(0) = 0x0u; }   /* 53A4: 7000 */
    { D(1) = 0x0u; }   /* 53A6: 7200 */
    { D(7) = 0x7u; cpu->cycles -= 80; PC = 0x53AA; }   /* 53A8: 7e07 */
    return 0x53A8;
}
static u32 run_53AA(void)
{
    { A(7) -= 4; PUT32(A(7), 0x53AEu); cpu->cycles -= 18; PC = 0x5736; }   /* 53AA: 6100038a */
    return 0x53AA;
}
static u32 run_53AE(void)
{
    { const u32 b = (u32)(s32)(s32)0x2u; A(0) += b; }   /* 53AE: d1fc00000002 */
    { const u32 b = (u32)(s32)(s32)0x2u; A(1) += b; }   /* 53B4: d3fc00000002 */
    { const u32 v = (u8)D(0), b = 1; const u32 r = (u8)(v + b); N = r >> 7 & 1; V = ((v ^ r) & (b ^ r)) >> 7 & 1; C = r < v; X = r < v; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 53BA: 5200 */
    { cpu->cycles -= 46; PC = 0x53C0; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x53AA; } }   /* 53BC: 51cfffec */
    return 0x53BC;
}
static u32 run_53C0(void)
{
    { const u32 v = 0x480u; A(0) = (u32)(s32)(s16)v; }   /* 53C0: 307c0480 */
    { const u32 a = A(0) + 0; const u32 v = GET8(a), b = 1u << 7; Z = !(v & b); }   /* 53C4: 082800070000 */
    { cpu->cycles -= 34; PC = !(!Z) ? 0x53F2 : 0x53CE; }   /* 53CA: 67000026 */
    return 0x53CA;
}
static u32 run_53CE(void)
{
    { const u32 v = (u8)D(1); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 53CE: 4a01 */
    { cpu->cycles -= 14; PC = !(!Z) ? 0x53F2 : 0x53D4; }   /* 53D0: 67000020 */
    return 0x53D0;
}
static u32 run_53D4(void)
{
    { const u32 v = (u8)D(1); const u32 to = A(0) + 2; PUT8(to, v); }   /* 53D4: 11410002 */
    { const u32 v = 0x1u; const u32 to = A(0) + 1; PUT8(to, v); }   /* 53D8: 117c00010001 */
    { A(1) = 0x100000u; }   /* 53DE: 43f900100000 */
    { const u32 v = 0x20u; const u32 to = A(1) + 1066; PUT16(to, v); }   /* 53E4: 337c0020042a */
    {  }   /* 53EA: 4e71 */
    { const u32 v = 0x20u; const u32 to = A(1) + 1068; PUT16(to, v); N = v >> 15 & 1; Z = v == 0; V = 0; C = 0; cpu->cycles -= 76; PC = 0x53F2; }   /* 53EC: 337c0020042c */
    return 0x53EC;
}
static u32 run_53F2(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 53F2: 4e75 */
    return 0x53F2;
}
static u32 run_53F4(void)
{
    { u32 a = A(7); a -= 4; PUT32(a, A(6)); a -= 4; PUT32(a, A(5)); a -= 4; PUT32(a, A(4)); a -= 4; PUT32(a, A(3)); a -= 4; PUT32(a, A(2)); a -= 4; PUT32(a, A(1)); a -= 4; PUT32(a, A(0)); a -= 4; PUT32(a, D(7)); a -= 4; PUT32(a, D(6)); a -= 4; PUT32(a, D(5)); a -= 4; PUT32(a, D(4)); a -= 4; PUT32(a, D(3)); a -= 4; PUT32(a, D(2)); a -= 4; PUT32(a, D(1)); a -= 4; PUT32(a, D(0)); A(7) = a; }   /* 53F4: 48e7fffe */
    { const u32 v = 0x100401u; A(0) = (u32)(s32)(s32)v; }   /* 53F8: 207c00100401 */
    { const u32 v = GET16(0x7F6u); D(1) = (D(1) & 0xFFFF0000u) | (v); Z = v == 0; }   /* 53FE: 323807f6 */
    { cpu->cycles -= 158; PC = !(!Z) ? 0x5412 : 0x5404; }   /* 5402: 670e */
    return 0x5402;
}
static u32 run_5404(void)
{
    { const u32 v = (u8)D(1); const u32 to = A(0); PUT8(to, v); }   /* 5404: 1081 */
    { const u32 v = (u8)D(1), b = 1; const u32 r = (u8)(v - b); X = v < b; D(1) = (D(1) & 0xFFFFFF00u) | (r); }   /* 5406: 5301 */
    { D(6) = 0x7Fu; cpu->cycles -= 16; PC = 0x540A; }   /* 5408: 7c7f */
    return 0x5408;
}
static u32 run_540A(void)
{
    { cpu->cycles -= 10; PC = 0x540E; if (!(!(1))) { const u32 n = D(6) - 1 & 0xFFFF; D(6) = (D(6) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x540A; } }   /* 540A: 51cefffe */
    return 0x540A;
}
static u32 run_540E(void)
{
    { const u32 v = (u16)D(1); Z = v == 0; }   /* 540E: 4a41 */
    { cpu->cycles -= 10; PC = !Z ? 0x5404 : 0x5412; }   /* 5410: 66f2 */
    return 0x5410;
}
static u32 run_5412(void)
{
    { const u32 v = 0x100000u; A(0) = (u32)(s32)(s32)v; }   /* 5412: 207c00100000 */
    { D(7) = 0x1Fu; cpu->cycles -= 16; PC = 0x541A; }   /* 5418: 7e1f */
    return 0x5418;
}
static u32 run_541A(void)
{
    { const u32 b = 0x1Fu; const u32 a = A(0) + 11; const u32 v = GET8(a); const u32 r = v | b; N = r >> 7 & 1; Z = r == 0; V = 0; C = 0; PUT8(a, r); }   /* 541A: 0028001f000b */
    { const u32 b = (u32)(s32)(s16)0x20u; A(0) += b; }   /* 5420: d0fc0020 */
    { cpu->cycles -= 42; PC = 0x5428; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x541A; } }   /* 5424: 51cffff4 */
    return 0x5424;
}
static u32 run_5428(void)
{
    { u32 a = A(7); D(0) = GET32(a); a += 4; D(1) = GET32(a); a += 4; D(2) = GET32(a); a += 4; D(3) = GET32(a); a += 4; D(4) = GET32(a); a += 4; D(5) = GET32(a); a += 4; D(6) = GET32(a); a += 4; D(7) = GET32(a); a += 4; A(0) = GET32(a); a += 4; A(1) = GET32(a); a += 4; A(2) = GET32(a); a += 4; A(3) = GET32(a); a += 4; A(4) = GET32(a); a += 4; A(5) = GET32(a); a += 4; A(6) = GET32(a); a += 4; A(7) = a; }   /* 5428: 4cdf7fff */
    { cpu->cycles -= 140; PC = GET32(A(7)); A(7) += 4; }   /* 542C: 4e75 */
    return 0x542C;
}
static u32 run_542E(void)
{
    { u32 a = A(7); a -= 4; PUT32(a, A(6)); a -= 4; PUT32(a, A(5)); a -= 4; PUT32(a, A(4)); a -= 4; PUT32(a, A(3)); a -= 4; PUT32(a, A(2)); a -= 4; PUT32(a, A(1)); a -= 4; PUT32(a, A(0)); a -= 4; PUT32(a, D(7)); a -= 4; PUT32(a, D(6)); a -= 4; PUT32(a, D(5)); a -= 4; PUT32(a, D(4)); a -= 4; PUT32(a, D(3)); a -= 4; PUT32(a, D(2)); a -= 4; PUT32(a, D(1)); a -= 4; PUT32(a, D(0)); A(7) = a; }   /* 542E: 48e7fffe */
    { D(7) = 0x7Fu; }   /* 5432: 7e7f */
    { D(1) = 0x0u; }   /* 5434: 7200 */
    { const u32 v = 0x100800u; A(0) = (u32)(s32)(s32)v; cpu->cycles -= 148; PC = 0x543C; }   /* 5436: 207c00100800 */
    return 0x5436;
}
static u32 run_543C(void)
{
    { const u32 v = D(1); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 543C: 20c1 */
    { const u32 v = D(1); const u32 to = A(0); A(0) += 4; PUT32(to, v); }   /* 543E: 20c1 */
    { cpu->cycles -= 34; PC = 0x5444; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x543C; } }   /* 5440: 51cffffa */
    return 0x5440;
}
static u32 run_5444(void)
{
    { D(5) = 0x40u; }   /* 5444: 7a40 */
    { const u32 v = 0xFFFEu; D(7) = (D(7) & 0xFFFF0000u) | (v); }   /* 5446: 3e3cfffe */
    { const u32 v = 0x7000u; A(6) = (u32)(s32)(s32)v; cpu->cycles -= 24; PC = 0x5450; }   /* 544A: 2c7c00007000 */
    return 0x544A;
}
static u32 run_5450(void)
{
    { D(6) = 0x1Fu; cpu->cycles -= 4; PC = 0x5452; }   /* 5450: 7c1f */
    return 0x5450;
}
static u32 run_5452(void)
{
    { const u32 a = A(6) + 4096; A(4) = a; }   /* 5452: 49ee1000 */
    { D(1) = 0x0u; }   /* 5456: 7200 */
    { const u32 a = A(4) + 58; const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 5458: 302c003a */
    { const u32 b = 0xFu; const u32 v = (u16)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 545C: 0240000f */
    { const u32 b = (u16)D(0), v = (u16)D(1); const u32 r = v | b; D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 5460: 8240 */
    { const u32 b = (u32)(s32)(s16)(u16)D(5); A(4) += b; }   /* 5462: d8c5 */
    { cpu->cycles -= 54; PC = 0x5468; if (!(!(1))) { const u32 n = D(6) - 1 & 0xFFFF; D(6) = (D(6) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x5452; } }   /* 5464: 51ceffec */
    return 0x5464;
}
static u32 run_5468(void)
{
    { const u32 v = (u16)D(1); Z = v == 0; }   /* 5468: 4a41 */
    { cpu->cycles -= 10; PC = !(!Z) ? 0x5470 : 0x546C; }   /* 546A: 6704 */
    return 0x546A;
}
static u32 run_546C(void)
{
    { cpu->cycles -= 10; PC = 0x5470; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x5450; } }   /* 546C: 51cfffe2 */
    return 0x546C;
}
static u32 run_5470(void)
{
    { const u32 v = 0xFFFu; D(7) = (D(7) & 0xFFFF0000u) | (v); }   /* 5470: 3e3c0fff */
    { const u32 v = 0x8000u; D(4) = (D(4) & 0xFFFF0000u) | (v); cpu->cycles -= 16; PC = 0x5478; }   /* 5474: 383c8000 */
    return 0x5474;
}
static u32 run_5478(void)
{
    { const u32 v = 0x100EC0u; A(0) = (u32)(s32)(s32)v; }   /* 5478: 207c00100ec0 */
    { D(6) = 0xFu; }   /* 547E: 7c0f */
    { D(5) = 0x0u; cpu->cycles -= 20; PC = 0x5482; }   /* 5480: 7a00 */
    return 0x5480;
}
static u32 run_5482(void)
{
    { const u32 a = A(0); const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); Z = v == 0; }   /* 5482: 3010 */
    { cpu->cycles -= 14; PC = !(!Z) ? 0x549A : 0x5486; }   /* 5484: 6714 */
    return 0x5484;
}
static u32 run_5486(void)
{
    { const u32 b = (u16)D(0), v = (u16)D(5); const u32 r = v | b; D(5) = (D(5) & 0xFFFF0000u) | (r); }   /* 5486: 8a40 */
    { D(1) = 0x1u; }   /* 5488: 7201 */
    { D(2) = 0x0u; }   /* 548A: 7400 */
    { const u32 b = (u16)D(4), v = (u16)D(0); const u32 r = (u16)(v - b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ b) & (v ^ r)) >> 15 & 1; C = v < b; X = v < b; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 548C: 9044 */
    cpu->cycles -= 16; PC = 0x548E; step_any();
    { const u32 b = (u16)D(2), v = (u16)D(2); const u32 r = (u16)(v + b); D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 5490: d442 */
    { const u32 b = (u16)D(2), v = (u16)D(1); const u32 r = (u16)(v - b); D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 5492: 9242 */
    { const u32 b = (u16)D(4), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 5494: d044 */
    { const u32 b = (u16)D(1), v = (u16)D(0); const u32 r = (u16)(v + b); X = r < v; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 5496: d041 */
    { const u32 v = (u16)D(0); const u32 to = A(0); PUT16(to, v); cpu->cycles -= 24; PC = 0x549A; }   /* 5498: 3080 */
    return 0x5498;
}
static u32 run_549A(void)
{
    { A(0) += 2; }   /* 549A: 5448 */
    { cpu->cycles -= 18; PC = 0x54A0; if (!(!(1))) { const u32 n = D(6) - 1 & 0xFFFF; D(6) = (D(6) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x5482; } }   /* 549C: 51ceffe4 */
    return 0x549C;
}
static u32 run_54A0(void)
{
    { const u32 v = (u16)D(5); N = v >> 15 & 1; Z = v == 0; V = 0; C = 0; }   /* 54A0: 4a45 */
    { cpu->cycles -= 10; PC = !(!Z) ? 0x54A8 : 0x54A4; }   /* 54A2: 6704 */
    return 0x54A2;
}
static u32 run_54A4(void)
{
    { cpu->cycles -= 10; PC = 0x54A8; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x5478; } }   /* 54A4: 51cfffd2 */
    return 0x54A4;
}
static u32 run_54A8(void)
{
    { u32 a = A(7); D(0) = GET32(a); a += 4; D(1) = GET32(a); a += 4; D(2) = GET32(a); a += 4; D(3) = GET32(a); a += 4; D(4) = GET32(a); a += 4; D(5) = GET32(a); a += 4; D(6) = GET32(a); a += 4; D(7) = GET32(a); a += 4; A(0) = GET32(a); a += 4; A(1) = GET32(a); a += 4; A(2) = GET32(a); a += 4; A(3) = GET32(a); a += 4; A(4) = GET32(a); a += 4; A(5) = GET32(a); a += 4; A(6) = GET32(a); a += 4; A(7) = a; }   /* 54A8: 4cdf7fff */
    { cpu->cycles -= 140; PC = GET32(A(7)); A(7) += 4; }   /* 54AC: 4e75 */
    return 0x54AC;
}
static u32 run_54AE(void)
{
    { u32 a = A(7); a -= 4; PUT32(a, A(6)); a -= 4; PUT32(a, A(5)); a -= 4; PUT32(a, A(4)); a -= 4; PUT32(a, A(3)); a -= 4; PUT32(a, A(2)); a -= 4; PUT32(a, A(1)); a -= 4; PUT32(a, A(0)); a -= 4; PUT32(a, D(7)); a -= 4; PUT32(a, D(6)); a -= 4; PUT32(a, D(5)); a -= 4; PUT32(a, D(4)); a -= 4; PUT32(a, D(3)); a -= 4; PUT32(a, D(2)); a -= 4; PUT32(a, D(1)); a -= 4; PUT32(a, D(0)); A(7) = a; }   /* 54AE: 48e7fffe */
    { const u32 v = GET16(0x7F6u); D(7) = (D(7) & 0xFFFF0000u) | (v); }   /* 54B2: 3e3807f6 */
    { const u32 v = 0x100401u; A(0) = (u32)(s32)(s32)v; }   /* 54B6: 207c00100401 */
    { D(1) = 0x1u; cpu->cycles -= 156; PC = 0x54BE; }   /* 54BC: 7201 */
    return 0x54BC;
}
static u32 run_54BE(void)
{
    { const u32 v = (u8)D(1); const u32 to = A(0); PUT8(to, v); }   /* 54BE: 1081 */
    { D(6) = 0x7Fu; cpu->cycles -= 12; PC = 0x54C2; }   /* 54C0: 7c7f */
    return 0x54C0;
}
static u32 run_54C2(void)
{
    { cpu->cycles -= 10; PC = 0x54C6; if (!(!(1))) { const u32 n = D(6) - 1 & 0xFFFF; D(6) = (D(6) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x54C2; } }   /* 54C2: 51cefffe */
    return 0x54C2;
}
static u32 run_54C6(void)
{
    { const u32 b = (u16)D(1), v = (u16)D(7); const u32 r = (u16)(v - b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ b) & (v ^ r)) >> 15 & 1; C = v < b; }   /* 54C6: be41 */
    { cpu->cycles -= 10; PC = !(!Z) ? 0x54CE : 0x54CA; }   /* 54C8: 6704 */
    return 0x54C8;
}
static u32 run_54CA(void)
{
    { const u32 v = (u16)D(1), b = 1; const u32 r = (u16)(v + b); X = r < v; D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 54CA: 5241 */
    { cpu->cycles -= 10; PC = 0x54BE; }   /* 54CC: 60f0 */
    return 0x54CC;
}
static u32 run_54CE(void)
{
    { u32 a = A(7); D(0) = GET32(a); a += 4; D(1) = GET32(a); a += 4; D(2) = GET32(a); a += 4; D(3) = GET32(a); a += 4; D(4) = GET32(a); a += 4; D(5) = GET32(a); a += 4; D(6) = GET32(a); a += 4; D(7) = GET32(a); a += 4; A(0) = GET32(a); a += 4; A(1) = GET32(a); a += 4; A(2) = GET32(a); a += 4; A(3) = GET32(a); a += 4; A(4) = GET32(a); a += 4; A(5) = GET32(a); a += 4; A(6) = GET32(a); a += 4; A(7) = a; }   /* 54CE: 4cdf7fff */
    { cpu->cycles -= 140; PC = GET32(A(7)); A(7) += 4; }   /* 54D2: 4e75 */
    return 0x54D2;
}
static u32 run_54D4(void)
{
    { u32 a = A(7); a -= 4; PUT32(a, A(6)); a -= 4; PUT32(a, A(5)); a -= 4; PUT32(a, A(4)); a -= 4; PUT32(a, A(3)); a -= 4; PUT32(a, A(2)); a -= 4; PUT32(a, A(1)); a -= 4; PUT32(a, A(0)); a -= 4; PUT32(a, D(7)); a -= 4; PUT32(a, D(6)); a -= 4; PUT32(a, D(5)); a -= 4; PUT32(a, D(4)); a -= 4; PUT32(a, D(3)); a -= 4; PUT32(a, D(2)); a -= 4; PUT32(a, D(1)); a -= 4; PUT32(a, D(0)); A(7) = a; }   /* 54D4: 48e7fffe */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 54D8: d040 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 54DA: d040 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 54DC: d040 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 54DE: d040 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 54E0: d040 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 54E2: d040 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 54E4: d040 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 54E6: d040 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 54E8: d040 */
    { const u32 v = (u16)D(0); const u32 to = A(6) + 6144; PUT16(to, v); }   /* 54EA: 3d401800 */
    { D(7) = 0xFu; }   /* 54EE: 7e0f */
    { D(5) = 0x0u; cpu->cycles -= 184; PC = 0x54F2; }   /* 54F0: 7a00 */
    return 0x54F0;
}
static u32 run_54F2(void)
{
    { const u32 a = A(6) + 3 + (u32)(s32)(s16)D(5); const u32 v = GET8(a), b = 1u << 6; PUT8(a, v & ~b); }   /* 54F2: 08b600065003 */
    { const u32 b = 0x20u; const u32 v = (u16)D(5); const u32 r = (u16)(v + b); X = r < v; D(5) = (D(5) & 0xFFFF0000u) | (r); }   /* 54F8: 06450020 */
    { cpu->cycles -= 40; PC = 0x5500; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x54F2; } }   /* 54FC: 51cffff4 */
    return 0x54FC;
}
static u32 run_5500(void)
{
    { D(7) = 0x1Fu; }   /* 5500: 7e1f */
    { const u32 v = 0x8000u; A(4) = (u32)(s32)(s32)v; }   /* 5502: 287c00008000 */
    { const u32 v = 0x100000u; A(5) = (u32)(s32)(s32)v; cpu->cycles -= 28; PC = 0x550E; }   /* 5508: 2a7c00100000 */
    return 0x5508;
}
static u32 run_550E(void)
{
    { const u32 a = A(4) + 52; const u32 v = GET8(a); D(6) = (D(6) & 0xFFFFFF00u) | (v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 550E: 1c2c0034 */
    { cpu->cycles -= 22; PC = !(!N) ? 0x554A : 0x5516; }   /* 5512: 6b000036 */
    return 0x5512;
}
static u32 run_5516(void)
{
    { const u32 a = A(4) + 6; const u32 v = GET16(a); D(6) = (D(6) & 0xFFFF0000u) | (v); }   /* 5516: 3c2c0006 */
    { const u32 a = A(6) + 6144; const u32 b = GET16(a), v = (u16)D(6); const u32 r = (u16)(v - b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ b) & (v ^ r)) >> 15 & 1; C = v < b; }   /* 551A: bc6e1800 */
    { cpu->cycles -= 34; PC = !Z ? 0x554A : 0x5522; }   /* 551E: 6600002a */
    return 0x551E;
}
static u32 run_5522(void)
{
    { const u32 a = A(4) + 5; const u32 v = GET8(a), b = 1u << 3; PUT8(a, v & ~b); }   /* 5522: 08ac00030005 */
    { const u32 a = A(4) + 5; const u32 v = GET8(a), b = 1u << 1; PUT8(a, v & ~b); }   /* 5528: 08ac00010005 */
    { const u32 a = A(4) + 0; const u32 v = GET8(a), b = 1u << 6; Z = !(v & b); }   /* 552E: 082c00060000 */
    { cpu->cycles -= 62; PC = !(!Z) ? 0x553A : 0x5536; }   /* 5534: 6704 */
    return 0x5534;
}
static u32 run_5536(void)
{
    { A(7) -= 4; PUT32(A(7), 0x553Au); cpu->cycles -= 18; PC = 0x3DC0; }   /* 5536: 6100e888 */
    return 0x5536;
}
static u32 run_553A(void)
{
    { const u32 a = A(5) + 0; const u32 v = GET8(a); D(5) = (D(5) & 0xFFFFFF00u) | (v); }   /* 553A: 1a2d0000 */
    { const u32 b = 0x7u; const u32 v = (u8)D(5); const u32 r = v & b; D(5) = (D(5) & 0xFFFFFF00u) | (r); }   /* 553E: 02050007 */
    { const u32 b = 0x10u; const u32 v = (u8)D(5); const u32 r = v | b; D(5) = (D(5) & 0xFFFFFF00u) | (r); }   /* 5542: 00050010 */
    { const u32 v = (u8)D(5); const u32 to = A(5) + 0; PUT8(to, v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; cpu->cycles -= 40; PC = 0x554A; }   /* 5546: 1b450000 */
    return 0x5546;
}
static u32 run_554A(void)
{
    { const u32 b = (u32)(s32)(s16)0x40u; A(4) += b; }   /* 554A: d8fc0040 */
    { const u32 b = (u32)(s32)(s16)0x20u; A(5) += b; }   /* 554E: dafc0020 */
    { cpu->cycles -= 34; PC = 0x5556; if (!(!(1))) { const u32 n = D(7) - 1 & 0xFFFF; D(7) = (D(7) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x550E; } }   /* 5552: 51cfffba */
    return 0x5552;
}
static u32 run_5556(void)
{
    { u32 a = A(7); D(0) = GET32(a); a += 4; D(1) = GET32(a); a += 4; D(2) = GET32(a); a += 4; D(3) = GET32(a); a += 4; D(4) = GET32(a); a += 4; D(5) = GET32(a); a += 4; D(6) = GET32(a); a += 4; D(7) = GET32(a); a += 4; A(0) = GET32(a); a += 4; A(1) = GET32(a); a += 4; A(2) = GET32(a); a += 4; A(3) = GET32(a); a += 4; A(4) = GET32(a); a += 4; A(5) = GET32(a); a += 4; A(6) = GET32(a); a += 4; A(7) = a; }   /* 5556: 4cdf7fff */
    { cpu->cycles -= 140; PC = GET32(A(7)); A(7) += 4; }   /* 555A: 4e75 */
    return 0x555A;
}
static u32 run_555C(void)
{
    { const u32 v = 0x9800u; A(4) = (u32)(s32)(s32)v; }   /* 555C: 287c00009800 */
    { const u32 v = 0x9C00u; A(5) = (u32)(s32)(s32)v; }   /* 5562: 2a7c00009c00 */
    { const u32 v = 0x9900u; A(6) = (u32)(s32)(s32)v; }   /* 5568: 2c7c00009900 */
    { cpu->cycles -= 48; PC = GET32(A(7)); A(7) += 4; }   /* 556E: 4e75 */
    return 0x556E;
}
static u32 run_5570(void)
{
    { u32 a = A(7); a -= 4; PUT32(a, A(5)); a -= 4; PUT32(a, D(6)); A(7) = a; }   /* 5570: 48e70204 */
    { const u32 v = 0x1Fu; D(6) = (D(6) & 0xFFFF0000u) | (v); N = v >> 15 & 1; V = 0; C = 0; cpu->cycles -= 32; PC = 0x5578; }   /* 5574: 3c3c001f */
    return 0x5574;
}
static u32 run_5578(void)
{
    { const u32 a = A(5); const u32 v = GET8(a), b = 1u << 7; Z = !(v & b); }   /* 5578: 08150007 */
    { cpu->cycles -= 22; PC = !(!Z) ? 0x55B2 : 0x5580; }   /* 557C: 67000034 */
    return 0x557C;
}
static u32 run_5580(void)
{
    { const u32 a = A(5) + 8; const u32 b = (u32)(s32)(s32)GET32(a); const u32 v = A(6); const u32 r = (u32)(v - b); N = r >> 31 & 1; Z = r == 0; V = ((v ^ b) & (v ^ r)) >> 31 & 1; C = v < b; }   /* 5580: bded0008 */
    { cpu->cycles -= 30; PC = !Z ? 0x55B2 : 0x5588; }   /* 5584: 6600002c */
    return 0x5584;
}
static u32 run_5588(void)
{
    { const u32 v = (u8)D(7); Z = v == 0; }   /* 5588: 4a07 */
    { cpu->cycles -= 14; PC = !(!Z) ? 0x5592 : 0x558E; }   /* 558A: 67000006 */
    return 0x558A;
}
static u32 run_558E(void)
{
    { const u32 a = A(5); const u32 v = GET8(a), b = 1u << 7; PUT8(a, v & ~b); cpu->cycles -= 16; PC = 0x5592; }   /* 558E: 08950007 */
    return 0x558E;
}
static u32 run_5592(void)
{
    { const u32 a = A(5) + 1; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 5592: 102d0001 */
    { const u32 a = A(5) + 2; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 5596: 122d0002 */
    { const u32 a = A(5) + 3; const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 559A: 142d0003 */
    { const u32 a = A(5) + 0; const u32 v = GET8(a); D(3) = (D(3) & 0xFFFFFF00u) | (v); }   /* 559E: 162d0000 */
    { const u32 b = 0x1u; const u32 v = (u8)D(3); const u32 r = v & b; D(3) = (D(3) & 0xFFFFFF00u) | (r); }   /* 55A2: 02030001 */
    { const u32 b = 0xFu; const u32 v = (u8)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 55A6: 0200000f */
    { const u32 b = 0x80u; const u32 v = (u8)D(0); const u32 r = v | b; N = r >> 7 & 1; Z = r == 0; V = 0; C = 0; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 55AA: 00000080 */
    { A(7) -= 4; PUT32(A(7), 0x55B2u); cpu->cycles -= 90; PC = 0x56A8; }   /* 55AE: 610000f8 */
    return 0x55AE;
}
static u32 run_55B2(void)
{
    { const u32 b = (u32)(s32)(s32)0xCu; A(5) += b; }   /* 55B2: dbfc0000000c */
    { cpu->cycles -= 26; PC = 0x55BC; if (!(!(1))) { const u32 n = D(6) - 1 & 0xFFFF; D(6) = (D(6) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x5578; } }   /* 55B8: 51ceffbe */
    return 0x55B8;
}
static u32 run_55BC(void)
{
    { u32 a = A(7); D(6) = GET32(a); a += 4; A(5) = GET32(a); a += 4; A(7) = a; }   /* 55BC: 4cdf2040 */
    { cpu->cycles -= 36; PC = GET32(A(7)); A(7) += 4; }   /* 55C0: 4e75 */
    return 0x55C0;
}
static u32 run_560A(void)
{
    { u32 a = A(7); a -= 4; PUT32(a, A(0)); a -= 4; PUT32(a, D(2)); a -= 4; PUT32(a, D(0)); A(7) = a; }   /* 560A: 48e7a080 */
    { const u32 v = 0x780u; A(0) = (u32)(s32)(s16)v; }   /* 560E: 307c0780 */
    { const u32 a = A(6) + 2; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 5612: 102e0002 */
    { D(2) = 0x0u; }   /* 5616: 7400 */
    { const u32 a = A(6) + 1; const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 5618: 142e0001 */
    { const u32 b = (u16)D(2), v = (u16)D(2); const u32 r = (u16)(v + b); X = r < v; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 561C: d442 */
    { const u32 v = (u8)D(0); const u32 to = A(0) + 0 + (u32)(s32)(s16)D(2); PUT8(to, v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 561E: 11802000 */
    { u32 a = A(7); D(0) = GET32(a); a += 4; D(2) = GET32(a); a += 4; A(0) = GET32(a); a += 4; A(7) = a; }   /* 5622: 4cdf0105 */
    { cpu->cycles -= 130; PC = GET32(A(7)); A(7) += 4; }   /* 5626: 4e75 */
    return 0x5626;
}
static u32 run_5628(void)
{
    { u32 a = A(7); a -= 4; PUT32(a, A(0)); a -= 4; PUT32(a, D(2)); a -= 4; PUT32(a, D(0)); A(7) = a; }   /* 5628: 48e7a080 */
    { const u32 v = 0x781u; A(0) = (u32)(s32)(s16)v; }   /* 562C: 307c0781 */
    { const u32 a = A(6) + 3; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 5630: 102e0003 */
    { D(2) = 0x0u; }   /* 5634: 7400 */
    { const u32 a = A(6) + 1; const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 5636: 142e0001 */
    { const u32 b = (u16)D(2), v = (u16)D(2); const u32 r = (u16)(v + b); X = r < v; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 563A: d442 */
    { const u32 v = (u8)D(0); const u32 to = A(0) + 0 + (u32)(s32)(s16)D(2); PUT8(to, v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 563C: 11802000 */
    { u32 a = A(7); D(0) = GET32(a); a += 4; D(2) = GET32(a); a += 4; A(0) = GET32(a); a += 4; A(7) = a; }   /* 5640: 4cdf0105 */
    { cpu->cycles -= 130; PC = GET32(A(7)); A(7) += 4; }   /* 5644: 4e75 */
    return 0x5644;
}
static u32 run_5646(void)
{
    { u32 a = A(7); a -= 4; PUT32(a, A(0)); a -= 4; PUT32(a, D(1)); A(7) = a; }   /* 5646: 48e74080 */
    { D(1) = 0x0u; }   /* 564A: 7200 */
    { const u32 a = A(6) + 6144; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 564C: 122e1800 */
    { const u32 v = 0x781u; A(0) = (u32)(s32)(s16)v; }   /* 5650: 307c0781 */
    { const u32 v = (u8)D(0); const u32 to = A(0) + 0 + (u32)(s32)(s16)D(1); PUT8(to, v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 5654: 11801000 */
    { u32 a = A(7); D(1) = GET32(a); a += 4; A(0) = GET32(a); a += 4; A(7) = a; }   /* 5658: 4cdf0102 */
    { cpu->cycles -= 98; PC = GET32(A(7)); A(7) += 4; }   /* 565C: 4e75 */
    return 0x565C;
}
static u32 run_565E(void)
{
    { u32 a = A(7); a -= 4; PUT32(a, A(5)); a -= 4; PUT32(a, D(7)); A(7) = a; }   /* 565E: 48e70104 */
    { D(7) = 0x20u; N = 0x20u >> 7 & 1; Z = 0x20u == 0; V = 0; C = 0; }   /* 5662: 7e20 */
    cpu->cycles -= 28; PC = 0x5664; step_any();
    return 0x5664;
}
static u32 run_5668(void)
{
    cpu->cycles -= 0; PC = 0x5668; step_any();
    return 0x5668;
}
static u32 run_566A(void)
{
    { const u32 a = A(5); const u32 v = GET8(a), b = 1u << 7; Z = !(v & b); }   /* 566A: 08150007 */
    { cpu->cycles -= 22; PC = !(!Z) ? 0x5688 : 0x5672; }   /* 566E: 67000018 */
    return 0x566E;
}
static u32 run_5672(void)
{
    { const u32 b = (u32)(s32)(s32)0xCu; A(5) += b; }   /* 5672: dbfc0000000c */
    { const u32 v = (u8)D(7), b = 1; const u32 r = (u8)(v - b); N = r >> 7 & 1; Z = r == 0; V = ((v ^ b) & (v ^ r)) >> 7 & 1; C = v < b; X = v < b; D(7) = (D(7) & 0xFFFFFF00u) | (r); }   /* 5678: 5307 */
    { cpu->cycles -= 26; PC = !Z ? 0x566A : 0x567C; }   /* 567A: 66ee */
    return 0x567A;
}
static u32 run_567C(void)
{
    cpu->cycles -= 0; PC = 0x567C; step_any();
    return 0x567C;
}
static u32 run_5680(void)
{
    cpu->cycles -= 0; PC = 0x5680; step_any();
    return 0x5680;
}
static u32 run_5682(void)
{
    { u32 a = A(7); D(7) = GET32(a); a += 4; A(5) = GET32(a); a += 4; A(7) = a; }   /* 5682: 4cdf2080 */
    { cpu->cycles -= 36; PC = GET32(A(7)); A(7) += 4; }   /* 5686: 4e75 */
    return 0x5686;
}
static u32 run_5688(void)
{
    { const u32 v = (u8)D(0); const u32 to = A(5) + 1; PUT8(to, v); }   /* 5688: 1b400001 */
    { const u32 v = (u8)D(1); const u32 to = A(5) + 2; PUT8(to, v); }   /* 568C: 1b410002 */
    { const u32 v = (u8)D(2); const u32 to = A(5) + 3; PUT8(to, v); }   /* 5690: 1b420003 */
    { const u32 v = (u8)D(3); const u32 to = A(5) + 0; PUT8(to, v); }   /* 5694: 1b430000 */
    { const u32 v = D(4); const u32 to = A(5) + 4; PUT32(to, v); }   /* 5698: 2b440004 */
    { const u32 v = A(6); const u32 to = A(5) + 8; PUT32(to, v); }   /* 569C: 2b4e0008 */
    { const u32 a = A(5); const u32 v = GET8(a), b = 1u << 7; PUT8(a, v | b); }   /* 56A0: 08d50007 */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = v | b; N = r >> 15 & 1; Z = r == 0; V = 0; C = 0; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 56A4: 8040 */
    { cpu->cycles -= 106; PC = 0x5680; }   /* 56A6: 60d8 */
    return 0x56A6;
}
static u32 run_56A8(void)
{
    { u32 a = A(7); a -= 4; PUT32(a, D(7)); a -= 4; PUT32(a, D(6)); a -= 4; PUT32(a, D(5)); A(7) = a; }   /* 56A8: 48e70700 */
    { const u32 v = 0x7000u; A(0) = (u32)(s32)(s32)v; }   /* 56AC: 207c00007000 */
    { const u32 a = A(0) + 6208; A(1) = a; }   /* 56B2: 43e81840 */
    { const u32 a = A(0) + 6656; A(2) = a; }   /* 56B6: 45e81a00 */
    { const u32 v = (u8)D(0); D(5) = (D(5) & 0xFFFFFF00u) | (v); }   /* 56BA: 1a00 */
    { const u32 v = (u8)D(0); D(6) = (D(6) & 0xFFFFFF00u) | (v); }   /* 56BC: 1c00 */
    { const u32 b = 0xF0u; const u32 v = (u8)D(0); const u32 r = v & b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 56BE: 020000f0 */
    { const u32 b = 0x90u; const u32 v = (u8)D(0); const u32 r = (u8)(v - b); Z = r == 0; }   /* 56C2: 0c000090 */
    { cpu->cycles -= 94; PC = !Z ? 0x56E2 : 0x56CA; }   /* 56C6: 6600001a */
    return 0x56C6;
}
static u32 run_56CA(void)
{
    { const u32 a = A(6) + 34; const u32 v = GET8(a); D(7) = (D(7) & 0xFFFFFF00u) | (v); }   /* 56CA: 1e2e0022 */
    { const u32 a = A(6); const u32 v = GET8(a), b = 1u << 4; Z = !(v & b); }   /* 56CE: 08160004 */
    { cpu->cycles -= 34; PC = !(!Z) ? 0x56DA : 0x56D6; }   /* 56D2: 67000006 */
    return 0x56D2;
}
static u32 run_56D6(void)
{
    { const u32 a = A(6) + 36; const u32 v = GET8(a); D(7) = (D(7) & 0xFFFFFF00u) | (v); cpu->cycles -= 12; PC = 0x56DA; }   /* 56D6: 1e2e0024 */
    return 0x56D6;
}
static u32 run_56DA(void)
{
    { const u32 b = (u8)D(7), v = (u8)D(2); const u32 r = (u8)(v - b); C = v < b; D(2) = (D(2) & 0xFFFFFF00u) | (r); }   /* 56DA: 9407 */
    { cpu->cycles -= 14; PC = !C ? 0x56E2 : 0x56E0; }   /* 56DC: 64000004 */
    return 0x56DC;
}
static u32 run_56E0(void)
{
    { D(2) = (D(2) & 0xFFFFFF00u) | (0); cpu->cycles -= 4; PC = 0x56E2; }   /* 56E0: 4202 */
    return 0x56E0;
}
static u32 run_56E2(void)
{
    { const u32 v = (u8)D(5); const u32 r = v >> 4, c = v >> 3 & 1; D(5) = (D(5) & 0xFFFFFF00u) | (r); }   /* 56E2: e80d */
    { const u32 b = 0x7u; const u32 v = (u8)D(5); const u32 r = v & b; D(5) = (D(5) & 0xFFFFFF00u) | (r); }   /* 56E4: 02050007 */
    { const u32 b = 0xFu; const u32 v = (u8)D(6); const u32 r = v & b; D(6) = (D(6) & 0xFFFFFF00u) | (r); }   /* 56E8: 0206000f */
    { const u32 v = (u8)D(3); const u32 r = (u8)(v << 4), c = v >> 4 & 1; D(3) = (D(3) & 0xFFFFFF00u) | (r); }   /* 56EC: e90b */
    { const u32 b = (u8)D(3), v = (u8)D(6); const u32 r = v | b; D(6) = (D(6) & 0xFFFFFF00u) | (r); }   /* 56EE: 8c03 */
    { const u32 a = A(6) + 1; const u32 v = GET8(a); D(7) = (D(7) & 0xFFFFFF00u) | (v); }   /* 56F0: 1e2e0001 */
    { const u32 v = (u8)D(7); const u32 r = (u8)(v << 5), c = v >> 3 & 1; X = c; D(7) = (D(7) & 0xFFFFFF00u) | (r); }   /* 56F4: eb0f */
    { const u32 b = (u8)D(7), v = (u8)D(6); const u32 r = v | b; D(6) = (D(6) & 0xFFFFFF00u) | (r); }   /* 56F6: 8c07 */
    { D(7) = 0; N = 0u >> 31 & 1; Z = 0u == 0; V = 0; C = 0; }   /* 56F8: 4287 */
    cpu->cycles -= 84; PC = 0x56FA; step_any();
    cpu->cycles -= 0; PC = 0x56FC; step_any();
    return 0x56FC;
}
static u32 run_5700(void)
{
    { const u32 a = A(1); const u32 v = GET8(a); D(7) = (D(7) & 0xFFFFFF00u) | (v); }   /* 5700: 1e11 */
    { const u32 a = A(1); const u32 v = GET8(a), b = 1; const u32 r = (u8)(v + b); PUT8(a, r); }   /* 5702: 5211 */
    { const u32 b = (u16)D(7), v = (u16)D(7); const u32 r = (u16)(v + b); D(7) = (D(7) & 0xFFFF0000u) | (r); }   /* 5704: de47 */
    { const u32 b = (u16)D(7), v = (u16)D(7); const u32 r = (u16)(v + b); X = r < v; D(7) = (D(7) & 0xFFFF0000u) | (r); }   /* 5706: de47 */
    { const u32 b = (u32)(s32)(s32)D(7); A(2) += b; }   /* 5708: d5c7 */
    { const u32 v = (u8)D(5); const u32 to = A(2); A(2) += 1; PUT8(to, v); }   /* 570A: 14c5 */
    { const u32 v = (u8)D(6); const u32 to = A(2); A(2) += 1; PUT8(to, v); }   /* 570C: 14c6 */
    { const u32 v = (u8)D(1); const u32 to = A(2); A(2) += 1; PUT8(to, v); }   /* 570E: 14c1 */
    { const u32 v = (u8)D(2); const u32 to = A(2); A(2) += 1; PUT8(to, v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 5710: 14c2 */
    cpu->cycles -= 68; PC = 0x5712; step_any();
    return 0x5712;
}
static u32 run_5714(void)
{
    { u32 a = A(7); D(5) = GET32(a); a += 4; D(6) = GET32(a); a += 4; D(7) = GET32(a); a += 4; A(7) = a; }   /* 5714: 4cdf00e0 */
    { cpu->cycles -= 44; PC = GET32(A(7)); A(7) += 4; }   /* 5718: 4e75 */
    return 0x5718;
}
static u32 run_571A(void)
{
    { u32 a = A(7); a -= 4; PUT32(a, D(1)); A(7) = a; }   /* 571A: 48e74000 */
    { const u32 a = A(0); const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 571E: 3010 */
    { const u32 v = (u16)D(0); N = v >> 15 & 1; }   /* 5720: 4a40 */
    { cpu->cycles -= 38; PC = !N ? 0x5728 : 0x5726; }   /* 5722: 6a000004 */
    return 0x5722;
}
static u32 run_5726(void)
{
    { const u32 v = (u16)D(0); const u32 none = 0; const u32 r = (u16)(none - v); D(0) = (D(0) & 0xFFFF0000u) | (r); cpu->cycles -= 4; PC = 0x5728; }   /* 5726: 4440 */
    return 0x5726;
}
static u32 run_5728(void)
{
    { const u32 a = A(1); const u32 v = GET16(a); D(1) = (D(1) & 0xFFFF0000u) | (v); }   /* 5728: 3211 */
    { const u32 b = (u16)D(1), v = (u16)D(0); const u32 r = (u16)(v + b); D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 572A: d041 */
    { const u32 v = (u16)D(0); const u32 r = v >> 1, c = v >> 0 & 1; X = c; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 572C: e248 */
    { const u32 v = (u16)D(0); const u32 to = A(1); PUT16(to, v); N = v >> 15 & 1; Z = v == 0; V = 0; C = 0; }   /* 572E: 3280 */
    { u32 a = A(7); D(1) = GET32(a); a += 4; A(7) = a; }   /* 5730: 4cdf0002 */
    { cpu->cycles -= 56; PC = GET32(A(7)); A(7) += 4; }   /* 5734: 4e75 */
    return 0x5734;
}
static u32 run_5736(void)
{
    { const u32 a = A(0); const u32 v = GET8(a), b = 1u << 7; Z = !(v & b); }   /* 5736: 08100007 */
    { cpu->cycles -= 22; PC = !Z ? 0x5744 : 0x573E; }   /* 573A: 66000008 */
    return 0x573A;
}
static u32 run_573E(void)
{
    { const u32 v = 0x0u; const u32 to = A(1); PUT8(to, v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; cpu->cycles -= 12; PC = 0x5742; }   /* 573E: 12bc0000 */
    return 0x573E;
}
static u32 run_5742(void)
{
    { cpu->cycles -= 12; PC = GET32(A(7)); A(7) += 4; }   /* 5742: 4e75 */
    return 0x5742;
}
static u32 run_5744(void)
{
    { const u32 v = 0x100408u; A(2) = (u32)(s32)(s32)v; }   /* 5744: 247c00100408 */
    { const u32 a = A(0); const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 574A: 1410 */
    { const u32 b = 0x1Fu; const u32 v = (u8)D(2); const u32 r = v & b; D(2) = (D(2) & 0xFFFFFF00u) | (r); }   /* 574C: 0202001f */
    { const u32 v = (u16)D(2); const u32 r = (u16)(v << 8), c = v >> 8 & 1; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 5750: e14a */
    { const u32 v = (u16)D(2); const u32 r = (u16)(v << 3), c = v >> 13 & 1; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 5752: e74a */
    { const u32 v = (u16)D(2); const u32 to = A(2); PUT16(to, v); }   /* 5754: 3482 */
    { const u32 v = 0xEu; D(2) = (D(2) & 0xFFFF0000u) | (v); cpu->cycles -= 78; PC = 0x575A; }   /* 5756: 343c000e */
    return 0x5756;
}
static u32 run_575A(void)
{
    {  }   /* 575A: 4e71 */
    { cpu->cycles -= 14; PC = 0x5760; if (!(!(1))) { const u32 n = D(2) - 1 & 0xFFFF; D(2) = (D(2) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x575A; } }   /* 575C: 51cafffc */
    return 0x575C;
}
static u32 run_5760(void)
{
    { const u32 a = A(2); const u32 v = GET16(a); D(2) = (D(2) & 0xFFFF0000u) | (v); }   /* 5760: 3412 */
    { const u32 v = (u16)D(2); const u32 r = v >> 7, c = v >> 6 & 1; X = c; D(2) = (D(2) & 0xFFFF0000u) | (r); }   /* 5762: ee4a */
    { const u32 b = 0xFu; const u32 v = (u8)D(2); const u32 r = v & b; D(2) = (D(2) & 0xFFFFFF00u) | (r); }   /* 5764: 0202000f */
    { const u32 a = A(1); const u32 b = GET8(a), v = (u8)D(2); const u32 r = (u8)(v - b); N = r >> 7 & 1; Z = r == 0; V = ((v ^ b) & (v ^ r)) >> 7 & 1; C = v < b; }   /* 5768: b411 */
    { cpu->cycles -= 50; PC = !(!Z) ? 0x5742 : 0x576C; }   /* 576A: 67d6 */
    return 0x576A;
}
static u32 run_576C(void)
{
    { const u32 v = (u8)D(2); const u32 to = A(1); PUT8(to, v); N = v >> 7 & 1; V = 0; C = 0; }   /* 576C: 1282 */
    { const u32 v = D(1), b = 1u << (D(0) & 31); Z = !(v & b); D(1) = v | b; }   /* 576E: 01c1 */
    { cpu->cycles -= 18; PC = 0x5742; }   /* 5770: 60d0 */
    return 0x5770;
}
static u32 run_579A(void)
{
    { const u32 v = (u16)D(1); const u32 r = (u16)(v << 5), c = v >> 11 & 1; D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 579A: eb49 */
    { const u32 a = 0x579Eu + 94 + (u32)(s32)(s16)D(1); A(1) = a; }   /* 579C: 43fb105e */
    { const u32 b = (u16)D(0), v = (u16)D(0); const u32 r = (u16)(v + b); Z = r == 0; X = r < v; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 57A0: d040 */
    { cpu->cycles -= 40; PC = !Z ? 0x5B08 : 0x57A6; }   /* 57A2: 66000364 */
    return 0x57A2;
}
static u32 run_57A6(void)
{
    { const u32 a = A(1); const u32 v = GET32(a); A(0) = (u32)(s32)(s32)v; cpu->cycles -= 12; PC = 0x57A8; }   /* 57A6: 2051 */
    return 0x57A6;
}
static u32 run_57A8(void)
{
    { D(0) = 0x0u; }   /* 57A8: 7000 */
    { D(1) = 0x0u; }   /* 57AA: 7200 */
    { D(2) = 0x0u; }   /* 57AC: 7400 */
    { D(3) = 0x0u; }   /* 57AE: 7600 */
    { D(4) = 0x0u; }   /* 57B0: 7800 */
    { D(5) = 0x0u; }   /* 57B2: 7a00 */
    { D(6) = 0x0u; cpu->cycles -= 28; PC = 0x57B6; }   /* 57B4: 7c00 */
    return 0x57B4;
}
static u32 run_57B6(void)
{
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 57B6: 1418 */
    { const u32 b = 0x7Fu; const u32 v = (u8)D(2); const u32 r = (u8)(v - b); Z = r == 0; C = v < b; }   /* 57B8: 0c02007f */
    { cpu->cycles -= 26; PC = !C && !Z ? 0x5928 : 0x57C0; }   /* 57BC: 6200016a */
    return 0x57BC;
}
static u32 run_57C0(void)
{
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(4) = (D(4) & 0xFFFFFF00u) | (v); }   /* 57C0: 1818 */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(5) = (D(5) & 0xFFFFFF00u) | (v); }   /* 57C2: 1a18 */
    { const u32 v = D(2); D(7) = v; }   /* 57C4: 2e02 */
    { const u32 b = (u16)D(7), v = (u16)D(7); const u32 r = (u16)(v + b); D(7) = (D(7) & 0xFFFF0000u) | (r); }   /* 57C6: de47 */
    { const u32 b = (u16)D(7), v = (u16)D(7); const u32 r = (u16)(v + b); D(7) = (D(7) & 0xFFFF0000u) | (r); }   /* 57C8: de47 */
    { const u32 v = (u16)D(7); D(3) = (D(3) & 0xFFFF0000u) | (v); }   /* 57CA: 3607 */
    { const u32 b = 0xFFu; const u32 v = (u16)D(7); const u32 r = v & b; D(7) = (D(7) & 0xFFFF0000u) | (r); }   /* 57CC: 024700ff */
    { const u32 b = (u16)D(7), v = (u16)D(7); const u32 r = (u16)(v + b); D(7) = (D(7) & 0xFFFF0000u) | (r); }   /* 57D0: de47 */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(3) = (D(3) & 0xFFFFFF00u) | (v); }   /* 57D2: 1618 */
    { const u32 b = D(3), v = D(6); const u32 r = (u32)(v + b); D(6) = r; }   /* 57D4: dc83 */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(7) = (D(7) & 0xFFFFFF00u) | (v); }   /* 57D6: 1e18 */
    { const u32 b = D(7), v = D(1); const u32 r = (u32)(v + b); D(1) = r; }   /* 57D8: d287 */
    { const u32 b = 0x1Fu; const u32 v = (u8)D(2); const u32 r = v & b; D(2) = (D(2) & 0xFFFFFF00u) | (r); }   /* 57DA: 0202001f */
    { const u32 v = 0x90u; D(3) = (D(3) & 0xFFFF0000u) | (v); cpu->cycles -= 84; PC = 0x57E2; }   /* 57DE: 363c0090 */
    return 0x57DE;
}
static u32 run_57E2(void)
{
    { const u32 a = A(1) + 24; const u32 b = GET16(a), v = (u16)D(0); const u32 r = (u16)(v - b); Z = r == 0; }   /* 57E2: b0690018 */
    { cpu->cycles -= 22; PC = !Z ? 0x58FC : 0x57EA; }   /* 57E6: 66000114 */
    return 0x57E6;
}
static u32 run_57EA(void)
{
    { const u32 v = A(0); const u32 to = A(1); PUT32(to, v); }   /* 57EA: 2288 */
    { const u32 v = D(0); D(7) = v; }   /* 57EC: 2e00 */
    { const u32 v = (u8)D(2); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 57EE: 1002 */
    { const u32 v = (u16)D(0); const u32 r = (u16)(v << 8), c = v >> 8 & 1; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 57F0: e148 */
    { const u32 b = D(7), v = D(0); const u32 r = (u32)(v + b); D(0) = r; }   /* 57F2: d087 */
    { const u32 v = D(6); D(2) = v; }   /* 57F4: 2406 */
    { const u32 v = D(4) << 16 | D(4) >> 16; D(4) = v; }   /* 57F6: 4844 */
    { const u32 b = (u8)D(5), v = (u8)D(4); const u32 r = (u8)(v + b); N = r >> 7 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 7 & 1; C = r < v; X = r < v; D(4) = (D(4) & 0xFFFFFF00u) | (r); }   /* 57F8: d805 */
    { cpu->cycles -= 70; PC = GET32(A(7)); A(7) += 4; }   /* 57FA: 4e75 */
    return 0x57FA;
}
static u32 run_58FC(void)
{
    { const u32 a = A(1) + 24; const u32 v = GET8(a), b = 1; const u32 r = (u8)(v - b); Z = r == 0; PUT8(a, r); }   /* 58FC: 53290018 */
    { cpu->cycles -= 22; PC = !Z ? 0x5916 : 0x5902; }   /* 5900: 6614 */
    return 0x5900;
}
static u32 run_5902(void)
{
    { const u32 a = A(1) + 8; const u32 v = GET32(a); const u32 to = A(1); PUT32(to, v); }   /* 5902: 22a90008 */
    { const u32 v = D(0); D(7) = v; }   /* 5906: 2e00 */
    { const u32 v = (u8)D(2); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 5908: 1002 */
    { const u32 v = (u16)D(0); const u32 r = (u16)(v << 8), c = v >> 8 & 1; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 590A: e148 */
    { const u32 b = D(7), v = D(0); const u32 r = (u32)(v + b); D(0) = r; }   /* 590C: d087 */
    { const u32 v = D(6); D(2) = v; }   /* 590E: 2406 */
    { const u32 v = D(4) << 16 | D(4) >> 16; D(4) = v; }   /* 5910: 4844 */
    { const u32 b = (u8)D(5), v = (u8)D(4); const u32 r = (u8)(v + b); N = r >> 7 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 7 & 1; C = r < v; X = r < v; D(4) = (D(4) & 0xFFFFFF00u) | (r); }   /* 5912: d805 */
    { cpu->cycles -= 82; PC = GET32(A(7)); A(7) += 4; }   /* 5914: 4e75 */
    return 0x5914;
}
static u32 run_5916(void)
{
    { const u32 v = A(0); const u32 to = A(1); PUT32(to, v); cpu->cycles -= 12; PC = 0x5918; }   /* 5916: 2288 */
    return 0x5916;
}
static u32 run_5918(void)
{
    { const u32 v = D(0); D(7) = v; }   /* 5918: 2e00 */
    { const u32 v = (u8)D(2); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 591A: 1002 */
    { const u32 v = (u16)D(0); const u32 r = (u16)(v << 8), c = v >> 8 & 1; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 591C: e148 */
    { const u32 b = D(7), v = D(0); const u32 r = (u32)(v + b); D(0) = r; }   /* 591E: d087 */
    { const u32 v = D(6); D(2) = v; }   /* 5920: 2406 */
    { const u32 v = D(4) << 16 | D(4) >> 16; D(4) = v; }   /* 5922: 4844 */
    { const u32 b = (u8)D(5), v = (u8)D(4); const u32 r = (u8)(v + b); N = r >> 7 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 7 & 1; C = r < v; X = r < v; D(4) = (D(4) & 0xFFFFFF00u) | (r); }   /* 5924: d805 */
    { cpu->cycles -= 58; PC = GET32(A(7)); A(7) += 4; }   /* 5926: 4e75 */
    return 0x5926;
}
static u32 run_5928(void)
{
    { const u32 v = D(2); D(7) = v; }   /* 5928: 2e02 */
    { const u32 b = 0x80u; const u32 v = (u16)D(7); const u32 r = (u16)(v - b); D(7) = (D(7) & 0xFFFF0000u) | (r); }   /* 592A: 04470080 */
    { const u32 b = (u16)D(7), v = (u16)D(7); const u32 r = (u16)(v + b); X = r < v; D(7) = (D(7) & 0xFFFF0000u) | (r); }   /* 592E: de47 */
    { const u32 a = 0x5932u + 6 + (u32)(s32)(s16)D(7); const u32 v = GET16(a); D(3) = (D(3) & 0xFFFF0000u) | (v); N = v >> 15 & 1; Z = v == 0; V = 0; C = 0; }   /* 5930: 363b7006 */
    { const u32 a = 0x5936u + 2 + (u32)(s32)(s16)D(3); cpu->cycles -= 40; PC = a; }   /* 5934: 4efb3002 */
    return 0x5934;
}
static u32 run_5A38(void)
{
    { D(7) = 0x0u; }   /* 5A38: 7e00 */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(7) = (D(7) & 0xFFFFFF00u) | (v); }   /* 5A3A: 1e18 */
    { const u32 v = (u16)D(7); const u32 r = (u16)(v << 8), c = v >> 8 & 1; D(7) = (D(7) & 0xFFFF0000u) | (r); }   /* 5A3C: e14f */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(7) = (D(7) & 0xFFFFFF00u) | (v); }   /* 5A3E: 1e18 */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); const u32 to = A(1) + 24; PUT8(to, v); }   /* 5A40: 13580018 */
    { const u32 v = A(0); const u32 to = A(1) + 8; PUT32(to, v); }   /* 5A44: 23480008 */
    { const u32 a = A(1) + 12; const u32 v = GET32(a); A(6) = (u32)(s32)(s32)v; }   /* 5A48: 2c69000c */
    { const u32 a = A(6) + 0 + D(7); A(0) = a; }   /* 5A4C: 41f67800 */
    { cpu->cycles -= 110; PC = 0x57B6; }   /* 5A50: 6000fd64 */
    return 0x5A50;
}
static u32 run_5A54(void)
{
    { D(7) = 0x0u; }   /* 5A54: 7e00 */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(7) = (D(7) & 0xFFFFFF00u) | (v); }   /* 5A56: 1e18 */
    { const u32 b = D(7), v = D(1); const u32 r = (u32)(v + b); D(1) = r; }   /* 5A58: d287 */
    { const u32 b = 0x0u; const u32 a = A(1) + 4; const u32 v = GET32(a); const u32 r = (u32)(v - b); Z = r == 0; }   /* 5A5A: 0ca9000000000004 */
    { cpu->cycles -= 50; PC = !(!Z) ? 0x5A6E : 0x5A66; }   /* 5A62: 6700000a */
    return 0x5A62;
}
static u32 run_5A66(void)
{
    { const u32 a = A(1) + 4; const u32 v = GET32(a); A(0) = (u32)(s32)(s32)v; }   /* 5A66: 20690004 */
    { cpu->cycles -= 26; PC = 0x57B6; }   /* 5A6A: 6000fd4a */
    return 0x5A6A;
}
static u32 run_5A6E(void)
{
    { const u32 v = A(0); const u32 to = A(1) + 4; PUT32(to, v); }   /* 5A6E: 23480004 */
    { cpu->cycles -= 26; PC = 0x57B6; }   /* 5A72: 6000fd42 */
    return 0x5A72;
}
static u32 run_5A76(void)
{
    { D(0) = 0x1u; }   /* 5A76: 7001 */
    { cpu->cycles -= 14; PC = 0x5918; }   /* 5A78: 6000fe9e */
    return 0x5A78;
}
static u32 run_5A7C(void)
{
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(4) = (D(4) & 0xFFFFFF00u) | (v); }   /* 5A7C: 1818 */
    { const u32 v = D(4), b = 1u << 7; Z = !(v & b); D(4) = v & ~b; }   /* 5A7E: 08840007 */
    { cpu->cycles -= 26; PC = 0x5A9A; }   /* 5A82: 60000016 */
    return 0x5A82;
}
static u32 run_5A86(void)
{
    { D(4) = 0x0u; }   /* 5A86: 7800 */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(5) = (D(5) & 0xFFFFFF00u) | (v); }   /* 5A88: 1a18 */
    { const u32 v = D(5), b = 1u << 7; Z = !(v & b); D(5) = v & ~b; }   /* 5A8A: 08850007 */
    { cpu->cycles -= 30; PC = 0x5A9A; }   /* 5A8E: 6000000a */
    return 0x5A8E;
}
static u32 run_5A92(void)
{
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(4) = (D(4) & 0xFFFFFF00u) | (v); }   /* 5A92: 1818 */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(5) = (D(5) & 0xFFFFFF00u) | (v); }   /* 5A94: 1a18 */
    { const u32 v = D(4), b = 1u << 7; Z = !(v & b); D(4) = v & ~b; cpu->cycles -= 24; PC = 0x5A9A; }   /* 5A96: 08840007 */
    return 0x5A96;
}
static u32 run_5A9A(void)
{
    { cpu->cycles -= 10; PC = !Z ? 0x5AB2 : 0x5A9E; }   /* 5A9A: 66000016 */
    return 0x5A9A;
}
static u32 run_5A9E(void)
{
    { const u32 v = D(2); D(3) = v; }   /* 5A9E: 2602 */
    { const u32 b = 0xFu; const u32 v = (u8)D(2); const u32 r = v & b; D(2) = (D(2) & 0xFFFFFF00u) | (r); }   /* 5AA0: 0202000f */
    { const u32 b = 0xF0u; const u32 v = (u8)D(3); const u32 r = v & b; D(3) = (D(3) & 0xFFFFFF00u) | (r); }   /* 5AA4: 020300f0 */
    { D(7) = 0x0u; }   /* 5AA8: 7e00 */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(7) = (D(7) & 0xFFFFFF00u) | (v); }   /* 5AAA: 1e18 */
    { const u32 b = D(7), v = D(1); const u32 r = (u32)(v + b); D(1) = r; }   /* 5AAC: d287 */
    { cpu->cycles -= 46; PC = 0x57E2; }   /* 5AAE: 6000fd32 */
    return 0x5AAE;
}
static u32 run_5AB2(void)
{
    { const u32 v = D(2); D(3) = v; }   /* 5AB2: 2602 */
    { const u32 b = 0xFu; const u32 v = (u8)D(2); const u32 r = v & b; D(2) = (D(2) & 0xFFFFFF00u) | (r); }   /* 5AB4: 0202000f */
    { const u32 v = D(2), b = 1u << 4; D(2) = v | b; }   /* 5AB8: 08c20004 */
    { const u32 b = 0xF0u; const u32 v = (u8)D(3); const u32 r = v & b; D(3) = (D(3) & 0xFFFFFF00u) | (r); }   /* 5ABC: 020300f0 */
    { D(7) = 0x0u; }   /* 5AC0: 7e00 */
    { const u32 a = A(0); A(0) += 1; const u32 v = GET8(a); D(7) = (D(7) & 0xFFFFFF00u) | (v); }   /* 5AC2: 1e18 */
    { const u32 b = D(7), v = D(1); const u32 r = (u32)(v + b); D(1) = r; }   /* 5AC4: d287 */
    { cpu->cycles -= 54; PC = 0x57E2; }   /* 5AC6: 6000fd1a */
    return 0x5AC6;
}
static u32 run_5ACA(void)
{
    { const u32 a = 0x5ACCu + 18 + (u32)(s32)(s16)D(7); const u32 v = GET16(a); D(3) = (D(3) & 0xFFFF0000u) | (v); }   /* 5ACA: 363b7012 */
    { const u32 b = D(3), v = D(6); const u32 r = (u32)(v + b); D(6) = r; }   /* 5ACE: dc83 */
    { cpu->cycles -= 28; PC = 0x57B6; }   /* 5AD0: 6000fce4 */
    return 0x5AD0;
}
static u32 run_5AD4(void)
{
    { const u32 a = 0x5AD6u + 8 + (u32)(s32)(s16)D(7); const u32 v = GET16(a); D(3) = (D(3) & 0xFFFF0000u) | (v); }   /* 5AD4: 363b7008 */
    { const u32 b = D(3), v = D(1); const u32 r = (u32)(v + b); D(1) = r; }   /* 5AD8: d283 */
    { cpu->cycles -= 28; PC = 0x57B6; }   /* 5ADA: 6000fcda */
    return 0x5ADA;
}
static u32 run_5B08(void)
{
    { const u32 a = 0x5B0Au + 6 + (u32)(s32)(s16)D(0); const u32 v = GET16(a); D(0) = (D(0) & 0xFFFF0000u) | (v); N = v >> 15 & 1; Z = v == 0; V = 0; C = 0; }   /* 5B08: 303b0006 */
    { const u32 a = 0x5B0Eu + 2 + (u32)(s32)(s16)D(0); cpu->cycles -= 24; PC = a; }   /* 5B0C: 4efb0002 */
    return 0x5B0C;
}
static u32 run_5B18(void)
{
    { const u32 a = A(0) + 4; const u32 b = (u32)(s32)(s16)GET16(a); A(0) += b; }   /* 5B18: d0e80004 */
    { const u32 v = A(0); const u32 to = A(1); PUT32(to, v); }   /* 5B1C: 2288 */
    { const u32 v = A(0); const u32 to = A(1) + 12; PUT32(to, v); }   /* 5B1E: 2348000c */
    { D(7) = 0x0u; }   /* 5B22: 7e00 */
    { const u32 v = D(7); const u32 to = A(1) + 4; PUT32(to, v); }   /* 5B24: 23470004 */
    { const u32 v = (u8)D(7); const u32 to = A(1) + 24; PUT8(to, v); }   /* 5B28: 13470018 */
    { cpu->cycles -= 86; PC = 0x57A8; }   /* 5B2C: 6000fc7a */
    return 0x5B2C;
}
static u32 run_5B30(void)
{
    { D(0) = 0x0u; }   /* 5B30: 7000 */
    { const u32 v = A(0); A(2) = (u32)(s32)(s32)v; }   /* 5B32: 2448 */
    { const u32 a = A(0) + 4; const u32 b = (u32)(s32)(s16)GET16(a); A(2) += b; }   /* 5B34: d4e80004 */
    { const u32 v = A(2); const u32 to = A(1) + 12; PUT32(to, v); }   /* 5B38: 234a000c */
    { D(7) = 0x0u; }   /* 5B3C: 7e00 */
    { const u32 v = D(7); const u32 to = A(1) + 20; PUT32(to, v); }   /* 5B3E: 23470014 */
    { const u32 a = A(0) + 6; const u32 v = GET16(a); D(7) = (D(7) & 0xFFFF0000u) | (v); Z = v == 0; }   /* 5B42: 3e280006 */
    { cpu->cycles -= 82; PC = !(!Z) ? 0x5B50 : 0x5B4A; }   /* 5B46: 67000008 */
    return 0x5B46;
}
static u32 run_5B4A(void)
{
    { const u32 b = A(0), v = D(7); const u32 r = (u32)(v + b); D(7) = r; }   /* 5B4A: de88 */
    { const u32 v = D(7); const u32 to = A(1) + 20; PUT32(to, v); cpu->cycles -= 20; PC = 0x5B50; }   /* 5B4C: 23470014 */
    return 0x5B4C;
}
static u32 run_5B50(void)
{
    { const u32 a = A(0) + 8; A(2) = a; }   /* 5B50: 45e80008 */
    { cpu->cycles -= 18; PC = 0x5B82; }   /* 5B54: 6000002c */
    return 0x5B54;
}
static u32 run_5B58(void)
{
    { D(0) = 0x0u; }   /* 5B58: 7000 */
    { const u32 a = A(1) + 16; const u32 v = GET32(a); A(2) = (u32)(s32)(s32)v; }   /* 5B5A: 24690010 */
    { const u32 a = A(1) + 12; const u32 b = (u32)(s32)(s32)GET32(a); const u32 v = A(2); const u32 r = (u32)(v - b); Z = r == 0; }   /* 5B5E: b5e9000c */
    { cpu->cycles -= 50; PC = !Z ? 0x5B82 : 0x5B66; }   /* 5B62: 6600001e */
    return 0x5B62;
}
static u32 run_5B66(void)
{
    { const u32 b = 0x0u; const u32 a = A(1) + 20; const u32 v = GET32(a); const u32 r = (u32)(v - b); Z = r == 0; }   /* 5B66: 0ca9000000000014 */
    { cpu->cycles -= 34; PC = !Z ? 0x5B78 : 0x5B72; }   /* 5B6E: 66000008 */
    return 0x5B6E;
}
static u32 run_5B72(void)
{
    { D(0) = 0x1u; }   /* 5B72: 7001 */
    { cpu->cycles -= 14; PC = 0x5918; }   /* 5B74: 6000fda2 */
    return 0x5B74;
}
static u32 run_5B78(void)
{
    { const u32 a = A(1) + 20; const u32 v = GET32(a); const u32 to = A(1) + 16; PUT32(to, v); }   /* 5B78: 236900140010 */
    { const u32 a = A(1) + 16; const u32 v = GET32(a); A(2) = (u32)(s32)(s32)v; cpu->cycles -= 44; PC = 0x5B82; }   /* 5B7E: 24690010 */
    return 0x5B7E;
}
static u32 run_5B82(void)
{
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); D(1) = v; }   /* 5B82: 221a */
    { const u32 a = A(2); A(2) += 4; const u32 v = GET32(a); D(6) = v; }   /* 5B84: 2c1a */
    { const u32 v = A(2); const u32 to = A(1) + 16; PUT32(to, v); }   /* 5B86: 234a0010 */
    { cpu->cycles -= 50; PC = 0x5918; }   /* 5B8A: 6000fd8c */
    return 0x5B8A;
}
static u32 run_5C32(void)
{
    { u32 a = A(7); a -= 4; PUT32(a, A(6)); a -= 4; PUT32(a, A(5)); a -= 4; PUT32(a, A(4)); a -= 4; PUT32(a, A(3)); a -= 4; PUT32(a, A(2)); a -= 4; PUT32(a, A(1)); a -= 4; PUT32(a, A(0)); a -= 4; PUT32(a, D(7)); a -= 4; PUT32(a, D(6)); a -= 4; PUT32(a, D(5)); a -= 4; PUT32(a, D(4)); a -= 4; PUT32(a, D(3)); a -= 4; PUT32(a, D(2)); a -= 4; PUT32(a, D(1)); a -= 4; PUT32(a, D(0)); A(7) = a; }   /* 5C32: 48e7fffe */
    { const u32 v = GET32(0x412u); A(2) = (u32)(s32)(s32)v; }   /* 5C36: 24780412 */
    { const u32 a = A(2) + 40; A(6) = a; }   /* 5C3A: 4dea0028 */
    { const u32 a = A(2) + 8; A(5) = a; }   /* 5C3E: 4bea0008 */
    { D(0) = 0x0u; }   /* 5C42: 7000 */
    { const u32 b = (u32)(s32)(s32)D(0); A(4) += b; }   /* 5C44: d9c0 */
    { const u32 a = A(2) + 7; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 5C46: 102a0007 */
    { const u32 b = (u32)(s32)(s32)D(0); A(3) += b; }   /* 5C4A: d7c0 */
    { const u32 a = A(5) + 3; const u32 v = GET8(a), b = 1u << 7; Z = !(v & b); PUT8(a, v & ~b); }   /* 5C4C: 08ad00070003 */
    { cpu->cycles -= 222; PC = !(!Z) ? 0x5CB4 : 0x5C56; }   /* 5C52: 67000060 */
    return 0x5C52;
}
static u32 run_5C56(void)
{
    { const u32 a = A(5) + 0; const u32 v = GET8(a); const u32 to = A(6) + 18; PUT8(to, v); }   /* 5C56: 1d6d00000012 */
    { const u32 a = A(5) + 1; const u32 v = GET8(a); const u32 to = A(6) + 20; PUT8(to, v); }   /* 5C5C: 1d6d00010014 */
    { const u32 a = A(5) + 2; const u32 v = GET8(a); const u32 to = A(6) + 22; PUT8(to, v); }   /* 5C62: 1d6d00020016 */
    { const u32 a = A(5) + 3; const u32 v = GET8(a); const u32 to = A(6) + 24; PUT8(to, v); }   /* 5C68: 1d6d00030018 */
    { const u32 a = A(5) + 4; const u32 v = GET8(a); const u32 to = A(6) + 26; PUT8(to, v); Z = v == 0; }   /* 5C6E: 1d6d0004001a */
    { cpu->cycles -= 110; PC = !Z ? 0x5C7E : 0x5C78; }   /* 5C74: 66000008 */
    return 0x5C74;
}
static u32 run_5C78(void)
{
    { const u32 v = 0x1u; const u32 to = A(6) + 26; PUT8(to, v); cpu->cycles -= 16; PC = 0x5C7E; }   /* 5C78: 1d7c0001001a */
    return 0x5C78;
}
static u32 run_5C7E(void)
{
    { const u32 a = A(5) + 5; const u32 v = GET8(a); const u32 to = A(6) + 28; PUT8(to, v); }   /* 5C7E: 1d6d0005001c */
    { const u32 a = A(5) + 5; const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 5C84: 142d0005 */
    { const u32 b = 0x7Fu; const u32 v = (u8)D(2); const u32 r = v & b; Z = r == 0; D(2) = (D(2) & 0xFFFFFF00u) | (r); }   /* 5C88: 0202007f */
    { cpu->cycles -= 50; PC = !Z ? 0x5C96 : 0x5C90; }   /* 5C8C: 66000008 */
    return 0x5C8C;
}
static u32 run_5C90(void)
{
    { const u32 v = 0x1u; const u32 to = A(6) + 28; PUT8(to, v); cpu->cycles -= 16; PC = 0x5C96; }   /* 5C90: 1d7c0001001c */
    return 0x5C90;
}
static u32 run_5C96(void)
{
    { const u32 a = A(5) + 6; const u32 v = GET8(a); const u32 to = A(6) + 30; PUT8(to, v); }   /* 5C96: 1d6d0006001e */
    { const u32 a = A(5) + 6; const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 5C9C: 142d0006 */
    { const u32 b = 0x7Fu; const u32 v = (u8)D(2); const u32 r = v & b; Z = r == 0; D(2) = (D(2) & 0xFFFFFF00u) | (r); }   /* 5CA0: 0202007f */
    { cpu->cycles -= 50; PC = !Z ? 0x5CAE : 0x5CA8; }   /* 5CA4: 66000008 */
    return 0x5CA4;
}
static u32 run_5CA8(void)
{
    { const u32 v = 0x1u; const u32 to = A(6) + 30; PUT8(to, v); cpu->cycles -= 16; PC = 0x5CAE; }   /* 5CA8: 1d7c0001001e */
    return 0x5CA8;
}
static u32 run_5CAE(void)
{
    { const u32 a = A(6) + 44; const u32 v = GET8(a), b = 1u << 1; PUT8(a, v | b); cpu->cycles -= 20; PC = 0x5CB4; }   /* 5CAE: 08ee0001002c */
    return 0x5CAE;
}
static u32 run_5CB4(void)
{
    { const u32 a = A(6) + 12; const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 5CB4: 142e000c */
    { const u32 a = A(6) + 14; const u32 v = GET8(a); D(3) = (D(3) & 0xFFFFFF00u) | (v); }   /* 5CB8: 162e000e */
    { const u32 a = A(6) + 16; const u32 v = GET8(a); D(4) = (D(4) & 0xFFFFFF00u) | (v); }   /* 5CBC: 182e0010 */
    { D(5) = 0x0u; }   /* 5CC0: 7a00 */
    { D(6) = 0x0u; }   /* 5CC2: 7c00 */
    { D(7) = 0x0u; }   /* 5CC4: 7e00 */
    { const u32 a = A(6) + 0; const u32 v = GET8(a); D(5) = (D(5) & 0xFFFFFF00u) | (v); }   /* 5CC6: 1a2e0000 */
    { const u32 a = A(6) + 2; const u32 v = GET8(a); D(6) = (D(6) & 0xFFFFFF00u) | (v); }   /* 5CCA: 1c2e0002 */
    { const u32 a = A(6) + 4; const u32 v = GET8(a); D(7) = (D(7) & 0xFFFFFF00u) | (v); }   /* 5CCE: 1e2e0004 */
    { const u32 a = A(6) + 44; const u32 v = GET8(a), b = 1u << 0; Z = !(v & b); }   /* 5CD2: 082e0000002c */
    { cpu->cycles -= 110; PC = !Z ? 0x5CEA : 0x5CDC; }   /* 5CD8: 66000010 */
    return 0x5CD8;
}
static u32 run_5CDC(void)
{
    { const u32 a = A(6) + 44; const u32 v = GET8(a), b = 1u << 1; Z = !(v & b); PUT8(a, v & ~b); }   /* 5CDC: 08ae0001002c */
    { cpu->cycles -= 30; PC = !(!Z) ? 0x5CEE : 0x5CE6; }   /* 5CE2: 6700000a */
    return 0x5CE2;
}
static u32 run_5CE6(void)
{
    { A(7) -= 4; PUT32(A(7), 0x5CEAu); cpu->cycles -= 16; PC = 0x5D10u; }   /* 5CE6: 4eba0028 */
    return 0x5CE6;
}
static u32 run_5CEA(void)
{
    { A(7) -= 4; PUT32(A(7), 0x5CEEu); cpu->cycles -= 16; PC = 0x5DDEu; }   /* 5CEA: 4eba00f2 */
    return 0x5CEA;
}
static u32 run_5CEE(void)
{
    { const u32 a = A(6) + 0; const u32 v = GET8(a); const u32 to = A(5) + 8; PUT8(to, v); }   /* 5CEE: 1b6e00000008 */
    { const u32 a = A(6) + 2; const u32 v = GET8(a); const u32 to = A(5) + 9; PUT8(to, v); }   /* 5CF4: 1b6e00020009 */
    { const u32 a = A(6) + 4; const u32 v = GET8(a); const u32 to = A(5) + 10; PUT8(to, v); }   /* 5CFA: 1b6e0004000a */
    { u32 a = A(7); D(0) = GET32(a); a += 4; D(1) = GET32(a); a += 4; D(2) = GET32(a); a += 4; D(3) = GET32(a); a += 4; D(4) = GET32(a); a += 4; D(5) = GET32(a); a += 4; D(6) = GET32(a); a += 4; D(7) = GET32(a); a += 4; A(0) = GET32(a); a += 4; A(1) = GET32(a); a += 4; A(2) = GET32(a); a += 4; A(3) = GET32(a); a += 4; A(4) = GET32(a); a += 4; A(5) = GET32(a); a += 4; A(6) = GET32(a); a += 4; A(7) = a; }   /* 5D00: 4cdf7fff */
    { D(0) = 0x0u; }   /* 5D04: 7000 */
    { const u32 a = A(6) + 44; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 5D06: 102e002c */
    { const u32 b = 0x3u; const u32 v = (u8)D(0); const u32 r = v & b; N = r >> 7 & 1; Z = r == 0; V = 0; C = 0; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 5D0A: 02000003 */
    { cpu->cycles -= 224; PC = GET32(A(7)); A(7) += 4; }   /* 5D0E: 4e75 */
    return 0x5D0E;
}
static u32 run_5D10(void)
{
    { const u32 a = A(6) + 44; const u32 v = GET8(a), b = 1u << 0; PUT8(a, v | b); }   /* 5D10: 08ee0000002c */
    { const u32 a = A(6) + 18; const u32 v = GET8(a); D(2) = (D(2) & 0xFFFFFF00u) | (v); }   /* 5D16: 142e0012 */
    { const u32 a = A(6) + 20; const u32 v = GET8(a); D(3) = (D(3) & 0xFFFFFF00u) | (v); }   /* 5D1A: 162e0014 */
    { const u32 a = A(6) + 22; const u32 v = GET8(a); D(4) = (D(4) & 0xFFFFFF00u) | (v); }   /* 5D1E: 182e0016 */
    { const u32 a = A(6) + 26; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 5D22: 122e001a */
    { const u32 b = 0x7Fu; const u32 v = (u8)D(1); const u32 r = v & b; D(1) = (D(1) & 0xFFFFFF00u) | (r); }   /* 5D26: 0201007f */
    { const u32 v = (u8)D(1); const u32 to = A(6) + 38; PUT8(to, v); }   /* 5D2A: 1d410026 */
    { D(0) = 0x0u; }   /* 5D2E: 7000 */
    { const u32 b = (u8)D(5), v = (u8)D(2); const u32 r = (u8)(v - b); C = v < b; }   /* 5D30: b405 */
    { cpu->cycles -= 106; PC = !(!C) ? 0x5D46 : 0x5D36; }   /* 5D32: 65000012 */
    return 0x5D32;
}
static u32 run_5D36(void)
{
    { const u32 v = (u8)D(2); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 5D36: 1002 */
    { const u32 b = (u8)D(5), v = (u8)D(0); const u32 r = (u8)(v - b); D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 5D38: 9005 */
    { const u32 v = (u8)D(0); const u32 to = A(6) + 32; PUT8(to, v); }   /* 5D3A: 1d400020 */
    { const u32 v = (u8)D(1); const u32 to = A(6) + 6; PUT8(to, v); }   /* 5D3E: 1d410006 */
    { cpu->cycles -= 42; PC = 0x5D54; }   /* 5D42: 60000010 */
    return 0x5D42;
}
static u32 run_5D46(void)
{
    { const u32 v = (u8)D(5); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 5D46: 1005 */
    { const u32 b = (u8)D(2), v = (u8)D(0); const u32 r = (u8)(v - b); D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 5D48: 9002 */
    { const u32 v = (u8)D(0); const u32 to = A(6) + 32; PUT8(to, v); }   /* 5D4A: 1d400020 */
    { const u32 v = (u8)D(1); const u32 none = 0; const u32 r = (u8)(none - v); D(1) = (D(1) & 0xFFFFFF00u) | (r); }   /* 5D4E: 4401 */
    { const u32 v = (u8)D(1); const u32 to = A(6) + 6; PUT8(to, v); cpu->cycles -= 36; PC = 0x5D54; }   /* 5D50: 1d410006 */
    return 0x5D50;
}
static u32 run_5D54(void)
{
    { const u32 a = A(6) + 28; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 5D54: 122e001c */
    { const u32 v = (u8)D(1); const u32 to = A(6) + 8; PUT8(to, v); }   /* 5D58: 1d410008 */
    { const u32 v = D(1), b = 1u << 7; Z = !(v & b); }   /* 5D5C: 08010007 */
    { cpu->cycles -= 42; PC = !(!Z) ? 0x5D7C : 0x5D64; }   /* 5D60: 6700001a */
    return 0x5D60;
}
static u32 run_5D64(void)
{
    { const u32 v = (u8)D(1); const u32 none = 0; const u32 r = (u8)(none - v); D(1) = (D(1) & 0xFFFFFF00u) | (r); }   /* 5D64: 4401 */
    { const u32 v = (u8)D(1); const u32 to = A(6) + 40; PUT8(to, v); }   /* 5D66: 1d410028 */
    { D(0) = 0x0u; }   /* 5D6A: 7000 */
    { const u32 v = (u8)D(6); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 5D6C: 1006 */
    { const u32 b = (u8)D(3), v = (u8)D(0); const u32 r = (u8)(v - b); C = v < b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 5D6E: 9003 */
    { cpu->cycles -= 38; PC = !C ? 0x5D8E : 0x5D74; }   /* 5D70: 6400001c */
    return 0x5D70;
}
static u32 run_5D74(void)
{
    { const u32 b = 0x80u; const u32 v = (u8)D(0); const u32 r = (u8)(v + b); D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 5D74: 06000080 */
    { cpu->cycles -= 18; PC = 0x5D8E; }   /* 5D78: 60000014 */
    return 0x5D78;
}
static u32 run_5D7C(void)
{
    { const u32 v = (u8)D(1); const u32 to = A(6) + 40; PUT8(to, v); }   /* 5D7C: 1d410028 */
    { D(0) = 0x0u; }   /* 5D80: 7000 */
    { const u32 v = (u8)D(3); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 5D82: 1003 */
    { const u32 b = (u8)D(6), v = (u8)D(0); const u32 r = (u8)(v - b); C = v < b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 5D84: 9006 */
    { cpu->cycles -= 34; PC = !C ? 0x5D8E : 0x5D8A; }   /* 5D86: 64000006 */
    return 0x5D86;
}
static u32 run_5D8A(void)
{
    { const u32 b = 0x80u; const u32 v = (u8)D(0); const u32 r = (u8)(v + b); D(0) = (D(0) & 0xFFFFFF00u) | (r); cpu->cycles -= 8; PC = 0x5D8E; }   /* 5D8A: 06000080 */
    return 0x5D8A;
}
static u32 run_5D8E(void)
{
    { const u32 v = (u8)D(0); const u32 to = A(6) + 34; PUT8(to, v); }   /* 5D8E: 1d400022 */
    { const u32 a = A(6) + 30; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 5D92: 122e001e */
    { const u32 v = (u8)D(1); const u32 to = A(6) + 10; PUT8(to, v); }   /* 5D96: 1d41000a */
    { const u32 v = D(1), b = 1u << 7; Z = !(v & b); }   /* 5D9A: 08010007 */
    { cpu->cycles -= 54; PC = !(!Z) ? 0x5DBA : 0x5DA2; }   /* 5D9E: 6700001a */
    return 0x5D9E;
}
static u32 run_5DA2(void)
{
    { const u32 v = (u8)D(1); const u32 none = 0; const u32 r = (u8)(none - v); D(1) = (D(1) & 0xFFFFFF00u) | (r); }   /* 5DA2: 4401 */
    { const u32 v = (u8)D(1); const u32 to = A(6) + 42; PUT8(to, v); }   /* 5DA4: 1d41002a */
    { D(0) = 0x0u; }   /* 5DA8: 7000 */
    { const u32 v = (u8)D(7); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 5DAA: 1007 */
    { const u32 b = (u8)D(4), v = (u8)D(0); const u32 r = (u8)(v - b); C = v < b; X = v < b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 5DAC: 9004 */
    { cpu->cycles -= 38; PC = !C ? 0x5DCC : 0x5DB2; }   /* 5DAE: 6400001c */
    return 0x5DAE;
}
static u32 run_5DB2(void)
{
    { const u32 b = 0x80u; const u32 v = (u8)D(0); const u32 r = (u8)(v + b); X = r < v; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 5DB2: 06000080 */
    { cpu->cycles -= 18; PC = 0x5DCC; }   /* 5DB6: 60000014 */
    return 0x5DB6;
}
static u32 run_5DBA(void)
{
    { const u32 v = (u8)D(1); const u32 to = A(6) + 42; PUT8(to, v); }   /* 5DBA: 1d41002a */
    { D(0) = 0x0u; }   /* 5DBE: 7000 */
    { const u32 v = (u8)D(4); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 5DC0: 1004 */
    { const u32 b = (u8)D(7), v = (u8)D(0); const u32 r = (u8)(v - b); C = v < b; X = v < b; D(0) = (D(0) & 0xFFFFFF00u) | (r); }   /* 5DC2: 9007 */
    { cpu->cycles -= 34; PC = !C ? 0x5DCC : 0x5DC8; }   /* 5DC4: 64000006 */
    return 0x5DC4;
}
static u32 run_5DC8(void)
{
    { const u32 b = 0x80u; const u32 v = (u8)D(0); const u32 r = (u8)(v + b); X = r < v; D(0) = (D(0) & 0xFFFFFF00u) | (r); cpu->cycles -= 8; PC = 0x5DCC; }   /* 5DC8: 06000080 */
    return 0x5DC8;
}
static u32 run_5DCC(void)
{
    { const u32 v = (u8)D(0); const u32 to = A(6) + 36; PUT8(to, v); }   /* 5DCC: 1d400024 */
    { const u32 v = (u8)D(2); const u32 to = A(6) + 12; PUT8(to, v); }   /* 5DD0: 1d42000c */
    { const u32 v = (u8)D(3); const u32 to = A(6) + 14; PUT8(to, v); }   /* 5DD4: 1d43000e */
    { const u32 v = (u8)D(4); const u32 to = A(6) + 16; PUT8(to, v); N = v >> 7 & 1; Z = v == 0; V = 0; C = 0; }   /* 5DD8: 1d440010 */
    { cpu->cycles -= 60; PC = GET32(A(7)); A(7) += 4; }   /* 5DDC: 4e75 */
    return 0x5DDC;
}
static u32 run_5DDE(void)
{
    { A(2) = 0x100000u; }   /* 5DDE: 45f900100000 */
    { const u32 a = A(2) + 1792; A(4) = a; }   /* 5DE4: 49ea0700 */
    { const u32 a = A(2) + 1920; A(3) = a; }   /* 5DE8: 47ea0780 */
    { const u32 v = GET32(0x412u); A(2) = (u32)(s32)(s32)v; }   /* 5DEC: 24780412 */
    { D(0) = 0x0u; }   /* 5DF0: 7000 */
    { const u32 a = A(2) + 6; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 5DF2: 102a0006 */
    { const u32 b = (u32)(s32)(s32)D(0); A(4) += b; }   /* 5DF6: d9c0 */
    { const u32 a = A(2) + 7; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 5DF8: 102a0007 */
    { const u32 b = (u32)(s32)(s32)D(0); A(3) += b; }   /* 5DFC: d7c0 */
    { const u32 a = A(6) + 44; const u32 v = GET8(a), b = 1u << 0; PUT8(a, v & ~b); }   /* 5DFE: 08ae0000002c */
    { const u32 b = (u8)D(2), v = (u8)D(5); const u32 r = (u8)(v - b); Z = r == 0; }   /* 5E04: ba02 */
    { cpu->cycles -= 122; PC = !(!Z) ? 0x5E28 : 0x5E0A; }   /* 5E06: 67000020 */
    return 0x5E06;
}
static u32 run_5E0A(void)
{
    { const u32 a = A(6) + 6; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 5E0A: 102e0006 */
    { const u32 a = A(6) + 38; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 5E0E: 122e0026 */
    { const u32 a = A(6) + 44; const u32 v = GET8(a), b = 1u << 0; PUT8(a, v | b); }   /* 5E12: 08ee0000002c */
    { const u32 b = (u8)D(0), v = (u8)D(5); const u32 r = (u8)(v + b); D(5) = (D(5) & 0xFFFFFF00u) | (r); }   /* 5E18: da00 */
    { const u32 a = A(6) + 32; const u32 v = GET8(a), b = (u8)D(1); const u32 r = (u8)(v - b); Z = r == 0; C = v < b; PUT8(a, r); }   /* 5E1A: 932e0020 */
    { cpu->cycles -= 74; PC = !C && !Z ? 0x5E24 : 0x5E22; }   /* 5E1E: 62000004 */
    return 0x5E1E;
}
static u32 run_5E22(void)
{
    { const u32 v = (u8)D(2); D(5) = (D(5) & 0xFFFFFF00u) | (v); cpu->cycles -= 4; PC = 0x5E24; }   /* 5E22: 1a02 */
    return 0x5E22;
}
static u32 run_5E24(void)
{
    { const u32 b = 0x7Fu; const u32 v = (u8)D(5); const u32 r = v & b; D(5) = (D(5) & 0xFFFFFF00u) | (r); cpu->cycles -= 8; PC = 0x5E28; }   /* 5E24: 0205007f */
    return 0x5E24;
}
static u32 run_5E28(void)
{
    { const u32 b = (u8)D(3), v = (u8)D(6); const u32 r = (u8)(v - b); Z = r == 0; }   /* 5E28: bc03 */
    { cpu->cycles -= 14; PC = !(!Z) ? 0x5E4C : 0x5E2E; }   /* 5E2A: 67000020 */
    return 0x5E2A;
}
static u32 run_5E2E(void)
{
    { const u32 a = A(6) + 8; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 5E2E: 102e0008 */
    { const u32 a = A(6) + 40; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 5E32: 122e0028 */
    { const u32 a = A(6) + 44; const u32 v = GET8(a), b = 1u << 0; PUT8(a, v | b); }   /* 5E36: 08ee0000002c */
    { const u32 b = (u8)D(0), v = (u8)D(6); const u32 r = (u8)(v + b); D(6) = (D(6) & 0xFFFFFF00u) | (r); }   /* 5E3C: dc00 */
    { const u32 a = A(6) + 34; const u32 v = GET8(a), b = (u8)D(1); const u32 r = (u8)(v - b); Z = r == 0; C = v < b; PUT8(a, r); }   /* 5E3E: 932e0022 */
    { cpu->cycles -= 74; PC = !C && !Z ? 0x5E48 : 0x5E46; }   /* 5E42: 62000004 */
    return 0x5E42;
}
static u32 run_5E46(void)
{
    { const u32 v = (u8)D(3); D(6) = (D(6) & 0xFFFFFF00u) | (v); cpu->cycles -= 4; PC = 0x5E48; }   /* 5E46: 1c03 */
    return 0x5E46;
}
static u32 run_5E48(void)
{
    { const u32 b = 0x7Fu; const u32 v = (u8)D(6); const u32 r = v & b; D(6) = (D(6) & 0xFFFFFF00u) | (r); cpu->cycles -= 8; PC = 0x5E4C; }   /* 5E48: 0206007f */
    return 0x5E48;
}
static u32 run_5E4C(void)
{
    { const u32 b = (u8)D(4), v = (u8)D(7); const u32 r = (u8)(v - b); Z = r == 0; }   /* 5E4C: be04 */
    { cpu->cycles -= 14; PC = !(!Z) ? 0x5E70 : 0x5E52; }   /* 5E4E: 67000020 */
    return 0x5E4E;
}
static u32 run_5E52(void)
{
    { const u32 a = A(6) + 10; const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 5E52: 102e000a */
    { const u32 a = A(6) + 42; const u32 v = GET8(a); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 5E56: 122e002a */
    { const u32 a = A(6) + 44; const u32 v = GET8(a), b = 1u << 0; PUT8(a, v | b); }   /* 5E5A: 08ee0000002c */
    { const u32 b = (u8)D(0), v = (u8)D(7); const u32 r = (u8)(v + b); D(7) = (D(7) & 0xFFFFFF00u) | (r); }   /* 5E60: de00 */
    { const u32 a = A(6) + 36; const u32 v = GET8(a), b = (u8)D(1); const u32 r = (u8)(v - b); Z = r == 0; C = v < b; PUT8(a, r); }   /* 5E62: 932e0024 */
    { cpu->cycles -= 74; PC = !C && !Z ? 0x5E6C : 0x5E6A; }   /* 5E66: 62000004 */
    return 0x5E66;
}
static u32 run_5E6A(void)
{
    { const u32 v = (u8)D(4); D(7) = (D(7) & 0xFFFFFF00u) | (v); cpu->cycles -= 4; PC = 0x5E6C; }   /* 5E6A: 1e04 */
    return 0x5E6A;
}
static u32 run_5E6C(void)
{
    { const u32 b = 0x7Fu; const u32 v = (u8)D(7); const u32 r = v & b; D(7) = (D(7) & 0xFFFFFF00u) | (r); cpu->cycles -= 8; PC = 0x5E70; }   /* 5E6C: 0207007f */
    return 0x5E6C;
}
static u32 run_5E70(void)
{
    { const u32 v = (u8)D(5); const u32 to = A(6) + 0; PUT8(to, v); }   /* 5E70: 1d450000 */
    { const u32 v = (u8)D(6); const u32 to = A(6) + 2; PUT8(to, v); }   /* 5E74: 1d460002 */
    { const u32 v = (u8)D(7); const u32 to = A(6) + 4; PUT8(to, v); }   /* 5E78: 1d470004 */
    { const u32 v = 0x0u; A(0) = (u32)(s32)(s32)v; }   /* 5E7C: 207c00000000 */
    { D(0) = 0x0u; }   /* 5E82: 7000 */
    { const u32 v = (u16)D(5); A(0) = (u32)(s32)(s16)v; }   /* 5E84: 3045 */
    { const u32 a = 0x5E88u + 12 + (u32)(s32)(s16)A(0); const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 5E86: 103b800c */
    { const u32 v = (u16)D(0); const u32 r = (u16)(v << 8), c = v >> 8 & 1; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 5E8A: e148 */
    { const u32 v = (u16)D(0); const u32 to = A(4) + 90; PUT16(to, v); }   /* 5E8C: 3940005a */
    { cpu->cycles -= 114; PC = 0x5F14; }   /* 5E90: 60000082 */
    return 0x5E90;
}
static u32 run_5F14(void)
{
    { const u32 v = (u16)D(7); D(1) = (D(1) & 0xFFFF0000u) | (v); }   /* 5F14: 3207 */
    { const u32 v = D(7), b = 1u << 6; Z = !(v & b); }   /* 5F16: 08070006 */
    { cpu->cycles -= 22; PC = !(!Z) ? 0x5F24 : 0x5F1E; }   /* 5F1A: 67000008 */
    return 0x5F1A;
}
static u32 run_5F1E(void)
{
    { const u32 v = 0x80u; D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 5F1E: 123c0080 */
    { const u32 b = (u8)D(7), v = (u8)D(1); const u32 r = (u8)(v - b); D(1) = (D(1) & 0xFFFFFF00u) | (r); cpu->cycles -= 12; PC = 0x5F24; }   /* 5F22: 9207 */
    return 0x5F22;
}
static u32 run_5F24(void)
{
    { D(0) = 0x0u; }   /* 5F24: 7000 */
    { const u32 v = (u16)D(1); A(0) = (u32)(s32)(s16)v; }   /* 5F26: 3041 */
    { const u32 a = 0x5F2Au + 12 + (u32)(s32)(s16)A(0); const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 5F28: 103b800c */
    { const u32 v = (u16)D(0); const u32 r = (u16)(v << 8), c = v >> 8 & 1; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 5F2C: e148 */
    { const u32 v = (u16)D(0); const u32 to = A(4) + 76; PUT16(to, v); }   /* 5F2E: 3940004c */
    { cpu->cycles -= 66; PC = 0x5F7E; }   /* 5F32: 6000004a */
    return 0x5F32;
}
static u32 run_5F7E(void)
{
    { const u32 v = (u8)D(7); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 5F7E: 1007 */
    { const u32 v = D(7), b = 1u << 6; Z = !(v & b); }   /* 5F80: 08070006 */
    { cpu->cycles -= 22; PC = !(!Z) ? 0x5F8E : 0x5F88; }   /* 5F84: 67000008 */
    return 0x5F84;
}
static u32 run_5F88(void)
{
    { const u32 v = 0x80u; D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 5F88: 103c0080 */
    { const u32 b = (u8)D(7), v = (u8)D(0); const u32 r = (u8)(v - b); D(0) = (D(0) & 0xFFFFFF00u) | (r); cpu->cycles -= 12; PC = 0x5F8E; }   /* 5F8C: 9007 */
    return 0x5F8C;
}
static u32 run_5F8E(void)
{
    { D(4) = 0x0u; }   /* 5F8E: 7800 */
    { const u32 v = (u8)D(0); D(4) = (D(4) & 0xFFFFFF00u) | (v); }   /* 5F90: 1800 */
    { const u32 b = 0x3Fu; const u32 v = (u16)D(4); const u32 r = v & b; D(4) = (D(4) & 0xFFFF0000u) | (r); }   /* 5F92: 0244003f */
    { const u32 v = D(4), b = 1u << 5; Z = !(v & b); }   /* 5F96: 08040005 */
    { cpu->cycles -= 34; PC = !(!Z) ? 0x5FA4 : 0x5F9E; }   /* 5F9A: 67000008 */
    return 0x5F9A;
}
static u32 run_5F9E(void)
{
    { const u32 v = 0x40u; D(4) = (D(4) & 0xFFFF0000u) | (v); }   /* 5F9E: 383c0040 */
    { const u32 b = (u8)D(0), v = (u8)D(4); const u32 r = (u8)(v - b); D(4) = (D(4) & 0xFFFFFF00u) | (r); cpu->cycles -= 12; PC = 0x5FA4; }   /* 5FA2: 9800 */
    return 0x5FA2;
}
static u32 run_5FA4(void)
{
    { const u32 v = (u8)D(6); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 5FA4: 1006 */
    { const u32 v = D(6), b = 1u << 6; Z = !(v & b); }   /* 5FA6: 08060006 */
    { cpu->cycles -= 22; PC = !(!Z) ? 0x5FB4 : 0x5FAE; }   /* 5FAA: 67000008 */
    return 0x5FAA;
}
static u32 run_5FAE(void)
{
    { const u32 v = 0x80u; D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 5FAE: 103c0080 */
    { const u32 b = (u8)D(6), v = (u8)D(0); const u32 r = (u8)(v - b); D(0) = (D(0) & 0xFFFFFF00u) | (r); cpu->cycles -= 12; PC = 0x5FB4; }   /* 5FB2: 9006 */
    return 0x5FB2;
}
static u32 run_5FB4(void)
{
    { D(1) = 0x0u; }   /* 5FB4: 7200 */
    { const u32 v = (u8)D(0); D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 5FB6: 1200 */
    { const u32 b = 0x3Fu; const u32 v = (u16)D(1); const u32 r = v & b; D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 5FB8: 0241003f */
    { const u32 v = D(1), b = 1u << 5; Z = !(v & b); }   /* 5FBC: 08010005 */
    { cpu->cycles -= 34; PC = !(!Z) ? 0x5FCA : 0x5FC4; }   /* 5FC0: 67000008 */
    return 0x5FC0;
}
static u32 run_5FC4(void)
{
    { const u32 v = 0x40u; D(1) = (D(1) & 0xFFFFFF00u) | (v); }   /* 5FC4: 123c0040 */
    { const u32 b = (u8)D(0), v = (u8)D(1); const u32 r = (u8)(v - b); D(1) = (D(1) & 0xFFFFFF00u) | (r); cpu->cycles -= 12; PC = 0x5FCA; }   /* 5FC8: 9200 */
    return 0x5FC8;
}
static u32 run_5FCA(void)
{
    { const u32 v = (u16)D(1); D(0) = (D(0) & 0xFFFF0000u) | (v); }   /* 5FCA: 3001 */
    { const u32 v = (u16)D(1); const u32 r = (u16)(v << 5), c = v >> 11 & 1; D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 5FCC: eb49 */
    { const u32 b = (u16)D(0), v = (u16)D(1); const u32 r = (u16)(v + b); D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 5FCE: d240 */
    { const u32 b = (u16)D(4), v = (u16)D(1); const u32 r = (u16)(v + b); D(1) = (D(1) & 0xFFFF0000u) | (r); }   /* 5FD0: d244 */
    { D(0) = 0x0u; }   /* 5FD2: 7000 */
    { const u32 v = (u16)D(1); A(0) = (u32)(s32)(s16)v; }   /* 5FD4: 3041 */
    { const u32 a = 0x5FD8u + 46 + (u32)(s32)(s16)A(0); const u32 v = GET8(a); D(0) = (D(0) & 0xFFFFFF00u) | (v); }   /* 5FD6: 103b802e */
    { const u32 v = D(6), b = 1u << 6; Z = !(v & b); }   /* 5FDA: 08060006 */
    { cpu->cycles -= 68; PC = !(!Z) ? 0x5FF4 : 0x5FE2; }   /* 5FDE: 67000014 */
    return 0x5FDE;
}
static u32 run_5FE2(void)
{
    { const u32 a = A(3) + 0; const u32 b = GET16(a), v = (u16)D(0); const u32 r = (u16)(v + b); X = r < v; D(0) = (D(0) & 0xFFFF0000u) | (r); }   /* 5FE2: d06b0000 */
    { const u32 v = (u16)D(0); const u32 to = A(3) + 8; PUT16(to, v); }   /* 5FE6: 37400008 */
    { const u32 a = A(3) + 2; const u32 v = GET16(a); const u32 to = A(3) + 10; PUT16(to, v); N = v >> 15 & 1; Z = v == 0; V = 0; C = 0; }   /* 5FEA: 376b0002000a */
    { cpu->cycles -= 54; PC = 0x6470; }   /* 5FF0: 6000047e */
    return 0x5FF0;
}
static u32 run_5FF4(void)
{
    { const u32 a = A(3) + 2; const u32 b = GET16(a), v = (u16)D(0); const u32 r = (u16)(v + b); N = r >> 15 & 1; Z = r == 0; V = ((v ^ r) & (b ^ r)) >> 15 & 1; C = r < v; X = r < v; D(0) = (D(0) & 0xFFFF0000u) | (r); cpu->cycles -= 12; PC = 0x5FF8; }   /* 5FF4: d06b0002 */
    return 0x5FF4;
}
static u32 (*const driver_runs[])(void) = {
    0,
    run_1000,
    run_1004,
    run_1080,
    run_1096,
    run_109A,
    run_10A8,
    run_10B2,
    run_10B6,
    run_10BA,
    run_10C2,
    run_10D0,
    run_10D4,
    run_10D6,
    run_10DA,
    run_10EA,
    run_10F0,
    run_10FA,
    run_1104,
    run_110C,
    run_1110,
    run_1118,
    run_1128,
    run_113C,
    run_1140,
    run_114C,
    run_1150,
    run_115C,
    run_1160,
    run_1170,
    run_1178,
    run_1180,
    run_118C,
    run_11A0,
    run_12A2,
    run_12A8,
    run_12AC,
    run_12B0,
    run_12B2,
    run_12B6,
    run_12BE,
    run_12D6,
    run_12D8,
    run_12DC,
    run_12EA,
    run_12EC,
    run_12FA,
    run_12FC,
    run_1308,
    run_1316,
    run_131C,
    run_1324,
    run_1328,
    run_1330,
    run_1338,
    run_1342,
    run_1372,
    run_13A2,
    run_13C6,
    run_13DC,
    run_13E2,
    run_13EE,
    run_13FC,
    run_140A,
    run_1410,
    run_144E,
    run_147E,
    run_14AE,
    run_14D2,
    run_14E8,
    run_14EA,
    run_151C,
    run_152A,
    run_1534,
    run_1558,
    run_1560,
    run_1562,
    run_156C,
    run_1574,
    run_158C,
    run_1590,
    run_159C,
    run_15A0,
    run_15AA,
    run_15AE,
    run_15B6,
    run_15BA,
    run_15C2,
    run_15CE,
    run_15D4,
    run_15DC,
    run_15E0,
    run_15E2,
    run_15E8,
    run_15F2,
    run_1604,
    run_1616,
    run_162A,
    run_162C,
    run_162E,
    run_1630,
    run_163C,
    run_1646,
    run_164E,
    run_1654,
    run_1656,
    run_1658,
    run_1664,
    run_1674,
    run_167A,
    run_1770,
    run_177A,
    run_17A8,
    run_17E4,
    run_1800,
    run_1806,
    run_180C,
    run_1810,
    run_1812,
    run_1816,
    run_1830,
    run_183C,
    run_1842,
    run_184E,
    run_1856,
    run_185A,
    run_1860,
    run_1864,
    run_186A,
    run_186E,
    run_1874,
    run_1878,
    run_187E,
    run_1884,
    run_188A,
    run_1894,
    run_18A0,
    run_18A8,
    run_18B0,
    run_18B8,
    run_18BE,
    run_18F2,
    run_18FC,
    run_1900,
    run_1908,
    run_1910,
    run_1918,
    run_191A,
    run_1928,
    run_192C,
    run_1936,
    run_1938,
    run_1948,
    run_195A,
    run_1976,
    run_1982,
    run_1988,
    run_1994,
    run_1996,
    run_19A2,
    run_19A4,
    run_19A6,
    run_19B8,
    run_19BC,
    run_19C6,
    run_19D4,
    run_19D8,
    run_19E2,
    run_19E6,
    run_19EA,
    run_19EE,
    run_19F2,
    run_19F6,
    run_19FE,
    run_1A04,
    run_1A0E,
    run_1A18,
    run_1A22,
    run_1A36,
    run_1A4A,
    run_1A4C,
    run_1A50,
    run_1A58,
    run_1A5A,
    run_1A60,
    run_1A66,
    run_1A7A,
    run_1A84,
    run_1A8A,
    run_1A8E,
    run_1A90,
    run_1A98,
    run_1A9E,
    run_1AA2,
    run_1AB6,
    run_1AC2,
    run_1ADC,
    run_1AE8,
    run_1AEE,
    run_1AF0,
    run_1AFE,
    run_1B02,
    run_1B0A,
    run_1B12,
    run_1B14,
    run_1B24,
    run_1B34,
    run_1B4E,
    run_1B56,
    run_1B5A,
    run_1B62,
    run_1B6C,
    run_1B6E,
    run_1B76,
    run_1B80,
    run_1B9E,
    run_1BA6,
    run_1BB0,
    run_1C00,
    run_1C12,
    run_1C1A,
    run_1C26,
    run_1C2A,
    run_1C2E,
    run_1C32,
    run_1C9E,
    run_1CA6,
    run_1CB4,
    run_1CBA,
    run_1CC2,
    run_1CC6,
    run_1CD2,
    run_1CDE,
    run_1CEE,
    run_1CF2,
    run_1CF6,
    run_1D92,
    run_1D96,
    run_1D9A,
    run_1D9E,
    run_1DA0,
    run_1DA6,
    run_1DAA,
    run_1DBE,
    run_1DC2,
    run_1DE0,
    run_1DE2,
    run_1DE4,
    run_1DF6,
    run_1DFE,
    run_1E08,
    run_1E0A,
    run_1E12,
    run_1E18,
    run_1E24,
    run_1E2E,
    run_1E34,
    run_1E36,
    run_1E3E,
    run_1E44,
    run_1E4C,
    run_1E62,
    run_1E6A,
    run_1E6C,
    run_1E82,
    run_1E86,
    run_1EA2,
    run_1EA6,
    run_1EB0,
    run_1EC6,
    run_1ECA,
    run_1EE6,
    run_1EEA,
    run_1EF4,
    run_24E6,
    run_24EC,
    run_24F0,
    run_24FC,
    run_2504,
    run_250C,
    run_2516,
    run_2518,
    run_2522,
    run_2524,
    run_252E,
    run_2530,
    run_253C,
    run_2552,
    run_257E,
    run_258A,
    run_258E,
    run_2592,
    run_25D6,
    run_25D8,
    run_2612,
    run_2622,
    run_2624,
    run_2632,
    run_263A,
    run_2646,
    run_2654,
    run_2658,
    run_2660,
    run_266C,
    run_2674,
    run_268C,
    run_26B0,
    run_26FE,
    run_271A,
    run_2738,
    run_2758,
    run_276C,
    run_2778,
    run_277C,
    run_2790,
    run_2798,
    run_27AA,
    run_27B0,
    run_27B6,
    run_27BA,
    run_27BE,
    run_27C4,
    run_27CA,
    run_27D0,
    run_27DE,
    run_27EA,
    run_27F2,
    run_27F6,
    run_27FC,
    run_280A,
    run_280E,
    run_2818,
    run_282A,
    run_2830,
    run_2832,
    run_2836,
    run_2840,
    run_2846,
    run_284C,
    run_2854,
    run_285C,
    run_2864,
    run_286C,
    run_2876,
    run_2EB0,
    run_2EEE,
    run_2F0E,
    run_2F10,
    run_2F18,
    run_2FAA,
    run_3122,
    run_3134,
    run_313A,
    run_3142,
    run_3148,
    run_3152,
    run_315A,
    run_315E,
    run_3166,
    run_316E,
    run_317A,
    run_318A,
    run_31AA,
    run_31AE,
    run_31BA,
    run_31D4,
    run_31FE,
    run_3204,
    run_320A,
    run_3212,
    run_321A,
    run_3240,
    run_3246,
    run_3248,
    run_324C,
    run_325A,
    run_3262,
    run_3264,
    run_3270,
    run_3276,
    run_328A,
    run_3292,
    run_3296,
    run_329A,
    run_32A2,
    run_32B2,
    run_32BA,
    run_32C2,
    run_32CA,
    run_32D4,
    run_32E6,
    run_32EE,
    run_3362,
    run_336A,
    run_3372,
    run_337A,
    run_3382,
    run_338A,
    run_3392,
    run_339A,
    run_33A0,
    run_33AE,
    run_33B2,
    run_33B6,
    run_33BE,
    run_33C0,
    run_33D2,
    run_33EA,
    run_33EE,
    run_33FC,
    run_3404,
    run_3408,
    run_3414,
    run_3432,
    run_3456,
    run_3458,
    run_3466,
    run_346A,
    run_3472,
    run_3480,
    run_34BE,
    run_34CE,
    run_34E6,
    run_34EC,
    run_350C,
    run_3510,
    run_3574,
    run_357A,
    run_35A0,
    run_35AA,
    run_35AE,
    run_35DA,
    run_35E6,
    run_35F2,
    run_360A,
    run_3610,
    run_3616,
    run_361C,
    run_362C,
    run_3636,
    run_3642,
    run_3678,
    run_3692,
    run_369E,
    run_36A8,
    run_36B6,
    run_36C2,
    run_36CE,
    run_36D0,
    run_36D8,
    run_36F8,
    run_3708,
    run_3710,
    run_3724,
    run_372C,
    run_374A,
    run_3754,
    run_375E,
    run_3764,
    run_3768,
    run_3778,
    run_377C,
    run_3780,
    run_3784,
    run_378A,
    run_37A2,
    run_37AA,
    run_37B0,
    run_37B2,
    run_37B8,
    run_37BE,
    run_37CA,
    run_37D0,
    run_37D6,
    run_37DC,
    run_37E8,
    run_37EC,
    run_37F2,
    run_37F8,
    run_37FE,
    run_380C,
    run_3826,
    run_382C,
    run_382E,
    run_3834,
    run_383E,
    run_384A,
    run_384E,
    run_3856,
    run_385E,
    run_3860,
    run_3888,
    run_389A,
    run_389E,
    run_38B2,
    run_3916,
    run_391A,
    run_392E,
    run_3934,
    run_3942,
    run_3946,
    run_3950,
    run_3956,
    run_395A,
    run_3968,
    run_3972,
    run_397C,
    run_398A,
    run_39B8,
    run_39C2,
    run_39CC,
    run_39D2,
    run_39E4,
    run_39E6,
    run_39E8,
    run_39F4,
    run_39FE,
    run_3A00,
    run_3A06,
    run_3A32,
    run_3A3E,
    run_3A40,
    run_3A46,
    run_3A48,
    run_3A4A,
    run_3A54,
    run_3A56,
    run_3A64,
    run_3A6C,
    run_3A74,
    run_3A96,
    run_3A9C,
    run_3AA2,
    run_3AA4,
    run_3AA8,
    run_3AAA,
    run_3AB0,
    run_3AB4,
    run_3AC2,
    run_3AC6,
    run_3AD6,
    run_3ADA,
    run_3AEE,
    run_3AF6,
    run_3B3C,
    run_3B48,
    run_3B4E,
    run_3B54,
    run_3B58,
    run_3B5C,
    run_3B60,
    run_3B68,
    run_3B6C,
    run_3B6E,
    run_3BB0,
    run_3BD4,
    run_3BDA,
    run_3BDE,
    run_3BF4,
    run_3C3E,
    run_3C44,
    run_3C4E,
    run_3C56,
    run_3C5E,
    run_3C66,
    run_3C68,
    run_3C70,
    run_3C78,
    run_3C82,
    run_3CAC,
    run_3CC8,
    run_3CD0,
    run_3CDC,
    run_3CEA,
    run_3CF8,
    run_3D00,
    run_3D0E,
    run_3D16,
    run_3D1A,
    run_3D26,
    run_3D30,
    run_3D40,
    run_3D46,
    run_3D58,
    run_3D62,
    run_3D66,
    run_3D70,
    run_3D72,
    run_3D8E,
    run_3D94,
    run_3D96,
    run_3D9C,
    run_3D9E,
    run_3DA2,
    run_3DA8,
    run_3DAE,
    run_3DBA,
    run_3DC0,
    run_3DD0,
    run_3DD4,
    run_3DE2,
    run_3DFE,
    run_3E00,
    run_3E04,
    run_3E06,
    run_3E0A,
    run_3E0C,
    run_3E12,
    run_3E18,
    run_3E2E,
    run_3E4E,
    run_3E72,
    run_3E7E,
    run_3E84,
    run_3E8C,
    run_3E92,
    run_3E9A,
    run_3EC2,
    run_3EF2,
    run_3EF8,
    run_3F12,
    run_3F16,
    run_3F1A,
    run_3F1E,
    run_3F22,
    run_3F26,
    run_3F2A,
    run_3F40,
    run_3F46,
    run_3F6E,
    run_3F78,
    run_3F7C,
    run_3F7E,
    run_3F88,
    run_3F8A,
    run_3F92,
    run_3F98,
    run_3FD8,
    run_3FE0,
    run_3FEA,
    run_3FFC,
    run_4006,
    run_400E,
    run_4016,
    run_401C,
    run_401E,
    run_4024,
    run_4048,
    run_4052,
    run_4058,
    run_4060,
    run_4062,
    run_4074,
    run_407C,
    run_408A,
    run_4092,
    run_409C,
    run_40A2,
    run_476A,
    run_476E,
    run_477A,
    run_478A,
    run_478E,
    run_479C,
    run_49A8,
    run_49B0,
    run_49B6,
    run_4B42,
    run_4B46,
    run_4B66,
    run_4B6A,
    run_4B6E,
    run_4D18,
    run_4D1C,
    run_4D30,
    run_4D34,
    run_4D40,
    run_4D44,
    run_4D48,
    run_4D4C,
    run_4D50,
    run_4D58,
    run_4D5C,
    run_4D60,
    run_4D68,
    run_4D70,
    run_4D78,
    run_4D80,
    run_4D88,
    run_4D90,
    run_4D98,
    run_4E64,
    run_4E74,
    run_4EAE,
    run_4EB4,
    run_4EBE,
    run_4EE4,
    run_4EEC,
    run_4F0A,
    run_4F16,
    run_4F1A,
    run_4F24,
    run_4F2E,
    run_4F76,
    run_4F82,
    run_4F8A,
    run_4F8E,
    run_4FCE,
    run_4FD8,
    run_4FE2,
    run_4FEA,
    run_4FFE,
    run_5002,
    run_502E,
    run_503A,
    run_504A,
    run_506E,
    run_5074,
    run_507A,
    run_5086,
    run_5092,
    run_50A2,
    run_50AC,
    run_50B4,
    run_50B8,
    run_50BC,
    run_50C6,
    run_50D0,
    run_50E2,
    run_50E6,
    run_5108,
    run_5128,
    run_513E,
    run_515E,
    run_5166,
    run_5172,
    run_517A,
    run_5186,
    run_518A,
    run_519E,
    run_51A6,
    run_51B6,
    run_51BA,
    run_51CA,
    run_51D6,
    run_51DE,
    run_51E2,
    run_51EE,
    run_51F2,
    run_522A,
    run_522E,
    run_5242,
    run_524A,
    run_525A,
    run_525E,
    run_5262,
    run_5276,
    run_527C,
    run_528A,
    run_528E,
    run_5290,
    run_5298,
    run_52A2,
    run_52AA,
    run_52AC,
    run_52B4,
    run_52C0,
    run_52CC,
    run_52D0,
    run_52F0,
    run_52FC,
    run_5304,
    run_5318,
    run_531A,
    run_5322,
    run_533A,
    run_5348,
    run_5356,
    run_5368,
    run_537A,
    run_537E,
    run_5380,
    run_5388,
    run_53AA,
    run_53AE,
    run_53C0,
    run_53CE,
    run_53D4,
    run_53F2,
    run_53F4,
    run_5404,
    run_540A,
    run_540E,
    run_5412,
    run_541A,
    run_5428,
    run_542E,
    run_543C,
    run_5444,
    run_5450,
    run_5452,
    run_5468,
    run_546C,
    run_5470,
    run_5478,
    run_5482,
    run_5486,
    run_549A,
    run_54A0,
    run_54A4,
    run_54A8,
    run_54AE,
    run_54BE,
    run_54C2,
    run_54C6,
    run_54CA,
    run_54CE,
    run_54D4,
    run_54F2,
    run_5500,
    run_550E,
    run_5516,
    run_5522,
    run_5536,
    run_553A,
    run_554A,
    run_5556,
    run_555C,
    run_5570,
    run_5578,
    run_5580,
    run_5588,
    run_558E,
    run_5592,
    run_55B2,
    run_55BC,
    run_560A,
    run_5628,
    run_5646,
    run_565E,
    run_5668,
    run_566A,
    run_5672,
    run_567C,
    run_5680,
    run_5682,
    run_5688,
    run_56A8,
    run_56CA,
    run_56D6,
    run_56DA,
    run_56E0,
    run_56E2,
    run_5700,
    run_5714,
    run_571A,
    run_5726,
    run_5728,
    run_5736,
    run_573E,
    run_5742,
    run_5744,
    run_575A,
    run_5760,
    run_576C,
    run_579A,
    run_57A6,
    run_57A8,
    run_57B6,
    run_57C0,
    run_57E2,
    run_57EA,
    run_58FC,
    run_5902,
    run_5916,
    run_5918,
    run_5928,
    run_5A38,
    run_5A54,
    run_5A66,
    run_5A6E,
    run_5A76,
    run_5A7C,
    run_5A86,
    run_5A92,
    run_5A9A,
    run_5A9E,
    run_5AB2,
    run_5ACA,
    run_5AD4,
    run_5B08,
    run_5B18,
    run_5B30,
    run_5B4A,
    run_5B50,
    run_5B58,
    run_5B66,
    run_5B72,
    run_5B78,
    run_5B82,
    run_5C32,
    run_5C56,
    run_5C78,
    run_5C7E,
    run_5C90,
    run_5C96,
    run_5CA8,
    run_5CAE,
    run_5CB4,
    run_5CDC,
    run_5CE6,
    run_5CEA,
    run_5CEE,
    run_5D10,
    run_5D36,
    run_5D46,
    run_5D54,
    run_5D64,
    run_5D74,
    run_5D7C,
    run_5D8A,
    run_5D8E,
    run_5DA2,
    run_5DB2,
    run_5DBA,
    run_5DC8,
    run_5DCC,
    run_5DDE,
    run_5E0A,
    run_5E22,
    run_5E24,
    run_5E28,
    run_5E2E,
    run_5E46,
    run_5E48,
    run_5E4C,
    run_5E52,
    run_5E6A,
    run_5E6C,
    run_5E70,
    run_5F14,
    run_5F1E,
    run_5F24,
    run_5F7E,
    run_5F88,
    run_5F8E,
    run_5F9E,
    run_5FA4,
    run_5FAE,
    run_5FB4,
    run_5FC4,
    run_5FCA,
    run_5FE2,
    run_5FF4,
};
static const u16 driver_index[DRIVER_END / 2] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 5, 0, 0,
    0, 0, 0, 0, 6, 0, 0, 0, 0, 7, 0, 8, 0, 9, 0, 0,
    0, 10, 0, 0, 0, 0, 0, 0, 11, 0, 12, 13, 0, 14, 0, 0,
    0, 0, 0, 0, 0, 15, 0, 0, 16, 0, 0, 0, 0, 17, 0, 0,
    0, 0, 18, 0, 0, 0, 19, 0, 20, 0, 0, 0, 21, 0, 0, 0,
    0, 0, 0, 0, 22, 0, 0, 0, 0, 0, 0, 0, 0, 0, 23, 0,
    24, 0, 0, 0, 0, 0, 25, 0, 26, 0, 0, 0, 0, 0, 27, 0,
    28, 0, 0, 0, 0, 0, 0, 0, 29, 0, 0, 0, 30, 0, 0, 0,
    31, 0, 0, 0, 0, 0, 32, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    33, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 34, 0, 0, 35, 0, 36, 0, 37, 38, 0, 39, 0, 0, 0, 40,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 41, 42, 0, 43, 0,
    0, 0, 0, 0, 0, 44, 45, 0, 0, 0, 0, 0, 0, 46, 47, 0,
    0, 0, 0, 0, 48, 0, 0, 0, 0, 0, 0, 49, 0, 0, 50, 0,
    0, 0, 51, 0, 52, 0, 0, 0, 53, 0, 0, 0, 54, 0, 0, 0,
    0, 55, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 56, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 57, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 58, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 59, 0,
    0, 60, 0, 0, 0, 0, 0, 61, 0, 0, 0, 0, 0, 0, 62, 0,
    0, 0, 0, 0, 0, 63, 0, 0, 64, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 65, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 66,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 67, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 68, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 69, 70, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 71, 0,
    0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 73, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 74, 0, 0, 0,
    75, 76, 0, 0, 0, 0, 77, 0, 0, 0, 78, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 79, 0, 80, 0, 0, 0, 0, 0, 81, 0,
    82, 0, 0, 0, 0, 83, 0, 84, 0, 0, 0, 85, 0, 86, 0, 0,
    0, 87, 0, 0, 0, 0, 0, 88, 0, 0, 89, 0, 0, 0, 90, 0,
    91, 92, 0, 0, 93, 0, 0, 0, 0, 94, 0, 0, 0, 0, 0, 0,
    0, 0, 95, 0, 0, 0, 0, 0, 0, 0, 0, 96, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 97, 98, 99, 100, 0, 0, 0, 0, 0, 101, 0,
    0, 0, 0, 102, 0, 0, 0, 103, 0, 0, 104, 105, 106, 0, 0, 0,
    0, 0, 107, 0, 0, 0, 0, 0, 0, 0, 108, 0, 0, 109, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 110, 0, 0, 0, 0, 111, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 112, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 113, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    114, 0, 0, 115, 0, 0, 116, 0, 117, 118, 0, 119, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 120, 0, 0, 0, 0, 0, 121, 0,
    0, 122, 0, 0, 0, 0, 0, 123, 0, 0, 0, 124, 0, 125, 0, 0,
    126, 0, 127, 0, 0, 128, 0, 129, 0, 0, 130, 0, 131, 0, 0, 132,
    0, 0, 133, 0, 0, 134, 0, 0, 0, 0, 135, 0, 0, 0, 0, 0,
    136, 0, 0, 0, 137, 0, 0, 0, 138, 0, 0, 0, 139, 0, 0, 140,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 141, 0, 0, 0, 0, 142, 0,
    143, 0, 0, 0, 144, 0, 0, 0, 145, 0, 0, 0, 146, 147, 0, 0,
    0, 0, 0, 0, 148, 0, 149, 0, 0, 0, 0, 150, 151, 0, 0, 0,
    0, 0, 0, 0, 152, 0, 0, 0, 0, 0, 0, 0, 0, 153, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 154, 0, 0, 0, 0,
    0, 155, 0, 0, 156, 0, 0, 0, 0, 0, 157, 158, 0, 0, 0, 0,
    0, 159, 160, 161, 0, 0, 0, 0, 0, 0, 0, 0, 162, 0, 163, 0,
    0, 0, 0, 164, 0, 0, 0, 0, 0, 0, 165, 0, 166, 0, 0, 0,
    0, 167, 0, 168, 0, 169, 0, 170, 0, 171, 0, 172, 0, 0, 0, 173,
    0, 0, 174, 0, 0, 0, 0, 175, 0, 0, 0, 0, 176, 0, 0, 0,
    0, 177, 0, 0, 0, 0, 0, 0, 0, 0, 0, 178, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 179, 180, 0, 181, 0, 0, 0, 182, 183, 0, 0,
    184, 0, 0, 185, 0, 0, 0, 0, 0, 0, 0, 0, 0, 186, 0, 0,
    0, 0, 187, 0, 0, 188, 0, 189, 190, 0, 0, 0, 191, 0, 0, 192,
    0, 193, 0, 0, 0, 0, 0, 0, 0, 0, 0, 194, 0, 0, 0, 0,
    0, 195, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 196, 0,
    0, 0, 0, 0, 197, 0, 0, 198, 199, 0, 0, 0, 0, 0, 0, 200,
    0, 201, 0, 0, 0, 202, 0, 0, 0, 203, 204, 0, 0, 0, 0, 0,
    0, 0, 205, 0, 0, 0, 0, 0, 0, 0, 206, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 207, 0, 0, 0, 208, 0, 209, 0, 0,
    0, 210, 0, 0, 0, 0, 211, 212, 0, 0, 0, 213, 0, 0, 0, 0,
    214, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 215,
    0, 0, 0, 216, 0, 0, 0, 0, 217, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    218, 0, 0, 0, 0, 0, 0, 0, 0, 219, 0, 0, 0, 220, 0, 0,
    0, 0, 0, 221, 0, 222, 0, 223, 0, 224, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 225,
    0, 0, 0, 226, 0, 0, 0, 0, 0, 0, 227, 0, 0, 228, 0, 0,
    0, 229, 0, 230, 0, 0, 0, 0, 0, 231, 0, 0, 0, 0, 0, 232,
    0, 0, 0, 0, 0, 0, 0, 233, 0, 234, 0, 235, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 236, 0, 237, 0, 238, 0, 239,
    240, 0, 0, 241, 0, 242, 0, 0, 0, 0, 0, 0, 0, 0, 0, 243,
    0, 244, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    245, 246, 247, 0, 0, 0, 0, 0, 0, 0, 0, 248, 0, 0, 0, 249,
    0, 0, 0, 0, 250, 251, 0, 0, 0, 252, 0, 0, 253, 0, 0, 0,
    0, 0, 254, 0, 0, 0, 0, 255, 0, 0, 256, 257, 0, 0, 0, 258,
    0, 0, 259, 0, 0, 0, 260, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 261, 0, 0, 0, 262, 263, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 264, 0, 265, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 266, 0, 267, 0, 0, 0, 0, 268, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 269, 0, 270, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 271, 0, 272, 0, 0, 0, 0, 273, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 274, 0, 0, 275, 0, 276, 0, 0, 0, 0, 0, 277, 0,
    0, 0, 278, 0, 0, 0, 279, 0, 0, 0, 0, 280, 281, 0, 0, 0,
    0, 282, 283, 0, 0, 0, 0, 284, 285, 0, 0, 0, 0, 0, 286, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 287, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 288,
    0, 0, 0, 0, 0, 289, 0, 290, 0, 291, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 292, 293, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 294, 0, 0, 0, 0, 0, 0,
    0, 295, 296, 0, 0, 0, 0, 0, 0, 297, 0, 0, 0, 298, 0, 0,
    0, 0, 0, 299, 0, 0, 0, 0, 0, 0, 300, 0, 301, 0, 0, 0,
    302, 0, 0, 0, 0, 0, 303, 0, 0, 0, 304, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 305, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 306, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 307,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 308, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 309, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 310, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 311, 0, 0, 0, 0, 0, 312, 0, 313, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 314, 0, 0, 0, 315, 0, 0, 0,
    0, 0, 0, 0, 0, 316, 0, 0, 317, 0, 0, 318, 0, 319, 0, 320,
    0, 0, 321, 0, 0, 322, 0, 0, 323, 0, 0, 0, 0, 0, 0, 324,
    0, 0, 0, 0, 0, 325, 0, 0, 0, 326, 0, 327, 0, 0, 328, 0,
    0, 0, 0, 0, 0, 329, 0, 330, 0, 0, 0, 0, 331, 0, 0, 0,
    0, 0, 0, 0, 0, 332, 0, 0, 333, 334, 0, 335, 0, 0, 0, 0,
    336, 0, 0, 337, 0, 0, 338, 0, 0, 0, 339, 0, 0, 0, 340, 0,
    0, 0, 341, 0, 0, 0, 342, 0, 0, 0, 0, 343, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 344, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 345, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 346, 347, 0, 0, 0, 348, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 349, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 350, 0, 0, 0, 0, 0, 0, 0, 0, 351, 0, 0, 352, 0, 0,
    0, 353, 0, 0, 354, 0, 0, 0, 0, 355, 0, 0, 0, 356, 0, 357,
    0, 0, 0, 358, 0, 0, 0, 359, 0, 0, 0, 0, 0, 360, 0, 0,
    0, 0, 0, 0, 0, 361, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 362, 0, 363, 0, 0, 0, 0, 0, 364, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 365, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 366,
    0, 0, 367, 0, 0, 368, 0, 0, 0, 369, 0, 0, 0, 370, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    371, 0, 0, 372, 373, 0, 374, 0, 0, 0, 0, 0, 0, 375, 0, 0,
    0, 376, 377, 0, 0, 0, 0, 0, 378, 0, 0, 379, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 380, 0, 0, 0, 381, 0, 382, 0, 383, 0, 0,
    0, 384, 0, 0, 0, 0, 0, 0, 0, 385, 0, 0, 0, 386, 0, 0,
    0, 387, 0, 0, 0, 388, 0, 0, 0, 0, 389, 0, 0, 0, 0, 0,
    0, 0, 0, 390, 0, 0, 0, 391, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 392, 0, 0, 0, 393, 0, 0, 0, 394, 0, 0, 0, 395, 0, 0,
    0, 396, 0, 0, 0, 397, 0, 0, 0, 398, 0, 0, 0, 399, 0, 0,
    400, 0, 0, 0, 0, 0, 0, 401, 0, 402, 0, 403, 0, 0, 0, 404,
    405, 0, 0, 0, 0, 0, 0, 0, 0, 406, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 407, 0, 408, 0, 0, 0, 0, 0, 0, 409, 0,
    0, 0, 410, 0, 411, 0, 0, 0, 0, 0, 412, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 413, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 414, 415, 0, 0, 0,
    0, 0, 0, 416, 0, 417, 0, 0, 0, 418, 0, 0, 0, 0, 0, 0,
    419, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 420,
    0, 0, 0, 0, 0, 0, 0, 421, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 422, 0, 0, 423, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 424, 0, 425, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 426, 0, 0, 427, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    428, 0, 0, 0, 0, 429, 0, 430, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 431, 0, 0,
    0, 0, 0, 432, 0, 0, 0, 0, 0, 433, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 434, 0, 0, 435, 0, 0, 436, 0, 0, 437, 0,
    0, 0, 0, 0, 0, 0, 438, 0, 0, 0, 0, 439, 0, 0, 0, 0,
    0, 440, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 441, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 442, 0, 0, 0, 0, 0, 443,
    0, 0, 0, 0, 444, 0, 0, 0, 0, 0, 0, 445, 0, 0, 0, 0,
    0, 446, 0, 0, 0, 0, 0, 447, 448, 0, 0, 0, 449, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 450, 0, 0, 0,
    0, 0, 0, 0, 451, 0, 0, 0, 452, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 453, 0, 0, 0, 454, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 455, 0, 0, 0, 0, 456, 0, 0, 0, 0, 457,
    0, 0, 458, 0, 459, 0, 0, 0, 0, 0, 0, 0, 460, 0, 461, 0,
    462, 0, 463, 0, 0, 464, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 465, 0, 0, 0, 466, 0, 0, 467, 468, 0, 0, 469, 0, 0, 470,
    0, 0, 0, 0, 0, 471, 0, 0, 472, 0, 0, 473, 0, 0, 474, 0,
    0, 0, 0, 0, 475, 0, 476, 0, 0, 477, 0, 0, 478, 0, 0, 479,
    0, 0, 0, 0, 0, 0, 480, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 481, 0, 0, 482, 483, 0, 0, 484, 0, 0, 0, 0, 485,
    0, 0, 0, 0, 0, 486, 0, 487, 0, 0, 0, 488, 0, 0, 0, 489,
    490, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 491, 0, 0, 0, 0, 0, 0, 0, 0, 492, 0, 493,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 494, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 495, 0, 496, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 497, 0, 0, 498, 0, 0, 0, 0, 0,
    0, 499, 0, 500, 0, 0, 0, 0, 501, 0, 0, 502, 0, 503, 0, 0,
    0, 0, 0, 0, 504, 0, 0, 0, 0, 505, 0, 0, 0, 0, 506, 0,
    0, 0, 0, 0, 0, 507, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 508, 0, 0, 0,
    0, 509, 0, 0, 0, 0, 510, 0, 0, 511, 0, 0, 0, 0, 0, 0,
    0, 0, 512, 513, 514, 0, 0, 0, 0, 0, 515, 0, 0, 0, 0, 516,
    517, 0, 0, 518, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 519, 0, 0, 0, 0, 0, 520,
    521, 0, 0, 522, 523, 524, 0, 0, 0, 0, 525, 526, 0, 0, 0, 0,
    0, 0, 527, 0, 0, 0, 528, 0, 0, 0, 529, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 530, 0, 0, 531, 0,
    0, 532, 533, 0, 534, 535, 0, 0, 536, 0, 537, 0, 0, 0, 0, 0,
    0, 538, 0, 539, 0, 0, 0, 0, 0, 0, 0, 540, 0, 541, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 542, 0, 0, 0, 543, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 544, 0,
    0, 0, 0, 0, 545, 0, 0, 546, 0, 0, 547, 0, 548, 0, 549, 0,
    550, 0, 0, 0, 551, 0, 552, 553, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 554, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 555, 0, 0, 556, 0, 557,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 558, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 559,
    0, 0, 560, 0, 0, 0, 0, 561, 0, 0, 0, 562, 0, 0, 0, 563,
    0, 0, 0, 564, 565, 0, 0, 0, 566, 0, 0, 0, 567, 0, 0, 0,
    0, 568, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 569, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 570, 0, 0, 0, 571, 0, 0, 0, 0, 0, 572, 0,
    0, 0, 0, 0, 0, 573, 0, 0, 0, 0, 0, 0, 574, 0, 0, 0,
    575, 0, 0, 0, 0, 0, 0, 576, 0, 0, 0, 577, 0, 578, 0, 0,
    0, 0, 0, 579, 0, 0, 0, 0, 580, 0, 0, 0, 0, 0, 0, 0,
    581, 0, 0, 582, 0, 0, 0, 0, 0, 0, 0, 0, 583, 0, 0, 0,
    0, 584, 0, 585, 0, 0, 0, 0, 586, 587, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 588, 0, 0, 589, 590, 0, 0, 591, 592,
    0, 593, 0, 0, 594, 0, 0, 595, 0, 0, 0, 0, 0, 596, 0, 0,
    597, 0, 0, 0, 0, 0, 0, 0, 598, 0, 599, 0, 0, 0, 0, 0,
    0, 600, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 601,
    602, 0, 603, 604, 0, 605, 606, 0, 0, 607, 0, 0, 608, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 609, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 610, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 611, 0, 0, 0, 0, 0, 612,
    0, 0, 613, 0, 0, 0, 614, 0, 0, 615, 0, 0, 0, 616, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 617, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 618, 0, 0, 619, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 620, 0, 621, 0, 622, 0, 623,
    0, 624, 0, 625, 0, 626, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    627, 0, 0, 628, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 629, 0, 0, 0, 0, 630, 0, 631, 632,
    0, 0, 0, 0, 633, 634, 0, 0, 0, 635, 0, 0, 636, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 637, 0, 0, 0,
    638, 0, 0, 0, 0, 639, 0, 0, 0, 0, 0, 0, 0, 0, 640, 0,
    0, 0, 0, 641, 0, 0, 0, 642, 0, 0, 0, 643, 0, 0, 644, 645,
    0, 0, 646, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 647, 0, 0, 0, 0, 648, 0, 0, 649, 0, 0, 0,
    650, 651, 0, 0, 0, 0, 0, 0, 0, 0, 652, 0, 0, 0, 653, 0,
    0, 0, 0, 0, 0, 654, 0, 0, 0, 655, 0, 0, 0, 0, 656, 0,
    0, 657, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 658, 0, 659, 0, 0, 0, 0, 0, 660, 0, 0,
    0, 0, 0, 0, 0, 661, 0, 662, 0, 0, 0, 0, 0, 0, 663, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 664, 0, 0, 0, 665, 0, 0, 666, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 667, 0, 668, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 669, 0, 670, 0, 671, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 672, 0, 673, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 674, 0, 675, 0, 0, 0, 0, 0,
    676, 0, 677, 0, 678, 0, 679, 0, 680, 0, 0, 0, 681, 0, 682, 0,
    683, 0, 0, 0, 684, 0, 0, 0, 685, 0, 0, 0, 686, 0, 0, 0,
    687, 0, 0, 0, 688, 0, 0, 0, 689, 0, 0, 0, 690, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 691, 0, 0, 0, 0, 0, 0, 0, 692, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 693, 0, 0, 694, 0, 0, 0, 0, 695,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 696, 0, 0, 0, 697, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 698, 0, 0, 0, 0, 0, 699, 0, 700, 0, 0,
    0, 0, 701, 0, 0, 0, 0, 702, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 703, 0, 0, 0, 0,
    0, 704, 0, 0, 0, 705, 0, 706, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 707, 0, 0, 0, 0, 708, 0, 0, 0,
    0, 709, 0, 0, 0, 710, 0, 0, 0, 0, 0, 0, 0, 0, 0, 711,
    0, 712, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 713, 0, 0, 0, 0, 0, 714, 0, 0,
    0, 0, 0, 0, 0, 715, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 716, 0, 0, 717, 0, 0, 718, 0, 0,
    0, 0, 0, 719, 0, 0, 0, 0, 0, 720, 0, 0, 0, 0, 0, 0,
    0, 721, 0, 0, 0, 0, 722, 0, 0, 0, 723, 0, 724, 0, 725, 0,
    0, 0, 0, 726, 0, 0, 0, 0, 727, 0, 0, 0, 0, 0, 0, 0,
    0, 728, 0, 729, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 730, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 731, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 732,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 733,
    0, 0, 0, 734, 0, 0, 0, 0, 0, 735, 0, 0, 0, 736, 0, 0,
    0, 0, 0, 737, 0, 738, 0, 0, 0, 0, 0, 0, 0, 0, 0, 739,
    0, 0, 0, 740, 0, 0, 0, 0, 0, 0, 0, 741, 0, 742, 0, 0,
    0, 0, 0, 0, 0, 743, 0, 0, 0, 0, 0, 744, 0, 0, 0, 745,
    0, 746, 0, 0, 0, 0, 0, 747, 0, 748, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 749, 0, 750, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 751, 0, 0, 0, 752, 0, 0, 0, 0, 0, 0, 0, 753, 0, 754,
    0, 755, 0, 0, 0, 0, 0, 0, 0, 0, 0, 756, 0, 0, 757, 0,
    0, 0, 0, 0, 0, 758, 0, 759, 760, 0, 0, 0, 761, 0, 0, 0,
    0, 762, 0, 0, 0, 763, 764, 0, 0, 0, 765, 0, 0, 0, 0, 0,
    766, 0, 0, 0, 0, 0, 767, 0, 768, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 769, 0, 0, 0, 0, 0, 770, 0,
    0, 0, 771, 0, 0, 0, 0, 0, 0, 0, 0, 0, 772, 773, 0, 0,
    0, 774, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 775, 0, 0,
    0, 0, 0, 0, 776, 0, 0, 0, 0, 0, 0, 777, 0, 0, 0, 0,
    0, 0, 0, 0, 778, 0, 0, 0, 0, 0, 0, 0, 0, 779, 0, 780,
    781, 0, 0, 0, 782, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 783, 0, 784, 0, 0, 0, 0, 0, 0, 0, 0,
    785, 0, 0, 0, 0, 0, 0, 786, 0, 0, 787, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 788, 789, 0, 0, 0, 0, 0,
    0, 0, 790, 0, 0, 791, 0, 792, 0, 793, 0, 0, 0, 794, 0, 0,
    0, 0, 0, 0, 795, 0, 0, 796, 0, 0, 0, 0, 0, 0, 797, 0,
    0, 0, 798, 0, 0, 0, 0, 0, 799, 800, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 801, 0, 802, 0, 803, 0, 0, 0, 804, 0, 0, 0,
    0, 805, 0, 806, 0, 0, 0, 0, 0, 0, 0, 0, 0, 807, 0, 0,
    808, 0, 809, 0, 810, 0, 0, 811, 0, 0, 0, 0, 0, 0, 0, 812,
    0, 813, 0, 814, 0, 815, 0, 816, 0, 0, 817, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 818, 0, 0, 0, 0, 0, 0,
    819, 0, 0, 0, 0, 0, 0, 820, 0, 0, 0, 821, 0, 0, 0, 0,
    0, 822, 0, 0, 0, 0, 0, 0, 0, 0, 0, 823, 0, 824, 0, 0,
    0, 0, 0, 0, 0, 825, 0, 0, 0, 0, 0, 826, 0, 0, 827, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 828, 0, 0, 0, 829, 0, 0, 0,
    830, 0, 0, 0, 831, 0, 0, 832, 0, 833, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 834, 0, 0, 0, 0, 835, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 836, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 837, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 838, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 839,
    0, 0, 0, 0, 840, 841, 0, 0, 0, 842, 0, 0, 0, 0, 843, 0,
    844, 845, 0, 0, 846, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 847, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 848, 0, 0, 0, 0, 0, 849, 0, 850, 0, 0,
    851, 852, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    853, 0, 0, 0, 0, 0, 0, 0, 0, 0, 854, 0, 0, 855, 0, 0,
    0, 0, 0, 856, 857, 0, 0, 0, 0, 0, 0, 858, 0, 0, 0, 859,
    0, 860, 861, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 862, 0, 0,
    863, 0, 0, 0, 0, 0, 864, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 865, 0, 0,
    0, 0, 0, 866, 867, 0, 0, 0, 0, 0, 0, 868, 0, 0, 0, 0,
    869, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 870, 0, 0, 0, 871, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 872, 0,
    0, 873, 0, 0, 0, 0, 0, 0, 0, 0, 0, 874, 875, 0, 0, 0,
    0, 0, 0, 0, 876, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 877, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 878, 0, 0, 0, 0, 0,
    0, 0, 0, 879, 0, 0, 0, 880, 0, 0, 0, 881, 0, 0, 882, 0,
    0, 0, 0, 883, 0, 0, 0, 0, 0, 884, 0, 0, 0, 885, 0, 886,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 887, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 888, 0, 0, 0, 0, 889, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 890, 0, 0, 0, 0, 0, 0, 0, 891, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 892, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 893, 0, 0, 894, 0, 0, 0, 895, 0, 0, 0,
    0, 0, 0, 896, 0, 0, 0, 0, 0, 897, 0, 0, 898, 0, 0, 0,
    0, 899, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 900, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 901, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 902, 0, 0, 903,
    0, 0, 0, 0, 0, 0, 0, 0, 904, 0, 0, 905, 0, 0, 0, 0,
    0, 0, 0, 0, 906, 0, 0, 907, 0, 0, 908, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 909, 0,
    0, 0, 0, 910, 0, 911, 0, 912, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 913, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 914, 0, 0, 0, 0,
    0, 0, 0, 915, 0, 0, 0, 0, 0, 0, 916, 0, 0, 0, 0, 0,
    0, 0, 917, 0, 0, 0, 0, 0, 0, 0, 918, 0, 0, 0, 919, 0,
    0, 0, 0, 0, 0, 920, 0, 921, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 922, 0, 0, 0, 0, 0, 0, 0, 923, 0, 0, 0, 924, 0, 0,
    0, 0, 0, 0, 925, 0, 926, 0, 0, 0, 0, 0, 0, 0, 0, 927,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 928, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 929, 930, 0, 931, 0, 0, 932, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 933, 934, 0, 935, 0, 0, 936, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 937, 938, 0, 939, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 940, 0, 0, 0, 0, 941,
    0, 0, 942, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 943,
    0, 0, 0, 0, 944, 0, 0, 945, 0, 0, 0, 0, 0, 0, 0, 946,
    0, 0, 947, 0, 0, 0, 0, 948, 0, 0, 949, 0, 0, 0, 0, 0,
    0, 0, 950, 0, 0, 951, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 952, 0, 0, 0, 0, 0, 0, 0, 0, 953, 0, 0, 0, 0, 0,
};
