/* What both shaders read: a copy of the Saturn's video memory, high byte first as it was */
#ifdef LEAN                                 /* in textures: a phone's card reads those much faster than buffers */
layout(set = 2, binding = FIRST_BUFFER) uniform highp usampler2D vdp1_words;    /* 512 across */
layout(set = 2, binding = FIRST_BUFFER + 1) uniform highp usampler2D vdp2_words;
layout(set = 2, binding = FIRST_BUFFER + 2) uniform highp usampler2D rest_words;    /* 256 across */
#define VDP1(n) texelFetch(vdp1_words, ivec2((n) & 511u, (n) >> 9), 0).r
#define VDP2(n) texelFetch(vdp2_words, ivec2((n) & 511u, (n) >> 9), 0).r
#define REST(n) texelFetch(rest_words, ivec2(uint(n) & 255u, uint(n) >> 8), 0).r
#else
layout(std430, set = 2, binding = FIRST_BUFFER) readonly buffer Vdp1 { uint vdp1[]; };
layout(std430, set = 2, binding = FIRST_BUFFER + 1) readonly buffer Vdp2 { uint vdp2[]; };
/* the colors, 2048 of them as 0x00BBGGRR, then VDP2's registers one to each place */
layout(std430, set = 2, binding = FIRST_BUFFER + 2) readonly buffer Rest { uint rest[]; };
#define VDP1(n) vdp1[n]
#define VDP2(n) vdp2[n]
#define REST(n) rest[n]
#endif

uint half_of(uint word, uint at) { return (at & 2u) != 0u ? (word >> 24 & 255u) | (word >> 8 & 0xFF00u)
                                                          : (word >> 8 & 255u) | (word << 8 & 0xFF00u); }
uint vdp1_16(uint at) { return half_of(VDP1(at >> 2 & 0x1FFFFu), at); }
uint vdp1_8(uint at) { return VDP1(at >> 2 & 0x1FFFFu) >> ((at & 3u) * 8u) & 255u; }
uint vdp2_16(uint at) { return half_of(VDP2(at >> 2 & 0x1FFFFu), at); }
uint vdp2_8(uint at) { return VDP2(at >> 2 & 0x1FFFFu) >> ((at & 3u) * 8u) & 255u; }
uint vdp2_32(uint at) { return vdp2_16(at) << 16 | vdp2_16(at + 2u); }
#ifdef LEAN                                 /* where a phone's card reads them much faster: some dots need a hundred of them */
layout(std140, set = 3, binding = 1) uniform Registers { uvec4 registers[36]; };
uint reg(uint at) { return registers[at >> 3][at >> 1 & 3u]; }
#else
uint reg(uint at) { return REST(2048u + (at >> 1)); }
#endif

vec3 rgb555(uint c) { return vec3(float(c & 31u), float(c >> 5 & 31u), float(c >> 10 & 31u)) / 31.0; }
vec3 color_of(uint number) { uint c = REST(number & 2047u);
                             return vec3(float(c & 255u), float(c >> 8 & 255u), float(c >> 16 & 255u)) / 255.0; }
