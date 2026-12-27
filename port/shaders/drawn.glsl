/* Pixel art drawn anew: where the dots make a slanted edge, the corner of a dot takes the color of the dots beyond it.
 * It goes by the rule of Hyllian's xBR: an edge runs where the colors along it are more alike than those across it.
 * dot_color() is for the file that includes this: a dot's color, and whether there is one. */
#ifndef LEAN
vec4 dot_color(ivec2 p);

#endif
#ifdef LEAN                                 /* numbers of 16 bits are enough here, and a phone's card has room for twice as many */
#define SMALL mediump
#else
#define SMALL
#endif
SMALL float apart(SMALL vec4 a, SMALL vec4 b)
{
    if (a.a < 0.5 || b.a < 0.5)
        return a.a < 0.5 && b.a < 0.5 ? 0.0 : 1.0;
    SMALL vec3 d = a.rgb - b.rgb;
    SMALL float y = dot(d, vec3(0.299, 0.587, 0.114));
    return abs(y) + 0.15 * (abs(d.r - y) + abs(d.b - y));
}

#ifdef LEAN
/* The same for phones. The twelve dots come one after the other from one loop, so that what looks one up is there only once,
 * and each is compared at once: all of their colors together would need more room than a phone's card has for a dot */
struct Edge { uvec4 near; uint C, G; float along, across, flat_by, steep_by; bvec4 differ; };      /* near: E, F, H, I; differ: E from G,
                                             * D from G, E from C, B from C */
const Edge no_dots = Edge(uvec4(0), 0u, 0u, 0.0, 0.0, 0.0, 0.0, bvec4(false));

/* A dot in one number: its color's three of 8 bits, or of 5; then whether they are of 5, whether it is there */
uint packed_dot(vec3 color, bool five, bool there)
{
    uvec3 n = uvec3(color * (five ? 31.0 : 255.0) + 0.5);
    return there ? n.r | n.g << 8 | n.b << 16 | (five ? 1u << 24 : 0u) | 1u << 25 : 0u;
}
mediump vec4 color_in(uint d)
{
    return vec4(vec3(float(d & 255u), float(d >> 8 & 255u), float(d >> 16 & 255u)) / ((d >> 24 & 1u) != 0u ? 31.0 : 255.0),
                float(d >> 25 & 1u));
}
/* The i-th dot from the one at p: E, F, H, I; C, G, F4, H5; D, I5, I4, B */
ivec2 around(vec2 p, int i)
{
    ivec2 s = ivec2(fract(p.x) < 0.5 ? -1 : 1, fract(p.y) < 0.5 ? -1 : 1);
    return s * (ivec2(0x787299u >> (i * 2), 0x2DD8A5u >> (i * 2)) & 3) - s;
}
/* Before the i-th: is it like one of the first two beside it already? Then there is no edge. So it is for most dots */
bool no_edge(Edge g, int i)
{
    return (i == 2 || i == 3) && apart(color_in(g.near.x), color_in(i == 2 ? g.near.y : g.near.z)) < 0.02;
}
void next_dot(inout Edge g, int i, uint one)
{
    if (i < 4) {                            /* near[i] = one would put it into slow memory */
        g.near = mix(g.near, uvec4(one), equal(ivec4(i), ivec4(0, 1, 2, 3)));
        return;
    }
    mediump vec4 c = color_in(one);
    float by = apart(color_in(i < 6 ? g.near.x : i < 8 ? g.near.w : i < 10 ? g.near.z : g.near.y), c);
    if (i < 8)
        g.along += by;
    else
        g.across += by;
    if (i != 4 && i != 5 && i != 8 && i != 11)
        return;
    float also = apart(color_in(i == 4 ? g.near.z : i == 5 ? g.near.y : i == 8 ? g.G : g.C), c);
    if (i == 4) {
        g.C = one;
        g.steep_by = also;
        g.differ.z = by > 0.02;
    } else if (i == 5) {
        g.G = one;
        g.flat_by = also;
        g.differ.x = by > 0.02;
    } else if (i == 8)
        g.differ.y = also > 0.02;
    else
        g.differ.w = also > 0.02;
}
float drawn(vec2 p, float soft, Edge g, out bool other_is_f)
{
    vec2 f = abs(fract(p) - 0.5);
    mediump vec4 E = color_in(g.near.x), F = color_in(g.near.y), H = color_in(g.near.z), I = color_in(g.near.w);
    other_is_f = apart(E, F) <= apart(E, H);
    if (g.along + 4.0 * apart(H, F) >= g.across + 4.0 * apart(E, I))
        return 0.0;
    float over = f.x + f.y - 0.5;
    if (2.0 * g.flat_by <= g.steep_by && g.differ.x && g.differ.y)
        over = max(over, (0.5 * f.x + f.y - 0.5) * 0.9);
    if (g.flat_by >= 2.0 * g.steep_by && g.differ.z && g.differ.w)
        over = max(over, (f.x + 0.5 * f.y - 0.5) * 0.9);
    return smoothstep(-0.5, 0.5, over / max(soft, 0.02));
}
#else
/* Which dot gives the place p its color besides its own, and how much of it; soft: how wide one dot of the screen is */
float drawn(vec2 p, float soft, out ivec2 other)
{
    ivec2 e = ivec2(floor(p)), s;
    vec2 f = fract(p) - 0.5;
    s = ivec2(f.x < 0.0 ? -1 : 1, f.y < 0.0 ? -1 : 1);     /* toward the nearest corner */
    f = abs(f);
    other = e;
    ivec2 x = ivec2(s.x, 0), y = ivec2(0, s.y);
    vec4 E = dot_color(e), F = dot_color(e + x), H = dot_color(e + y), I = dot_color(e + s);
    if (apart(E, F) < 0.02 || apart(E, H) < 0.02)
        return 0.0;
    vec4 B = dot_color(e - y), D = dot_color(e - x), C = dot_color(e + x - y), G = dot_color(e - x + y);
    vec4 F4 = dot_color(e + 2 * x), H5 = dot_color(e + 2 * y), I4 = dot_color(e + s + x), I5 = dot_color(e + s + y);
    float along = apart(E, C) + apart(E, G) + apart(I, F4) + apart(I, H5) + 4.0 * apart(H, F);
    float across = apart(H, D) + apart(H, I5) + apart(F, I4) + apart(F, B) + 4.0 * apart(E, I);
    if (along >= across)
        return 0.0;
    other = apart(E, F) <= apart(E, H) ? e + x : e + y;
    float flat_by = apart(F, G), steep_by = apart(H, C), over = f.x + f.y - 0.5;       /* over the line at 45 degrees */
    if (2.0 * flat_by <= steep_by && apart(E, G) > 0.02 && apart(D, G) > 0.02)
        over = max(over, (0.5 * f.x + f.y - 0.5) * 0.9);
    if (flat_by >= 2.0 * steep_by && apart(E, C) > 0.02 && apart(B, C) > 0.02)
        over = max(over, (f.x + 0.5 * f.y - 0.5) * 0.9);
    return smoothstep(-0.5, 0.5, over / max(soft, 0.02));
}
#endif
