#version 450
#extension GL_GOOGLE_include_directive : require
#ifdef KEPT
#define FIRST_BUFFER 3
#else
#define FIRST_BUFFER 0
#endif
#include "saturn.glsl"
/* A sprite or polygon of VDP1. What VDP2 later needs to know of each dot is settled here: its priority, its color
 * calculation ratio and what kind of dot it is. */
/* DOTS and KEPT (for phones, with "Drawn"): each picture's dots go into a texture once (DOTS), edges.frag finds their edges, and KEPT
 * draws with both */
#ifdef DOTS
layout(location = 0) out vec4 dot_out;      /* its color, if it has one */
layout(location = 1) out vec4 number_out;   /* the dot itself in two bytes, whether there is one */
layout(set = 3, binding = 0) uniform Piece { ivec4 where; uvec4 what; };       /* what: as `command` */
#else
layout(location = 0) in vec3 seen_at;
layout(location = 1) in vec3 uvq;
layout(location = 2) in vec3 shade;
layout(location = 3) flat in uvec4 command;
layout(location = 0) out vec4 color_out;    /* times its weight, the weight */
layout(location = 1) out vec4 kind_out;     /* priority / 8, ratio / 32, flags / 64, how much of what is behind it hides */
layout(location = 2) out vec4 place_out;    /* the way the surface looks: x, y; its distance; whether it counts */
layout(location = 3) out vec4 speed_out;    /* how far it moved since the frame before, 0, 1 */
layout(location = 4) in vec2 speed;
layout(set = 3, binding = 0) uniform Frame { vec4 scale; uvec4 options; };
#endif
#ifdef KEPT
layout(set = 2, binding = 0) uniform sampler2D kept_dots;
layout(set = 2, binding = 1) uniform sampler2D kept_numbers;
layout(set = 2, binding = 2) uniform sampler2D kept_edges;
#include "kept.glsl"
#endif

/* how many bits a dot has for priority, ratio and color, by sprite type (0 to 7; from 8 on they are 8 bits) */
void split(uint dot, out uint priority, out uint ratio, out uint number, out bool shadow)
{
    uint type = reg(0xE0u) & 15u;
    shadow = false;
    ratio = 0u;
    switch (type) {
    case 0u: priority = dot >> 14; ratio = dot >> 11 & 7u; number = dot & 0x7FFu; break;
    case 1u: priority = dot >> 13; ratio = dot >> 11 & 3u; number = dot & 0x7FFu; break;
    case 2u: shadow = (dot & 0x8000u) != 0u; priority = dot >> 14 & 1u; ratio = dot >> 11 & 7u; number = dot & 0x7FFu; break;
    case 3u: shadow = (dot & 0x8000u) != 0u; priority = dot >> 13 & 3u; ratio = dot >> 11 & 3u; number = dot & 0x7FFu; break;
    case 4u: shadow = (dot & 0x8000u) != 0u; priority = dot >> 13 & 3u; ratio = dot >> 10 & 7u; number = dot & 0x3FFu; break;
    case 5u: shadow = (dot & 0x8000u) != 0u; priority = dot >> 12 & 7u; ratio = dot >> 11 & 1u; number = dot & 0x7FFu; break;
    case 6u: shadow = (dot & 0x8000u) != 0u; priority = dot >> 12 & 7u; ratio = dot >> 10 & 3u; number = dot & 0x3FFu; break;
    case 7u: shadow = (dot & 0x8000u) != 0u; priority = dot >> 12 & 7u; ratio = dot >> 9 & 7u; number = dot & 0x1FFu; break;
    case 8u: priority = dot >> 7 & 1u; number = dot & 0x7Fu; break;
    case 9u: priority = dot >> 7 & 1u; ratio = dot >> 6 & 1u; number = dot & 0x3Fu; break;
    case 10u: priority = dot >> 6 & 3u; number = dot & 0x3Fu; break;
    case 11u: ratio = dot >> 6 & 3u; priority = 0u; number = dot & 0x3Fu; break;
    case 12u: priority = dot >> 7 & 1u; number = dot & 0xFFu; break;
    case 13u: priority = dot >> 7 & 1u; ratio = dot >> 6 & 1u; number = dot & 0xFFu; break;
    case 14u: priority = dot >> 6 & 3u; number = dot & 0xFFu; break;
    default: ratio = dot >> 6 & 3u; priority = 0u; number = dot & 0xFFu; break;
    }
}

uint picture, mode, bank, format;
int width, height;

/* A dot of the picture; false: there is nothing */
bool fetch(ivec2 p, out uint dot)
{
    uint at = uint(p.y * width + p.x);
    bool see_through = (mode & 64u) == 0u, ends = (mode & 128u) == 0u;
    if (format < 2u) {
        uint b = vdp1_8(picture + (at >> 1)), n = (at & 1u) != 0u ? b & 15u : b >> 4;
        dot = format == 0u ? (bank & 0xFFF0u) | n : vdp1_16((bank << 3) + n * 2u);
        return !(n == 0u && see_through || n == 15u && ends);
    }
    if (format < 5u) {
        uint n = vdp1_8(picture + at), mask = format == 2u ? 63u : format == 3u ? 127u : 255u;
        dot = (bank & ~mask) | (n & mask);
        return !(n == 0u && see_through || n == 255u && ends);
    }
    dot = vdp1_16(picture + at * 2u);
    return !(dot == 0x7FFFu && ends || (dot & 0x8000u) == 0u && see_through);
}

/* The color of a dot, without VDP1's shade; false: there is none */
bool plain(uint dot, out vec3 color)
{
    uint priority, ratio, number;
    bool shadow;
    if ((dot & 0x8000u) != 0u && (reg(0xE0u) & 32u) != 0u) {
        color = rgb555(dot);
        return true;
    }
    split(dot, priority, ratio, number, shadow);
    color = color_of(number + ((reg(0xE4u) >> 4 & 7u) << 8));
    return number != 0u && !shadow;
}

#ifdef ANEW
#include "drawn.glsl"
#endif
#ifndef LEAN                                /* as in vdp2.frag */
#include "drawn.glsl"
vec4 dot_color(ivec2 p)
{
    uint d;
    vec3 c;
    if (p.x < 0 || p.y < 0 || p.x >= width || p.y >= height)
        p = clamp(p, ivec2(0), ivec2(width - 1, height - 1));
    return fetch(p, d) && plain(d, c) ? vec4(c, 1) : vec4(0);
}
#endif

vec3 film_dot(ivec2 p)
{
    p = clamp(p, ivec2(0), ivec2(width - 1, height - 1));
#ifdef LEAN
    uint c = REST(uint(4096 + p.y * width + p.x));
#else
    uint c = rest[4096 + p.y * width + p.x];
#endif
    return vec3(float(c & 255u), float(c >> 8 & 255u), float(c >> 16 & 255u)) / 255.0;
}

/* How much each of four dots in a row counts (a cubic one after Mitchell and Netravali, B = 2/3, C = 1/6) */
vec4 soft(float f)
{
    vec4 d = vec4(1.0 + f, f, 1.0 - f, 2.0 - f), d2 = d * d, d3 = d2 * d;
    vec4 near, w;
    const float B = 2.0 / 3.0, C = 1.0 / 6.0;
    near = ((12.0 - 9.0 * B - 6.0 * C) * d3 + (-18.0 + 12.0 * B + 6.0 * C) * d2 + (6.0 - 2.0 * B)) / 6.0;
    w = ((-B - 6.0 * C) * d3 + (6.0 * B + 30.0 * C) * d2 + (-12.0 * B - 48.0 * C) * d + (8.0 * B + 24.0 * C)) / 6.0;
    return vec4(w.x, near.y, near.z, w.w);
}

#ifdef DOTS
void main()
{
    uint dot;
    vec3 c = vec3(0);
    picture = what.x >> 16 << 3;
    mode = what.y >> 16;
    bank = what.y & 0xFFFFu;
    format = mode >> 3 & 7u;
    width = int(what.x >> 8 & 63u) << 3;
    height = int(what.x & 255u);
    bool there = fetch(clamp(ivec2(gl_FragCoord.xy) - where.xy - 2, ivec2(0), ivec2(width - 1, height - 1)), dot);
    dot_out = there && plain(dot, c) ? vec4(c, 1) : vec4(0);
    number_out = there ? vec4(float(dot & 255u) / 255.0, float(dot >> 8 & 255u) / 255.0, 1, 0) : vec4(0);
}
#else
void main()
{
    uint kind = command.z & 15u, drawing;
    vec3 normal = cross(dFdx(seen_at), dFdy(seen_at));      /* a polygon is flat: the same all over it */
    normal /= max(length(normal), 1e-20);
    place_out = vec4(normal.z > 0.0 ? -normal.xy : normal.xy, seen_at.z, 1) * ((command.z & 64u) != 0u ? 1.0 : 0.0);
    speed_out = (command.z & 48u) == 16u ? vec4(0) : vec4(speed, 0, 1);
    uint dot;
    bool textured = kind < 4u, blended = false;
    vec3 blend = vec3(0);

    picture = command.x >> 16 << 3;
    mode = command.y >> 16;
    bank = command.y & 0xFFFFu;
    drawing = mode & 7u;
    format = mode >> 3 & 7u;
    if (textured) {
        width = int(command.x >> 8 & 63u) << 3;
        height = int(command.x & 255u);
        if (width == 0 || height == 0)
            discard;
        ivec2 most = ivec2(width - 1, height - 1);
        vec2 p = uvq.xy / uvq.z * vec2(width, height);
        vec2 across = fwidth(p);
        float wide = max(across.x, across.y);
        if (REST(4095) == uint(width << 16 | height) && format == 5u && drawing == 0u) {
            /* a film's picture, which has all of its colors; between sixteen dots, softer than between four */
            dot = 0x8000u;
            blended = true;
            if (REST(4094) == 0u)
                blend = film_dot(ivec2(floor(p)));
            else {
                vec2 q = p - 0.5, f = fract(q);
                ivec2 first = ivec2(floor(q));
                vec4 wx = soft(f.x), wy = soft(f.y);
                for (int i = 0; i < 16; i++)
                    blend += film_dot(first + ivec2(i & 3, i >> 2) - 1) * wx[i & 3] * wy[i >> 2];
                blend = clamp(blend, 0.0, 1.0);
            }
#ifndef LEAN
        } else if (options.y == 2u && drawing != 1u && wide < 1.0) {   /* its edges drawn anew */
            ivec2 other, own = clamp(ivec2(floor(p)), ivec2(0), most);
            float part = drawn(clamp(p, vec2(0.001), vec2(width, height) - 0.001), wide, other);
            other = clamp(other, ivec2(0), most);
            uint a, b = 0u;
            bool there = fetch(own, a), beyond = part > 0.0 && fetch(other, b);
            vec3 c, d;
            if (part > 0.5 ? !beyond : !there)
                discard;
            dot = part > 0.5 ? b : a;
            if (part > 0.0 && there && beyond && plain(a, c) && plain(b, d)) {
                blend = mix(c, d, part);
                blended = true;
            }
#endif
#ifdef ANEW
        } else if (options.y == 2u && drawing != 1u && wide < 1.0) {
            Edge edge = no_dots;
            uvec4 dots = uvec4(0);
            bvec4 there = bvec4(false);
            bool is_f = false;
            float part = 0.0;
            vec2 q = clamp(p, vec2(0.001), vec2(width, height) - 0.001);
            for (int i = 0; i < 12; i++) {
                uint d;
                vec3 c = vec3(0);
                if (no_edge(edge, i))
                    break;
                bool is = fetch(clamp(ivec2(floor(q)) + around(q, i), ivec2(0), most), d);
                uint one = packed_dot(c, false, false);
                if (is && plain(d, c))
                    one = packed_dot(c, (d & 0x8000u) != 0u && (reg(0xE0u) & 32u) != 0u, true);
                next_dot(edge, i, one);
                bvec4 now = equal(ivec4(i), ivec4(0, 1, 2, 3));
                dots = mix(dots, uvec4(d), now);
                there = mix(there, bvec4(is), now);
                if (i == 11)
                    part = drawn(q, wide, edge, is_f);
            }
            uint b = is_f ? dots.y : dots.z, other = is_f ? edge.near.y : edge.near.z;
            bool beyond = part > 0.0 && (is_f ? there.y : there.z);
            if (part > 0.5 ? !beyond : !there.x)
                discard;
            dot = part > 0.5 ? b : dots.x;
            if (part > 0.0 && there.x && beyond && edge.near.x != 0u && other != 0u) {
                blend = mix(color_in(edge.near.x).rgb, color_in(other).rgb, part);
                blended = true;
            }
#endif
#ifdef KEPT
        } else if (options.y == 2u && drawing != 1u && wide < 1.0 && command.w != 0u) {
            vec2 q = clamp(p, vec2(0.001), vec2(width, height) - 0.001);
            ivec2 one = ivec2(command.w & 0xFFFFu, command.w >> 16 & 0x7FFFu) + 2 + ivec2(floor(q)), aside;
            float part = beyond(texelFetch(kept_edges, one, 0).rg, q, wide, aside);
            vec4 number = texelFetch(kept_numbers, one, 0), c = texelFetch(kept_dots, one, 0);
            if (part > 0.0) {
                vec4 other = texelFetch(kept_numbers, one + aside, 0), o = texelFetch(kept_dots, one + aside, 0);
                blended = number.b > 0.5 && other.b > 0.5 && c.a > 0.5 && o.a > 0.5;
                blend = mix(c.rgb, o.rgb, part);
                if (part > 0.5)
                    number = other;
            }
            if (number.b < 0.5)
                discard;
            dot = uint(number.r * 255.0 + 0.5) | uint(number.g * 255.0 + 0.5) << 8;
#endif
        } else if (options.y != 0u && drawing != 1u) {  /* between four dots */
            vec2 q = p - 0.5, f = fract(q);
            ivec2 first = ivec2(floor(q));
            float all = 0.0, heaviest = 0.0;
            for (int i = 0; i < 4; i++) {
                ivec2 o = ivec2(i & 1, i >> 1);
                float w = (o.x == 1 ? f.x : 1.0 - f.x) * (o.y == 1 ? f.y : 1.0 - f.y);
                uint d;
                vec3 c;
                if (!fetch(clamp(first + o, ivec2(0), most), d) || !plain(d, c))
                    continue;
                all += w;
                blend += c * w;
                if (w > heaviest) {
                    heaviest = w;
                    dot = d;
                }
            }
            if (all < 0.5)
                discard;
            blend /= all;
            blended = true;
        } else if (!fetch(clamp(ivec2(floor(p)), ivec2(0), most), dot))
            discard;
    } else
        dot = bank;

    if (drawing == 1u) {                    /* a shadow: only how much darker */
        color_out = kind_out = vec4(0.5);
        place_out = speed_out = vec4(0);
        return;
    }
    uint control = reg(0xE0u);
    bool rgb = (dot & 0x8000u) != 0u && (control & 32u) != 0u;
    uint priority = 0u, ratio = 0u, number = 0u;
    bool shadow = false;
    vec3 color;
    float weight = 1.0, cover = 1.0;

    if (rgb) {
        color = blended ? blend : rgb555(dot);
        if (drawing >= 4u)
            color = clamp(color + shade, 0.0, 1.0);
    } else {
        split(dot, priority, ratio, number, shadow);
        if (number == 0u && !shadow)
            discard;
        color = blended ? blend : color_of(number + ((reg(0xE4u) >> 4 & 7u) << 8));
        if (number == 0u && shadow || number == (0x7FEu & ((1u << 11) - 1u)) && (control & 15u) < 2u)
            shadow = true;
    }
    if (drawing == 2u || drawing == 6u)
        color *= 0.5;
    if (drawing == 3u || drawing == 7u)
        weight = 0.5;
    if ((mode & 256u) != 0u) {              /* a mesh: every second dot, or half as strong */
        if (options.x != 0u)
            weight = cover = 0.5;
        else if (((uint(gl_FragCoord.x / scale.z) ^ uint(gl_FragCoord.y / scale.w)) & 1u) != 0u)
            discard;
    }
    uint priorities = reg(0xF0u + (priority & 6u)), ratios = reg(0x100u + (ratio & 6u));
    uint level = priorities >> ((priority & 1u) * 8u) & 7u, strength = ratios >> ((ratio & 1u) * 8u) & 31u;
    uint flags = (rgb ? 1u : 0u) | (shadow ? 2u : 0u) | ((REST(number & 2047u) >> 24 & 1u) << 2) | (command.z & 48u) >> 1 | (command.z & 128u) >> 2;    /* 8: a panel, 16: it shines, 24: a little, 32: never */
    if (level == 0u)
        discard;
    color_out = vec4(color * weight, weight);
    kind_out = vec4(float(level) / 8.0, float(strength) / 32.0, float(flags) / 64.0, cover);
}
#endif
