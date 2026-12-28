#version 450
#extension GL_GOOGLE_include_directive : require
#ifdef KEPT
#define FIRST_BUFFER 8
#else
#define FIRST_BUFFER 2
#endif
#include "saturn.glsl"
/* LEAN: for phones. Nothing is written twice, because some drivers copy every called function and never finish. No "Drawn".
 * ANEW: LEAN with "Drawn". SKY: only the sky, all around.
 * BARE: LEAN for where no scroll screen has a dot, ONE: where only the one options.x names has: render.c looks where (panels_where).
 * DOTS and KEPT: ANEW in two steps. DOTS writes the layers' dots, edges.frag finds the edges, KEPT draws with both. */
/* VDP2: the scroll screens, the turning screen, and VDP1's picture among them by priority */
layout(location = 0) in vec2 at;
layout(location = 0) out vec4 color_out;
#ifdef DOTS
layout(location = 1) out vec2 kind_out;     /* 1: in front, 2: its color is calculated; how much of it is water */
#elif !defined(SKY)
layout(location = 1) out vec4 scene_out;    /* what shines; how much of the dot is no panel */
layout(location = 2) out vec4 world_out;    /* the picture without the panels; how much of it is water */
#endif
layout(set = 2, binding = 0) uniform sampler2D sprite_color;
layout(set = 2, binding = 1) uniform sampler2D sprite_kind;
layout(set = 3, binding = 0) uniform Frame {
    vec4 size;                              /* of the picture in VDP2's dots */
    uvec4 options;                          /* x: in ONE its scroll screen, y: smooth textures, z: calm ground, w: the stage from 1 on */
    vec4 sides;                             /* dots more at each side, how far the panels are there, 0 to 1; dots more above and below; glow */
    vec4 world;                             /* the field of view: a dot of the world for so many of the picture; its middle
                                             * w 1: only the sky is drawn, all around: y: the dot in the middle, z: at the horizon */
    vec4 turning[14];                       /* two rotation parameter tables, 28 numbers each (motion.c) */
#if defined(DOTS) || defined(KEPT)
    ivec4 room[2];                          /* of the ground and of the sky: the dots that are kept, from and to */
    ivec4 region;                           /* DOTS: the layer, 4: the ground, 5: the sky; where it goes. KEPT: how large each scroll
                                               screen's place is, how many are beside each other */
#endif
};

#ifdef KEPT
layout(set = 2, binding = 2) uniform sampler2D panel_dots;      /* of the scroll screens, four dots more around each */
layout(set = 2, binding = 3) uniform sampler2D panel_kinds;
layout(set = 2, binding = 4) uniform sampler2D panel_edges;
layout(set = 2, binding = 5) uniform sampler2D ground_dots;     /* of the turning screen: the ground, going around after 1024; below it the sky */
layout(set = 2, binding = 6) uniform sampler2D ground_kinds;
layout(set = 2, binding = 7) uniform sampler2D ground_edges;
#include "kept.glsl"
#endif

struct Dot { vec3 color; uint tile; uint number; bool there; bool special; bool rgb; };

float signed_fixed(uint high, uint low, uint bits)
{
    int h = int(high << (32u - bits)) >> int(32u - bits);
    return float(h) + float(low >> 8) / 256.0;
}

/* a cell's dot, or a bitmap's; format: 0: 16 colors, 1: 256, 2: 2048, 3: RGB of 16 bits, 4: of 32 */
Dot texel(uint base, uint index, uint format, uint palette, uint offset, bool see_through)
{
    Dot d;
    uint n;
    d.rgb = false;
    d.tile = 0u;
    d.special = false;
    d.number = 0u;
    if (format == 0u) {
        uint b = vdp2_8(base + (index >> 1));
        n = (index & 1u) != 0u ? b & 15u : b >> 4;
        d.there = n != 0u || !see_through;
        d.number = (palette << 4) + n + offset;
    } else if (format == 1u) {
        n = vdp2_8(base + index);
        d.there = n != 0u || !see_through;
        d.number = ((palette & 0x70u) << 4) + n + offset;
    } else if (format == 2u) {
        n = vdp2_16(base + index * 2u) & 0x7FFu;
        d.there = n != 0u || !see_through;
        d.number = n + offset;
    } else if (format == 3u) {
        n = vdp2_16(base + index * 2u);
        d.there = (n & 0x8000u) != 0u || !see_through;
        d.rgb = true;
        d.color = rgb555(n);
        return d;
    } else {
        n = vdp2_32(base + index * 4u);
        d.there = (n & 0x80000000u) != 0u || !see_through;
        d.rgb = true;
        d.color = vec3(float(n & 255u), float(n >> 8 & 255u), float(n >> 16 & 255u)) / 255.0;
        return d;
    }
    d.color = color_of(d.number);
    return d;
}

/* The dot at a place of a screen made of cells: characters of 1 or 4 cells, pages of 64 by 64 cells, planes of 1, 2 or
 * 4 pages, and planes side by side */
Dot cells(ivec2 p, uint format, bool two, uint pattern, uint plane_size, uint map_high, uint maps_at, int across, int down,
          uint offset, bool see_through, out bool front)
{
    ivec2 pages = ivec2((plane_size & 1u) != 0u ? 2 : 1, (plane_size & 2u) != 0u ? 2 : 1);
    ivec2 whole = pages * 512 * ivec2(across, down);
    p = ivec2(p.x & (whole.x - 1), p.y & (whole.y - 1));
    ivec2 plane = p / (pages * 512);
    p -= plane * pages * 512;
    uint which = uint(plane.y * across + plane.x);
    uint map = reg(maps_at + (which & ~1u)) >> ((which & 1u) * 8u) & 63u;
    ivec2 page = p / 512;
    p -= page * 512;

    bool one_word = (pattern & 0x8000u) != 0u;
    uint side = two ? 32u : 64u, cell_shift = two ? 4u : 3u;
    uint page_bytes = side * side * (one_word ? 2u : 4u);
    uint number = (map_high << 6 | map) & ~uint(pages.x * pages.y - 1);
    uint base = number * page_bytes + uint(page.y * pages.x + page.x) * page_bytes;
    uvec2 c = uvec2(p) >> cell_shift;
    uint entry = base + (c.y * side + c.x) * (one_word ? 2u : 4u);
    uvec2 inside = uvec2(p) & ((1u << cell_shift) - 1u);
    uint name, palette;
    bool flip_x = false, flip_y = false, special_color = false;

    front = false;
    if (one_word) {
        uint e = vdp2_16(entry), extra = pattern & 31u;
        front = (pattern & 0x200u) != 0u;
        special_color = (pattern & 0x100u) != 0u;
        palette = format == 0u ? (e >> 12) | (pattern >> 5 & 7u) << 4 : (e >> 12 & 7u) << 4;
        if ((pattern & 0x4000u) == 0u) {
            flip_y = (e & 0x800u) != 0u;
            flip_x = (e & 0x400u) != 0u;
            name = two ? (e & 0x3FFu) << 2 | (extra & 3u) | (extra >> 2 & 7u) << 12 : (e & 0x3FFu) | extra << 10;
        } else
            name = two ? (e & 0xFFFu) << 2 | (extra & 3u) | (extra >> 4 & 1u) << 14 : (e & 0xFFFu) | (extra >> 2 & 7u) << 12;
    } else {
        uint e = vdp2_16(entry);
        name = vdp2_16(entry + 2u) & 0x7FFFu;
        palette = e & 127u;
        flip_y = (e & 0x8000u) != 0u;
        flip_x = (e & 0x4000u) != 0u;
        front = (e & 0x2000u) != 0u;
        special_color = (e & 0x1000u) != 0u;
    }
    uint most = (1u << cell_shift) - 1u;
    if (flip_x) inside.x = most - inside.x;
    if (flip_y) inside.y = most - inside.y;
    uint cell_bytes = format == 0u ? 32u : format == 1u ? 64u : format < 4u ? 128u : 256u;
    uint cell = two ? (inside.y >> 3) * 2u + (inside.x >> 3) : 0u;
    Dot d = texel(name * 32u + cell * cell_bytes, (inside.y & 7u) * 8u + (inside.x & 7u), format, palette, offset, see_through);
    d.special = special_color;
    d.tile = palette << 16 | name;
    return d;
}

Dot bitmap(ivec2 p, uint format, uint size, uint map_high, uint palette, uint offset, bool see_through)
{
    ivec2 whole = ivec2((size & 2u) != 0u ? 1024 : 512, (size & 1u) != 0u ? 512 : 256);
    p &= whole - 1;
    Dot d = texel((map_high & 7u) << 17, uint(p.y * whole.x + p.x), format, (palette & 7u) << 4, offset, see_through);
    d.special = (palette & 16u) != 0u;
    return d;
}

bool in_window(uint number, vec2 p)
{
    uint a = 0xC0u + number * 8u;
    float line = p.y;
    vec2 from = vec2(float(reg(a) & 1023u), float(reg(a + 2u) & 511u)), to = vec2(float(reg(a + 4u) & 1023u), float(reg(a + 6u) & 511u));
    bool wide = (reg(0u) & 2u) != 0u;
    uint table = reg(0xD8u + number * 4u);
    if ((table & 0x8000u) != 0u) {
        uint t = ((table & 7u) << 16 | reg(0xDAu + number * 4u)) << 1;
        t += uint(p.y) * 4u;
        from.x = float(vdp2_16(t) & 1023u);
        to.x = float(vdp2_16(t + 2u) & 1023u);
    }
    if (!wide) {
        from.x = floor(from.x / 2.0);
        to.x = floor(to.x / 2.0);
    }
    return p.x >= from.x && p.x < to.x + 1.0 && line >= from.y && line < to.y + 1.0;
}

/* Is a screen hidden here? how: its byte of WCTLA to WCTLD */
bool hidden(uint how, vec2 p)
{
    p = clamp(p, vec2(0), size.xy - 2.0 * sides.xz - 0.5);          /* what is more belongs to the edge */
    bool all = (how & 128u) != 0u, result = all;
    if ((how & 0x2Au) == 0u)
        return false;
    if ((how & 2u) != 0u) {
        bool w = in_window(0u, p) != ((how & 1u) != 0u);
        result = w;
        if ((how & 8u) != 0u) {
            bool v = in_window(1u, p) != ((how & 4u) != 0u);
            result = all ? w && v : w || v;
        }
    } else if ((how & 8u) != 0u)
        result = in_window(1u, p) != ((how & 4u) != 0u);
    return result;
}

vec2 mosaic(uint bit, vec2 p)
{
    uint m = reg(0x22u);
    if ((m >> bit & 1u) != 0u) {
        vec2 s = vec2(float((m >> 8 & 15u) + 1u), float((m >> 12) + 1u));
        p = floor(p / s) * s + 0.5;
    }
    return p;
}

struct Layer { vec3 color; uint priority; float ratio; bool mixes; bool offset; bool second; float cover; float scene; vec3 shine; float water; };
#ifdef LEAN
/* The four front layers, in four variables: phones keep arrays in slow memory. The last three bits of a priority say which
 * layer it was */
struct Small { vec3 color; uint bits; };    /* priority + 1 from bit 25 on, 0: none; the ratio from bit 19, flags from bit 15, the cover */
Small small_0 = Small(vec3(0), 0u), small_1 = Small(vec3(0), 0u), small_2 = Small(vec3(0), 0u), small_3 = Small(vec3(0), 0u);
float turning_water = 0.0;
vec3 sprite_shine = vec3(0);

void add(Layer l)
{
    Small n = Small(l.color, (l.priority + 1u) << 25 | uint(l.ratio * 32.0) << 19 | (l.mixes ? 1u << 15 : 0u) | (l.offset ? 1u << 16 : 0u) |
                    (l.second ? 1u << 17 : 0u) | (l.scene > 0.5 ? 1u << 18 : 0u) | uint(l.cover * 32640.0 + 0.5));
    uint p = n.bits >> 25;
    if ((l.priority & 7u) == 7u)
        sprite_shine = l.shine;
    else if ((l.priority & 7u) == 5u)
        turning_water = l.water;
    if (p <= small_3.bits >> 25)
        return;
    if (p <= small_2.bits >> 25) {
        small_3 = n;
        return;
    }
    small_3 = small_2;
    if (p <= small_1.bits >> 25) {
        small_2 = n;
        return;
    }
    small_2 = small_1;
    if (p <= small_0.bits >> 25) {
        small_1 = n;
        return;
    }
    small_1 = small_0;
    small_0 = n;
}

Layer whole_of(Small n)
{
    Layer l;
    l.color = n.color;
    l.priority = (n.bits >> 25) - 1u;
    l.ratio = float(n.bits >> 19 & 63u) / 32.0;
    l.mixes = (n.bits >> 15 & 1u) != 0u;
    l.offset = (n.bits >> 16 & 1u) != 0u;
    l.second = (n.bits >> 17 & 1u) != 0u;
    l.scene = (n.bits >> 18 & 1u) != 0u ? 1.0 : 0.0;
    l.cover = float(n.bits & 0x7FFFu) / 32640.0;
    l.shine = (l.priority & 7u) == 7u ? sprite_shine : vec3(0);
    l.water = (l.priority & 7u) == 5u ? turning_water : 0.0;
    return l;
}
#else
Layer best[4];
int count = 0;

/* The four in front, sorted */
void add(Layer l)
{
    int i = count < 4 ? count : 3;
    if (count == 4 && l.priority <= best[3].priority)
        return;
    for (; i > 0 && l.priority > best[i - 1].priority; i--)
        best[i] = best[i - 1];
    best[i] = l;
    if (count < 4)
        count++;
}
#endif

Dot turning_dot(ivec2 whole, uint number, uint character, out bool front);

Dot scroll_dot(uint n, ivec2 whole, uint character, uint format, out bool front)
{
    bool see_through = (reg(0x20u) >> (8u + n) & 1u) == 0u;
    uint offset = (reg(0xE4u) >> (n * 4u) & 7u) << 8, map_high = reg(0x3Cu) >> (n * 4u) & 7u;
    front = false;
    if (n < 2u && (character & 2u) != 0u)
        return bitmap(whole, format, character >> 2 & 3u, map_high, reg(0x2Cu) >> (n * 8u), offset, see_through);
    return cells(whole, format, (character & 1u) != 0u, reg(0x30u + n * 2u), reg(0x3Au) >> (n * 2u) & 3u, map_high, 0x40u + n * 4u, 2, 2, offset, see_through, front);
}

#ifdef ANEW
#include "drawn.glsl"
#endif
#ifndef LEAN
uint drawn_layer, drawn_table, drawn_character, drawn_format;      /* what dot_color() looks at; 4: the turning screen */
#include "drawn.glsl"
vec4 dot_color(ivec2 p)
{
    bool unused;
    Dot d = drawn_layer == 4u ? turning_dot(p, drawn_table, drawn_character, unused) :
            scroll_dot(drawn_layer, p, drawn_character, drawn_format, unused);
    return d.there ? vec4(d.color, 1) : vec4(0);
}
#endif

/* Is its color calculated with what is behind it? */
bool scroll_mixes(uint n, Dot d)
{
    uint calc = reg(0xECu), choice = reg(0xEEu) >> (n * 2u) & 3u;
    return (calc >> n & 1u) != 0u && (choice == 0u || choice == 1u && d.special ||
           choice >= 2u && (d.rgb || (REST(d.number & 2047u) >> 24 & 1u) != 0u));
}

bool turning_mixes(Dot d)
{
    uint choice = reg(0xEEu) >> 8 & 3u;
    return (reg(0xECu) & 16u) != 0u && (choice == 0u || choice == 1u && d.special ||
           choice >= 2u && (d.rgb || (REST(d.number & 2047u) >> 24 & 1u) != 0u));
}

void scroll_screen(uint n, vec2 screen)
{
    uint on = reg(0x20u);
    if ((on >> n & 1u) == 0u)
        return;
    uint how = reg(0xD0u + (n & 2u)) >> ((n & 1u) * 8u) & 255u;
    if (hidden(how, screen))
        return;
    uint priority = reg(0xF8u + (n & 2u)) >> ((n & 1u) * 8u) & 7u;
    vec2 p = mosaic(n, screen), scroll;
    uint character, format;
    float line = floor(p.y);
    if (n < 2u) {
        uint a = 0x70u + n * 16u;
        scroll = vec2(signed_fixed(reg(a) & 0x7FFu, reg(a + 2u), 11u), signed_fixed(reg(a + 4u) & 0x7FFu, reg(a + 6u), 11u));
        vec2 step = vec2(float(reg(a + 8u) & 7u) + float(reg(a + 10u) >> 8) / 256.0, float(reg(a + 12u) & 7u) + float(reg(a + 14u) >> 8) / 256.0);
        uint lines = reg(0x9Au) >> (n * 8u) & 255u;
        character = reg(0x28u) >> (n * 8u) & 255u;
        format = character >> 4 & (n == 0u ? 7u : 3u);
        vec2 q = vec2(p.x * step.x, p.y * step.y) + scroll;
#ifndef ONE
        if ((lines & 14u) != 0u) {          /* for each line its own scroll, height and width */
            uint every = 1u << (lines >> 4 & 3u), words = ((lines >> 1 & 1u) + (lines >> 2 & 1u) + (lines >> 3 & 1u));
            uint t = ((reg(0xA0u + n * 4u) & 7u) << 16 | reg(0xA2u + n * 4u)) << 1;
            t += uint(line) / every * words * 4u;
            if ((lines & 2u) != 0u) {
                q.x += signed_fixed(vdp2_16(t) & 0x7FFu, vdp2_16(t + 2u), 11u);
                t += 4u;
            }
            if ((lines & 4u) != 0u) {
                q.y = scroll.y + signed_fixed(vdp2_16(t) & 0x7FFu, vdp2_16(t + 2u), 11u) + float(uint(line) % every) * step.y + fract(p.y) * step.y;
                t += 4u;
            }
            if ((lines & 8u) != 0u) {
                float s = float(vdp2_16(t) & 7u) + float(vdp2_16(t + 2u) >> 8) / 256.0;
                q.x += p.x * (s - step.x);
            }
        }
        if ((lines & 1u) != 0u) {           /* for each column of cells its own height */
            uint t = ((reg(0x9Cu) & 7u) << 16 | reg(0x9Eu)) << 1;
            bool both = (reg(0x9Au) & 0x101u) == 0x101u;
            t += (uint(p.x) >> 3) * (both ? 8u : 4u) + (both ? n * 4u : 0u);
            q.y += signed_fixed(vdp2_16(t) & 0x7FFu, vdp2_16(t + 2u), 11u);
        }
#endif
        p = q;
    } else {
        uint a = 0x90u + (n - 2u) * 4u;
        p += vec2(float(reg(a) & 0x7FFu), float(reg(a + 2u) & 0x7FFu));
        character = reg(0x2Au) >> ((n - 2u) * 4u) & 15u;
        format = character >> 1 & 1u;
    }
    bool front;
    float cover = 1.0;
    ivec2 whole = ivec2(floor(p));
#ifdef KEPT
    ivec2 one = ivec2(int(n) % region.z, int(n) / region.z) * region.xy + whole - ivec2(floor(p - screen + 0.001)) + 4, aside;
    vec4 color = texelFetch(panel_dots, one, 0);
    uint kind = uint(texelFetch(panel_kinds, one, 0).r * 255.0 + 0.5);
    float part = beyond(texelFetch(panel_edges, one, 0).rg, p, size.x / float(textureSize(sprite_color, 0).x), aside);
    if (part > 0.0) {
        vec4 other = texelFetch(panel_dots, one + aside, 0);
        if (color.a > 0.5 && other.a > 0.5)
            color.rgb = mix(color.rgb, other.rgb, part);
        else if (color.a > 0.5)
            cover = 1.0 - part;
        else if (other.a > 0.5) {
            color = other;
            kind = uint(texelFetch(panel_kinds, one + aside, 0).r * 255.0 + 0.5);
            cover = part;
        }
    }
    if (color.a < 0.5)
        return;
    front = (kind & 1u) != 0u;
#else
#ifdef ANEW
    Dot d;
    {                                       /* the dot itself, those around it, then the one beyond the edge */
        Edge edge = no_dots;
        float part = 0.0;
        bool is_f = false;
        for (int i = 0; i < 13; i++) {
            bool in_front;
            if (no_edge(edge, i))
                break;
            if (i == 12) {
                part = drawn(p, size.x / float(textureSize(sprite_color, 0).x), edge, is_f);
                if (part <= 0.0)
                    break;
            }
            Dot e = scroll_dot(n, whole + around(p, i < 12 ? i : is_f ? 1 : 2), character, format, in_front);
            if (i == 0) {
                d = e;
                front = in_front;
                if (options.y != 2u)
                    break;
            }
            if (i < 12)
                next_dot(edge, i, packed_dot(e.color, e.rgb && format == 3u, e.there));
            else if (d.there && e.there)
                d.color = mix(d.color, e.color, part);
            else if (d.there)
                cover = 1.0 - part;
            else if (e.there) {
                d = e;
                front = in_front;
                cover = part;
            }
        }
    }
#else
    Dot d = scroll_dot(n, whole, character, format, front);
#endif
#ifndef LEAN
    if (options.y == 2u) {                  /* its edges drawn anew */
        ivec2 other;
        drawn_layer = n;
        drawn_character = character;
        drawn_format = format;
        float part = drawn(p, size.x / float(textureSize(sprite_color, 0).x), other);
        if (part > 0.0) {
            bool in_front;
            Dot e = scroll_dot(n, other, character, format, in_front);
            if (d.there && e.there)
                d.color = mix(d.color, e.color, part);
            else if (d.there)
                cover = 1.0 - part;
            else if (e.there) {
                d = e;
                front = in_front;
                cover = part;
            }
        }
    }
#endif
    if (!d.there)
        return;
#endif
    uint special = reg(0xEAu) >> (n * 2u) & 3u;
    if (special != 0u)
        priority = (priority & 6u) | (front ? 1u : 0u);
    if (priority == 0u)
        return;
    Layer l;
#ifdef KEPT
    l.color = color.rgb;
    l.mixes = (kind & 2u) != 0u;
#else
    l.color = d.color;
    l.mixes = scroll_mixes(n, d);
#endif
    l.priority = priority * 8u + 5u - (n == 0u ? 1u : n + 1u);
    l.ratio = float(reg(0x108u + (n & 2u)) >> ((n & 1u) * 8u) & 31u) / 32.0;
    l.offset = (reg(0x110u) >> n & 1u) != 0u;
    l.second = (reg(0x112u) >> n & 1u) != 0u;
    l.cover = cover;
    l.scene = n < 2u ? 0.0 : 1.0;
    l.shine = vec3(0);
    l.water = 0.0;
    add(l);
}

/* A rotation parameter table: where a place on the screen is on the turning screen */
#define T(i) turning[number * 7u + (i >> 2u)][i & 3u]
vec2 turned(uint number, vec2 p, out bool gone)
{
    float line = p.y;
    uint coefficients = reg(0xB4u) >> (number * 8u) & 255u;
    float x_start = T(0u), y_start = T(1u), z_start = T(2u), dx_line = T(3u), dy_line = T(4u), dx = T(5u), dy = T(6u);
    float a = T(7u), b = T(8u), c = T(9u), d = T(10u), e = T(11u), f = T(12u);
    vec3 eye = vec3(T(13u), T(14u), T(15u)), middle = vec3(T(16u), T(17u), T(18u));
    float move_x = T(19u), move_y = T(20u), kx = T(21u), ky = T(22u);
    float xs = a * (x_start + dx_line * line - eye.x) + b * (y_start + dy_line * line - eye.y) + c * (z_start - eye.z);
    float ys = d * (x_start + dx_line * line - eye.x) + e * (y_start + dy_line * line - eye.y) + f * (z_start - eye.z);
    float step_x = a * dx + b * dy, step_y = d * dx + e * dy;
    vec3 back = eye - middle;
    float xp = a * back.x + b * back.y + c * back.z + middle.x + move_x;
    float yp = d * back.x + e * back.y + f * back.z + middle.y + move_y;

    gone = false;
    if (T(26u) != 0.0) {                    /* the ground by the camera: motion.c, ground_from() */
        vec3 at = vec3(p, 1);
        float below = dot(vec3(T(6u), T(7u), T(8u)), at);
        gone = below <= 0.0;
        return vec2(dot(vec3(T(0u), T(1u), T(2u)), at), dot(vec3(T(3u), T(4u), T(5u)), at)) / max(below, 1e-6);
    }
#if !defined(KEPT) && !defined(BARE) && !defined(ONE)     /* the sky has none */
    if ((coefficients & 1u) != 0u) {
        bool words = (coefficients & 2u) != 0u, in_colors = (reg(0x0Eu) & 0x8000u) != 0u;
        uint base = (reg(0xB6u) >> (number * 8u) & 7u) * (words ? 0x20000u : 0x40000u);
        float place = T(23u) + T(24u) * line + T(25u) * p.x;
        uint low = uint(floor(place));
        float k[2];
        bool off[2];
        for (uint i = 0u; i < 2u; i++) {
            uint at_table = base + (low + i) * (words ? 2u : 4u);
            if (words) {
                uint v = in_colors ? 0u : vdp2_16(at_table);
                off[i] = (v & 0x8000u) != 0u;
                k[i] = float(int(v << 17) >> 17) / 1024.0;
            } else {
                uint v = vdp2_32(at_table);
                off[i] = (v & 0x80000000u) != 0u;
                k[i] = float(int(v << 8) >> 8) / 65536.0;
            }
        }
        gone = off[0];
        float v = off[1] || off[0] ? k[0] : mix(k[0], k[1], fract(place));
        uint what = coefficients >> 2 & 3u;
        if (what == 0u) kx = ky = v;
        else if (what == 1u) kx = v;
        else if (what == 2u) ky = v;
        else xp = v * 256.0;
    }
#endif
    return vec2(kx * (xs + step_x * p.x) + xp, ky * (ys + step_y * p.x) + yp);
}

Dot turning_dot(ivec2 whole, uint number, uint character, out bool front)
{
    uint format = character >> 4 & 7u, planes = reg(0x3Au) >> (8u + number * 4u), over = planes >> 2 & 3u;
    uint map_high = reg(0x3Eu) >> (number * 4u) & 7u, offset = (reg(0xE6u) & 7u) << 8;
    bool see_through = (reg(0x20u) & 0x1000u) == 0u, flat_map = (character & 2u) != 0u;
    ivec2 most = flat_map ? ivec2(512, (character & 4u) != 0u ? 512 : 256) :
                 over == 3u ? ivec2(512) : ivec2(2048 << (planes & 1u), 2048 << (planes >> 1 & 1u));
    Dot d;
    front = false;
    d.there = false;
    if (over >= (flat_map ? 1u : 2u) && (whole.x < 0 || whole.y < 0 || whole.x >= most.x || whole.y >= most.y))
        return d;
    if (flat_map)
        return bitmap(whole, format, character >> 2 & 1u, map_high, reg(0x2Eu), offset, see_through);
    return cells(whole, format, (character & 1u) != 0u, reg(0x38u), planes & 3u, map_high, 0x50u + number * 16u, 4, 4, offset, see_through, front);
}

/* The game doesn't mark water: these are the pieces of the ground's map that show it */
float water_at(Dot d)
{
    uint palette = d.tile >> 16, name = d.tile & 0xFFFFu;
    if (options.w == 1u)
        return palette == 112u || palette >= 119u && palette <= 121u ? 1.0 : 0.0;
    if (options.w == 2u || options.w == 5u || options.w == 7u)       /* no water: the floor is polished */
        return 1.0;
    if (options.w == 6u)
        return palette == 114u && name >= 416u ? smoothstep(0.2, 0.35, d.color.b - d.color.r) : 0.0;
    return 0.0;
}

void turning_screen(vec2 screen, vec2 seen)
{
    uint on = reg(0x20u);
    if ((on & 16u) == 0u || hidden(reg(0xD4u) & 255u, screen))
        return;
    uint priority = reg(0xFCu) & 7u, which = reg(0xB0u) & 3u, character = reg(0x2Au) >> 8;
    uint number = which == 1u ? 1u : 0u;
    bool gone;
    vec2 p = mosaic(4u, seen), q;
    if (which == 3u && in_window(0u, screen) == ((reg(0xD6u) & 1u) == 0u))
        number = (reg(0xD6u) & 2u) != 0u ? 1u : 0u;
    q = turned(number, p, gone);
    if (gone && which == 2u) {
        number = 1u;
        q = turned(1u, p, gone);
    }
    if (gone)
        return;
    bool front;
    Dot d;
    vec2 aside = vec2(0), below = vec2(0);  /* how far it goes on the turning screen for one dot here */
    if (options.z != 0u || options.y == 2u) {
        vec2 one = size.xy / vec2(textureSize(sprite_color, 0)) * world.x;
        bool off_a, off_b;
        aside = turned(number, p + vec2(one.x, 0), off_a) - q;
        below = turned(number, p + vec2(0, one.y), off_b) - q;
        if (off_a) aside = vec2(0);
        if (off_b) below = vec2(0);
    }
    float most = max(length(aside), length(below));
#ifdef KEPT
    ivec2 whole = ivec2(floor(q)), where = number == 0u ? whole & 1023 : (whole & ivec2(1023, 511)) + ivec2(0, 1024);
    bool kept = most <= 1.0 && all(greaterThanEqual(whole, room[number].xy)) && all(lessThan(whole, room[number].zw));
    uint kind = 0u;
    float water = 0.0;
    if (kept) {
        ivec2 to;
        vec4 color = texelFetch(ground_dots, where, 0);
        vec2 kinds = texelFetch(ground_kinds, where, 0).rg;
        float part = beyond(texelFetch(ground_edges, where, 0).rg, q, max(most, 0.02), to);
        if (color.a < 0.5)
            return;
        if (part > 0.0) {
            to = number == 0u ? whole + to & 1023 : (whole + to & ivec2(1023, 511)) + ivec2(0, 1024);
            vec4 other = texelFetch(ground_dots, to, 0);
            color.rgb = mix(color.rgb, other.rgb, part * other.a);
        }
        d.there = true;
        d.color = color.rgb;
        kind = uint(kinds.r * 255.0 + 0.5);
        front = (kind & 1u) != 0u;
        water = number == 0u ? kinds.g : 0.0;
    } else
#endif
#ifdef LEAN
    {                                       /* the dot itself, then those around it */
        bool far = most > 1.0 && options.z != 0u, soft = !far && options.y != 0u;
#ifdef ANEW
        bool anew = soft && options.y == 2u;
        Edge edge = no_dots;
        soft = soft && !anew;
#endif
        ivec2 n = far ? ivec2(clamp(ceil(vec2(length(aside), length(below))), vec2(1), vec2(5))) : ivec2(2);
        int times = far || soft ? n.x * n.y : 0;
#ifdef ANEW
        if (anew)
            times = 11;
#endif
        vec2 r = q - 0.5, f = fract(r);
        vec3 sum = vec3(0);
        float all = 0.0;
        for (int i = -1; i < times; i++) {
            vec2 place = q;
            float w = 1.0;
            bool in_front;
            if (i >= 0 && far) {
                vec2 o = (vec2(i % n.x, i / n.x) + 0.5) / vec2(n) - 0.5;
                place = q + aside * o.x + below * o.y;
#ifdef ANEW
            } else if (anew) {
                if (no_edge(edge, i + 1))
                    break;
                place = floor(q) + vec2(around(q, i + 1)) + 0.5;
#endif
            } else if (i >= 0) {
                ivec2 o = ivec2(i & 1, i >> 1);
                w = (o.x == 1 ? f.x : 1.0 - f.x) * (o.y == 1 ? f.y : 1.0 - f.y);
                place = floor(r) + vec2(o) + 0.5;
            }
            Dot e = turning_dot(ivec2(floor(place)), number, character, in_front);
#ifdef ANEW
            if (anew) {
                next_dot(edge, i + 1, packed_dot(e.color, e.rgb && (character >> 4 & 7u) == 3u, e.there));
                if (i >= 0) {
                    if (i == 10) {
                        bool is_f;
                        float part = drawn(q, max(most, 0.02), edge, is_f);
                        vec4 o = color_in(is_f ? edge.near.y : edge.near.z);
                        d.color = mix(d.color, o.rgb, part * o.a);
                    }
                    continue;
                }
            }
#endif
            if (i < 0) {
                d = e;
                front = in_front;
                if (!d.there)
                    return;
            } else if (e.there) {
                sum += e.color * w;
                all += w;
            }
        }
        if (all > 0.0)
            d.color = sum / all;
    }
#else
    if (most > 1.0 && options.z != 0u) {                       /* far away: many of its dots for one */
        ivec2 n = ivec2(clamp(ceil(vec2(length(aside), length(below))), vec2(1), vec2(5)));
        vec3 sum = vec3(0);
        float all = 0.0;
        d = turning_dot(ivec2(floor(q)), number, character, front);
        for (int i = 0; i < n.x * n.y && d.there; i++) {
            vec2 o = (vec2(i % n.x, i / n.x) + 0.5) / vec2(n) - 0.5;
            bool unused;
            Dot e = turning_dot(ivec2(floor(q + aside * o.x + below * o.y)), number, character, unused);
            if (e.there) {
                sum += e.color;
                all += 1.0;
            }
        }
        if (all > 0.0)
            d.color = sum / all;
    } else if (options.y == 2u) {           /* its edges drawn anew */
        ivec2 other;
        drawn_layer = 4u;
        drawn_table = number;
        drawn_character = character;
        d = turning_dot(ivec2(floor(q)), number, character, front);
        if (d.there) {
            float part = drawn(q, max(most, 0.02), other);
            if (part > 0.0) {
                vec4 c = dot_color(other);
                d.color = mix(d.color, c.rgb, part * c.a);
            }
        }
    } else if (options.y != 0u) {                  /* between four dots */
        vec2 r = q - 0.5, f = fract(r);
        ivec2 first = ivec2(floor(r));
        vec3 sum = vec3(0);
        float all = 0.0;
        d = turning_dot(ivec2(floor(q)), number, character, front);
        for (int i = 0; i < 4 && d.there; i++) {
            ivec2 o = ivec2(i & 1, i >> 1);
            float w = (o.x == 1 ? f.x : 1.0 - f.x) * (o.y == 1 ? f.y : 1.0 - f.y);
            bool unused;
            Dot n = turning_dot(first + o, number, character, unused);
            if (n.there) {
                sum += n.color * w;
                all += w;
            }
        }
        if (all > 0.0)
            d.color = sum / all;
    } else
        d = turning_dot(ivec2(floor(q)), number, character, front);
#endif
    if (!d.there)
        return;
    if ((reg(0xEAu) >> 8 & 3u) != 0u)
        priority = (priority & 6u) | (front ? 1u : 0u);
    if (priority == 0u)
        return;
    Layer l;
    l.color = d.color;
    l.priority = priority * 8u + 5u;
    l.ratio = float(reg(0x10Cu) & 31u) / 32.0;
#ifdef KEPT
    l.mixes = kept ? (kind & 2u) != 0u : turning_mixes(d);
#else
    l.mixes = turning_mixes(d);
#endif
    l.offset = (reg(0x110u) & 16u) != 0u;
    l.second = (reg(0x112u) & 16u) != 0u;
    l.cover = 1.0;
    l.scene = 1.0;
    l.shine = vec3(0);
#ifdef KEPT
    l.water = kept ? water : number == 0u ? water_at(d) : 0.0;
#else
    l.water = number == 0u ? water_at(d) : 0.0;
#endif
    add(l);
}

vec3 offset_color(vec3 c, bool on, bool second)
{
    if (!on)
        return c;
    uint a = second ? 0x11Au : 0x114u;
    ivec3 by = ivec3(int(reg(a) << 23) >> 23, int(reg(a + 2u) << 23) >> 23, int(reg(a + 4u) << 23) >> 23);
    return clamp(c + vec3(by) / 255.0, 0.0, 1.0);
}

/* A wide picture: a stage's panels and texts are for 320 dots. They stay in the middle, or the pieces at the left and
 * the right move out as far as `sides.y` says (wide.c looks whether something is where they are cut) */
bool panel_place(uint n, inout vec2 p)
{
    float out_by = sides.x * sides.y, left = n == 0u && p.y < 40.0 ? 0.0 : p.y < 176.0 ? 88.0 : 100.0, right = p.y < 192.0 ? 248.0 : 232.0;
    if (sides.z > 0.0) {                    /* more above and below: two pieces, the upper and the lower */
        float move = sides.z * sides.y;
        if (p.y + move < 112.0)
            p.y += move;
        else if (p.y - move >= 112.0)
            p.y -= move;
        else
            return false;
        return p.y >= 0.0 && p.y < 224.0;
    }
    if (sides.x == 0.0)
        return true;
    if (n == 0u && p.y >= 88.0 && p.y < 112.0) {   /* messages */
        left = 0.0;
        right = 1000.0;
    }
    if (left > 0.0 && p.x + out_by < left)
        p.x += out_by;
    else if (p.x - out_by >= right)
        p.x -= out_by;
    else if (p.x < left || p.x >= right)
        return false;
    return p.x >= 0.0 && p.x < 320.0;
}

/* The sky for what the water mirrors: a turn of 2048 dots across, 512 from the horizon up */
void whole_sky()
{
    bool front;
    Dot d = turning_dot(ivec2(floor(world.yz + vec2((at.x - 0.5) * 2048.0, (at.y - 1.0) * 512.0))), 1u, reg(0x2Au) >> 8, front);
    vec3 c = d.there ? d.color : rgb555(vdp2_16(((reg(0xACu) & 7u) << 16 | reg(0xAEu)) << 1));
    color_out = vec4(offset_color(c, (reg(0x110u) & 16u) != 0u, (reg(0x112u) & 16u) != 0u), 1);
}

#ifdef DOTS
/* The dots of one layer, as they are */
void layer_dots()
{
    ivec2 at = ivec2(gl_FragCoord.xy) - region.yz;
    uint n = uint(region.x);
    bool front;
    Dot d;
    if (n < 4u) {
        uint a = n < 2u ? 0x70u + n * 16u : 0x90u + (n - 2u) * 4u, character, format;
        ivec2 from = n < 2u ? ivec2(reg(a) & 0x7FFu, reg(a + 4u) & 0x7FFu) : ivec2(reg(a) & 0x7FFu, reg(a + 2u) & 0x7FFu);
        if (n < 2u) {
            character = reg(0x28u) >> (n * 8u) & 255u;
            format = character >> 4 & (n == 0u ? 7u : 3u);
        } else {
            character = reg(0x2Au) >> ((n - 2u) * 4u) & 15u;
            format = character >> 1 & 1u;
        }
        d = scroll_dot(n, from + at - 4, character, format, front);
    } else {
        ivec2 from = room[n - 4u].xy - 4, around = ivec2(1023, n == 4u ? 1023 : 511);
        d = turning_dot(from + (at - from & around), n - 4u, reg(0x2Au) >> 8, front);
    }
    bool mixes = n < 4u ? scroll_mixes(n, d) : turning_mixes(d);
    color_out = d.there ? vec4(d.color, 1) : vec4(0);
    kind_out = d.there ? vec2(((front ? 1.0 : 0.0) + (mixes ? 2.0 : 0.0)) / 255.0, n == 4u ? water_at(d) : 0.0) : vec2(0);
}
#endif

void main()
{
#ifdef DOTS
    layer_dots();
}
#elif defined(SKY)
    whole_sky();
}
#else
#if !defined(LEAN)
    if (world.w == 1.0) {
        whole_sky();
        scene_out = world_out = vec4(0);
        return;
    }
#endif
    vec2 screen = at * size.xy - sides.xz;
    vec2 seen = world.x == 1.0 ? screen : world.yz + (screen - world.yz) * world.x;
    uint calc = reg(0xECu);
    if ((reg(0u) & 0x8000u) == 0u) {
        color_out = vec4(0, 0, 0, 1);
        scene_out = world_out = vec4(0);
        return;
    }

    /* behind all of it: a color for the screen or for each line */
    Layer back;
    uint t = ((reg(0xACu) & 7u) << 16 | reg(0xAEu)) << 1;
    if ((reg(0xACu) & 0x8000u) != 0u)
        t += uint(clamp(seen.y, 0.0, size.y - 2.0 * sides.z - 1.0)) * 2u;
    back.color = rgb555(vdp2_16(t));
    back.priority = 0u;
    back.ratio = 0.0;
    back.mixes = false;
    back.offset = (reg(0x110u) & 32u) != 0u;
    back.second = (reg(0x112u) & 32u) != 0u;
    back.cover = 1.0;
    back.scene = 1.0;
    back.shine = vec3(0);
    back.water = 0.0;

    bool shade = false;
    uint shade_from = 0u;
    turning_screen(screen, seen);
#ifdef ONE
    {
        uint n = options.x;
        vec2 panels = screen;
        if (panel_place(n, panels))
            scroll_screen(n, panels);
    }
#elif !defined(BARE)
    for (uint n = 0u; n < 4u; n++) {
        vec2 panels = screen;
        if (panel_place(n, panels))
            scroll_screen(n, panels);
    }
#endif

    float cover = texture(sprite_kind, at).a;
    if (cover > 0.0 && !hidden(reg(0xD4u) >> 8, screen)) {
        vec4 c = texture(sprite_color, at), k = texture(sprite_kind, at);
        uint flags = uint(k.z * 64.0 + 0.5), priority = uint(k.x * 8.0 + 0.5), control = reg(0xE0u);
        uint least = control >> 8 & 7u, how = control >> 12 & 3u;
        Layer l;
        l.color = c.rgb / max(c.a, 0.001);
        l.priority = priority * 8u + 7u;
        l.ratio = floor(k.y * 32.0 + 0.5) / 32.0;
        l.mixes = (calc & 64u) != 0u && (how == 0u ? priority <= least : how == 1u ? priority == least :
                  how == 2u ? priority >= least : (flags & 4u) != 0u);
        l.offset = (reg(0x110u) & 64u) != 0u;
        l.second = (reg(0x112u) & 64u) != 0u;
        l.cover = cover;
        l.scene = (flags & 24u) == 8u ? 0.0 : 1.0;
        l.shine = vec3(0);
        l.water = 0.0;
        float bright = max(l.color.r, max(l.color.g, l.color.b));
        if ((flags & 16u) != 0u)
            l.shine = l.color * smoothstep(0.35, 0.9, bright) * ((flags & 8u) != 0u ? 0.25 : 1.0);
        else if ((flags & 40u) == 0u && sides.w > 1.0)       /* lamps and windows too */
            l.shine = l.color * smoothstep(0.88, 1.0, bright) * 0.3;
        if ((flags & 2u) != 0u) {
            shade = true;
            shade_from = l.priority;
        } else
            add(l);
    }
    add(back);

    vec3 color = vec3(0);
    vec4 scene = vec4(0), world = vec4(0);
    float left = 1.0, world_left = 1.0;
    bool by_second = (calc & 0x200u) != 0u, sum = (calc & 0x100u) != 0u;
#ifdef LEAN
    for (int i = 0; i < 4 && small_0.bits != 0u && max(left, world_left) > 0.001; i++) {
        Layer here = whole_of(small_0), next = whole_of(small_1);
        bool is_next = small_1.bits != 0u, is_third = small_2.bits != 0u;
        vec3 third = small_2.color;
        small_0 = small_1;
        small_1 = small_2;
        small_2 = small_3;
        small_3.bits = 0u;
        vec3 c = here.color;
        vec4 s = vec4(here.shine, here.scene);
        if (here.mixes && is_next) {
            vec3 under = next.color;
            if ((calc & 0x400u) != 0u && next.mixes && is_third)
                under = mix(under, third, 0.5);
            float r = by_second ? next.ratio : here.ratio;
            c = sum ? min(c + under, vec3(1)) : mix(c, under, r);
            s = mix(s, vec4(next.shine, next.scene), sum ? 0.5 : r);
        }
        c = offset_color(c, here.offset, here.second);
        if (shade && here.priority < shade_from)
            c *= 0.5;
        if (here.scene > 0.5) {
            world += vec4(c, here.water) * world_left * here.cover;
            world_left *= 1.0 - here.cover;
        }
        color += c * left * here.cover;
        scene += s * left * here.cover;
        left *= 1.0 - here.cover;
    }
#else
    for (int i = 0; i < count && max(left, world_left) > 0.001; i++) {
        vec3 c = best[i].color;
        vec4 s = vec4(best[i].shine, best[i].scene);
        if (best[i].mixes && i + 1 < count) {
            vec3 under = best[i + 1].color;
            if ((calc & 0x400u) != 0u && best[i + 1].mixes && i + 2 < count)
                under = mix(under, best[i + 2].color, 0.5);
            float r = by_second ? best[i + 1].ratio : best[i].ratio;
            c = sum ? min(c + under, vec3(1)) : mix(c, under, r);
            s = mix(s, vec4(best[i + 1].shine, best[i + 1].scene), sum ? 0.5 : r);
        }
        c = offset_color(c, best[i].offset, best[i].second);
        if (shade && best[i].priority < shade_from)
            c *= 0.5;
        if (best[i].scene > 0.5) {
            world += vec4(c, best[i].water) * world_left * best[i].cover;
            world_left *= 1.0 - best[i].cover;
        }
        color += c * left * best[i].cover;
        scene += s * left * best[i].cover;
        left *= 1.0 - best[i].cover;
    }
#endif
    color_out = vec4(color, 1);
    scene_out = scene;
    world_out = world;
}
#endif
