/* For phones: draws what edges.frag found */
/* How much of the dot beyond the edge is at the place p of a dot; aside: where that one is */
float beyond(vec2 kept, vec2 p, float soft, out ivec2 aside)
{
    vec2 f = fract(p) - 0.5;
    uint all = uint((f.y < 0.0 ? kept.x : kept.y) * 255.0 + 0.5), how = f.x < 0.0 ? all & 15u : all >> 4;
    aside = (how & 2u) != 0u ? ivec2(f.x < 0.0 ? -1 : 1, 0) : ivec2(0, f.y < 0.0 ? -1 : 1);
    if (how == 0u)
        return 0.0;
    f = abs(f);
    float over = f.x + f.y - 0.5;
    if ((how & 4u) != 0u)
        over = max(over, (0.5 * f.x + f.y - 0.5) * 0.9);
    if ((how & 8u) != 0u)
        over = max(over, (f.x + 0.5 * f.y - 0.5) * 0.9);
    return smoothstep(-0.5, 0.5, over / max(soft, 0.02));
}
