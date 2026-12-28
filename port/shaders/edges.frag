#version 450
/* For phones: "Drawn" worked out once for each dot of the layers (see drawn.glsl), not for each of the screen. The layers' dots are
 * in a texture; for each quarter of a dot this says whether an edge cuts its corner and how: four bits */
layout(location = 0) out vec2 edges_out;    /* the quarters at the top: left in the low bits, right in the high ones; those below */
layout(set = 2, binding = 0) uniform sampler2D dots;
layout(set = 3, binding = 0) uniform Part { ivec4 part; };     /* where this layer is in it, how large less 1: it goes around */

float apart(mediump vec4 a, mediump vec4 b)
{
    if (a.a < 0.5 || b.a < 0.5)
        return a.a < 0.5 && b.a < 0.5 ? 0.0 : 1.0;
    mediump vec3 d = a.rgb - b.rgb;
    mediump float y = dot(d, vec3(0.299, 0.587, 0.114));
    return abs(y) + 0.15 * (abs(d.r - y) + abs(d.b - y));
}

/* 1: there is one, 2: beyond it is the dot at the side, not the one above or below, 4: it is flat, 8: steep */
float quarter(mediump vec4 E, mediump vec4 F, mediump vec4 H, mediump vec4 I, mediump vec4 B, mediump vec4 D, mediump vec4 C,
              mediump vec4 G, mediump vec4 F4, mediump vec4 H5, mediump vec4 I4, mediump vec4 I5)
{
    float to_f = apart(E, F), to_h = apart(E, H);
    if (to_f < 0.02 || to_h < 0.02)
        return 0.0;
    float to_c = apart(E, C), to_g = apart(E, G);
    if (to_c + to_g + apart(I, F4) + apart(I, H5) + 4.0 * apart(H, F) >=
        apart(H, D) + apart(H, I5) + apart(F, I4) + apart(F, B) + 4.0 * apart(E, I))
        return 0.0;
    float flat_by = apart(F, G), steep_by = apart(H, C);
    return 1.0 + (to_f <= to_h ? 2.0 : 0.0) + (2.0 * flat_by <= steep_by && to_g > 0.02 && apart(D, G) > 0.02 ? 4.0 : 0.0) +
           (flat_by >= 2.0 * steep_by && to_c > 0.02 && apart(B, C) > 0.02 ? 8.0 : 0.0);
}

#define DOT(x, y) texelFetch(dots, part.xy + ((at + ivec2(x, y)) & part.zw), 0)
void main()
{
    ivec2 at = ivec2(gl_FragCoord.xy) - part.xy;
    mediump vec4 E = DOT(0, 0), l = DOT(-1, 0), r = DOT(1, 0), u = DOT(0, -1), d = DOT(0, 1);
    mediump vec4 lu = DOT(-1, -1), ru = DOT(1, -1), ld = DOT(-1, 1), rd = DOT(1, 1);
    mediump vec4 ll = DOT(-2, 0), rr = DOT(2, 0), uu = DOT(0, -2), dd = DOT(0, 2);
    mediump vec4 llu = DOT(-2, -1), lld = DOT(-2, 1), rru = DOT(2, -1), rrd = DOT(2, 1);
    mediump vec4 luu = DOT(-1, -2), ruu = DOT(1, -2), ldd = DOT(-1, 2), rdd = DOT(1, 2);
    edges_out = vec2(quarter(E, l, u, lu, d, r, ld, ru, ll, uu, llu, luu) + 16.0 * quarter(E, r, u, ru, d, l, rd, lu, rr, uu, rru, ruu),
                     quarter(E, l, d, ld, u, r, lu, rd, ll, dd, lld, ldd) + 16.0 * quarter(E, r, d, rd, u, l, ru, ld, rr, dd, rrd, rdd)) / 255.0;
}
