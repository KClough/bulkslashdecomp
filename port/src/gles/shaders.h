/* The shaders of render.c, for OpenGL ES 3 */

static const char head[] =
"precision highp float;\n"
"precision highp int;\n"
"precision highp usampler2D;\n";

/* ---- VDP1 ---- */

static const char quad_vert[] =
"layout(location = 0) in vec4 place;\n"
"layout(location = 1) in vec3 texture_at;\n"            /* with the third the pair is divided by */
"layout(location = 2) in vec4 shade_in;\n"
"layout(location = 3) in uvec3 command_in;\n"           /* picture | size, mode | color, how it is drawn */
"out vec3 uvq;\n"
"out mediump vec3 shade;\n"
"flat out uvec3 command;\n"
"void main() { gl_Position = place; uvq = texture_at; shade = (shade_in.rgb - 16.0) / 31.0; command = command_in; }\n";

/* What VDP2 later needs to know of each dot is settled here. FORMAT: as the command's, 6: one color, 7: a film's own
 * picture; SHADE: 1: a shadow, 2: shaded; MESH: every second dot. The rest is the sprites' type. color_out.a: 0: nothing, else 16 * priority + a code: 0 to 7: its
 * color is calculated with this ratio, 8: it isn't, 9: a shadow, 10: half of what is behind it is to be seen */
static const char quad_frag[] =
"uniform usampler2D words;\n"
"uniform mediump sampler2D colors;\n"
"uniform mediump sampler2D film;\n"
"uniform uvec4 table;\n"                    /* 4 bits for each priority register, a bit for each level that mixes, the same by the color, the last for RGB */
"uniform uint colors_from;\n"
"uniform vec3 dots;\n"                      /* VDP1's for one of the picture's; how high it is */
"in vec3 uvq;\n"
"in mediump vec3 shade;\n"
"flat in uvec3 command;\n"
"#if OVER\n"
"inout vec4 color_out;\n"
"#else\n"
"out vec4 color_out;\n"
"#endif\n"
"uint word(uint at) { return texelFetch(words, ivec2(at >> 1 & 511u, at >> 10 & 511u), 0).r; }\n"
"uint one(uint at) { return word(at) >> (8u - (at & 1u) * 8u) & 255u; }\n"
"void main()\n"
"{\n"
"    uint mode = command.y >> 16, bank = command.y & 0xFFFFu, drawing = mode & 7u, dot = bank;\n"
"    const bool whole = FORMAT == 7;\n"
"    vec3 color;\n"
"#if FORMAT != 6\n"
"    {\n"
"        ivec2 size = ivec2(command.x >> 5 & 504u, command.x & 255u);\n"
"        vec2 q = uvq.xy / uvq.z;\n"
"#if FORMAT == 7\n"
"            color = texture(film, q).rgb;\n"
"            dot = 0x8000u;\n"
"#else\n"
"        {\n"
"            ivec2 p = clamp(ivec2(floor(q * vec2(size))), ivec2(0), size - 1);\n"
"            uint at = uint(p.y * size.x + p.x), picture = command.x >> 16 << 3, n;\n"
"            bool see_through = (mode & 64u) == 0u, ends = (mode & 128u) == 0u;\n"
"#if FORMAT < 2\n"
"                n = word(picture + (at >> 1)) >> (12u - (at & 3u) * 4u) & 15u;\n"
"                if (n == 0u && see_through || n == 15u && ends)\n"
"                    discard;\n"
"                dot = FORMAT == 0 ? (bank & 0xFFF0u) | n : word((bank << 3) + n * 2u);\n"
"#elif FORMAT < 5\n"
"                uint mask = FORMAT == 2 ? 63u : FORMAT == 3 ? 127u : 255u;\n"
"                n = one(picture + at);\n"
"                if (n == 0u && see_through || n == 255u && ends)\n"
"                    discard;\n"
"                dot = (bank & ~mask) | (n & mask);\n"
"#else\n"
"                dot = word(picture + at * 2u);\n"
"                if (dot == 0x7FFFu && ends || (dot & 0x8000u) == 0u && see_through)\n"
"                    discard;\n"
"#endif\n"
"        }\n"
"#endif\n"
"    }\n"
"#endif\n"
"#if SHADE == 1\n"                       /* a shadow: only how much darker */
"    color_out = vec4(0.5);\n"
"    return;\n"
"#else\n"
"#if MESH\n"
"    if (\n"      /* a mesh: every second dot */
"        ((uint(gl_FragCoord.x * dots.x) ^ uint((dots.z - gl_FragCoord.y) * dots.y)) & 1u) != 0u)\n"
"        discard;\n"
"#endif\n"
"    uint priority = 0u, ratio = 0u;\n"
"    bool shadow = false, mixes;\n"
"    if ((dot & RGB) != 0u) {\n"
"        if (!whole)\n"
"            color = vec3(uvec3(dot, dot >> 5, dot >> 10) & 31u) / 31.0;\n"
"#if SHADE == 2\n"
"        color = clamp(color + shade, 0.0, 1.0);\n"
"#endif\n"
"        mixes = table.w != 0u;\n"
"    } else {\n"
"        uint number = dot & NUMBER;\n"
"        shadow = (dot & SHADOW) != 0u;\n"
"        if (number == 0u && !shadow)\n"
"            discard;\n"
"        shadow = shadow || number == 0x7FEu && SHADOW == 0u;\n"
"        priority = dot >> AT & BITS;\n"
"        ratio = dot >> RATIO & RATIO_BITS;\n"
"        mediump vec4 c = texelFetch(colors, ivec2(number + colors_from & 2047u, 0), 0);\n"
"        if (!whole)\n"
"            color = c.rgb;\n"
"        mixes = table.z != 0u && c.a > 0.5;\n"
"    }\n"
"    if (drawing == 2u || drawing == 6u)\n"
"        color *= 0.5;\n"
"    uint level = table.x >> (priority & 7u) * 4u & 7u;\n"
"    if (level == 0u)\n"
"        discard;\n"
"    mixes = mixes || (table.y >> level & 1u) != 0u;\n"
"    uint code = shadow ? 9u : (command.z & 8u) != 0u ? 10u : mixes ? ratio & 7u : 8u;\n"
"#if OVER\n"                             /* half of it over what is there, all of it where nothing is */
"    if (color_out.a > 0.0) {\n"
"        color = (color + color_out.rgb) * 0.5;\n"
"        if ((command.z & 8u) != 0u) {\n"     /* a mesh over a shape: that shape still hides what is behind it */
"            color_out.rgb = color;\n"
"            return;\n"
"        }\n"
"    }\n"
"#endif\n"
"    color_out = vec4(color, float(level << 4 | code) / 255.0);\n"
"#endif\n"
"}\n";

/* ---- VDP2 ---- */

static const char wide_vert[] =
"out vec2 at;\n"
"void main()\n"
"{\n"
"    vec2 p = vec2(gl_VertexID == 1 ? 3.0 : -1.0, gl_VertexID == 2 ? 3.0 : -1.0);\n"
"    at = vec2(p.x * 0.5 + 0.5, 0.5 - p.y * 0.5);\n"
"    gl_Position = vec4(p, 0, 1);\n"
"}\n";

/* The same for some blocks of it: only where something is */
static const char blocks_vert[] =
"layout(location = 0) in vec2 place;\n"
"out vec2 at;\n"
"void main() { at = place; gl_Position = vec4(place.x * 2.0 - 1.0, 1.0 - place.y * 2.0, 0, 1); }\n";

/* The same for a part of the second screen, whose first row is at the top of its memory */
static const char bottom_vert[] =
"layout(location = 0) in vec2 place;\n"
"uniform vec4 where;\n"                     /* left, top, width, height: parts of the screen */
"out vec2 at;\n"
"void main() { at = place; gl_Position = vec4((where.xy + place * where.zw) * 2.0 - 1.0, 0, 1); }\n";

/* The sky as large as it is shown on the second screen, all around: words holds the numbers of its colors */
static const char sky_frag[] =
"uniform usampler2D words;\n"
"uniform mediump sampler2D colors;\n"
"uniform vec2 from;\n"                      /* how many columns and rows */
"in vec2 at;\n"
"out vec4 color_out;\n"
"vec3 dot_at(vec2 to)\n"
"{\n"
"    ivec2 p = ivec2(floor(to * from));\n"
"    return texelFetch(colors, ivec2(texelFetch(words, ivec2(p.x & 1023, clamp(p.y, 0, int(from.y) - 1)), 0).r & 2047u, 0), 0).rgb;\n"
"}\n"
"void main()\n"                              /* a dot is about as large as the screen's: four places in each, or stars come and go as it turns */
"{\n"
"    vec2 x = dFdx(at) * 0.25, y = dFdy(at) * 0.25;\n"
"    color_out = vec4((dot_at(at - x - y) + dot_at(at + x - y) + dot_at(at - x + y) + dot_at(at + x + y)) * 0.25, 1);\n"
"}\n";

/* The second screen: that sky, from the column that the view has, and the panels over it */
static const char lower_frag[] =
"uniform mediump sampler2D sky, dots;\n"
"uniform highp ivec2 turned;\n"             /* the first column, and how many it has. 0: there is no sky */
"uniform vec3 added;\n"
"in vec2 at;\n"
"out mediump vec4 color_out;\n"
"void main()\n"
"{\n"
"    mediump vec4 c = texture(dots, at);\n"
"    mediump vec3 behind = vec3(0);\n"
"    if (turned.y > 0)\n"
"        behind = clamp(texelFetch(sky, ivec2((int(gl_FragCoord.x) + turned.x) % turned.y, int(gl_FragCoord.y)), 0).rgb + added, 0.0, 1.0);\n"
"    color_out = vec4(c.rgb + behind * (1.0 - c.a), 1);\n"
"}\n";

/* A scroll screen: render.c made its dots, ready to lie over what is behind them. The menu as well */
static const char panel_frag[] =
"uniform mediump sampler2D dots;\n"
"in vec2 at;\n"
"out mediump vec4 color_out;\n"
"void main() { color_out = texture(dots, at); }\n";

/* One that mixes, with VDP1's picture next behind it: it mixes with the color itself of those dots, also where they let
 * something through */
static const char over_frag[] =
"uniform mediump sampler2D dots;\n"
"uniform mediump sampler2D mask;\n"           /* VDP1's picture here */
"uniform vec3 added;\n"
"uniform ivec2 which;\n"
"in vec2 at;\n"
"out vec4 color_out;\n"
"void main()\n"
"{\n"
"    vec4 c = texture(dots, at), s = texelFetch(mask, ivec2(vec2(at.x, 1.0 - at.y) * vec2(textureSize(mask, 0))), 0);\n"
"    int kind = int(s.a * 255.0 + 0.5), level = kind >> 4;\n"
"    if (level >= which.x && level <= which.y && (kind & 15) < 8 && dot(c, vec4(1)) > 0.0)\n"
"        c = vec4(c.rgb + clamp(s.rgb + added, 0.0, 1.0) * (1.0 - c.a), 1);\n"
"    color_out = c;\n"
"}\n";

/* VDP1's picture: the dots of some priorities */
static const char sprites_frag[] =
"uniform mediump sampler2D drawn;\n"
"uniform mediump sampler2D mask;\n"
"uniform vec4 kinds[11];\n"                 /* what a dot's color is multiplied with, and how much of what is behind it hides */
"uniform vec3 added;\n"
"uniform ivec3 which;\n"                    /* from and to this priority; whether some of it is hidden */
"in vec2 at;\n"
"out vec4 color_out;\n"
"void main()\n"
"{\n"
"    vec4 c = texelFetch(drawn, ivec2(vec2(at.x, 1.0 - at.y) * vec2(textureSize(drawn, 0))), 0);\n"
"    int kind = int(c.a * 255.0 + 0.5), level = kind >> 4;\n"
"    if (level < which.x || level > which.y)\n"
"        discard;\n"
"    if (which.z != 0 && (int(texture(mask, at).r * 255.0 + 0.5) & 1) != 0)\n"
"        discard;\n"
"    vec4 k = kinds[min(kind & 15, 10)];\n"
"    color_out = vec4(clamp(c.rgb + added, 0.0, 1.0) * k.r, k.a);\n"
"}\n";

/* The turning screen. FORMAT, TWO (cells across a character) and FLAT (a bitmap) are given; TABLE: it may have a table
 * of coefficients or a window between both parameters; else the first is the ground by the camera or has no table */
static const char ground_vert[] =
"uniform vec4 screen;\n"                    /* its size in dots; the field of view, 1 */
"uniform vec2 middle;\n"
"uniform mat3 lines[2];\n"                  /* for each parameter table: across, down, and what they are divided by (or the coefficients' place) */
"out vec2 at;\n"
"out vec3 first, second;\n"
"out vec2 dot_at;\n"
"void main()\n"
"{\n"
"    vec2 p = vec2(gl_VertexID == 1 ? 3.0 : -1.0, gl_VertexID == 2 ? 3.0 : -1.0);\n"
"    at = vec2(p.x * 0.5 + 0.5, 0.5 - p.y * 0.5);\n"
"    vec3 d = vec3((at * screen.xy - middle) * screen.z + middle, 1);\n"
"    dot_at = d.xy;\n"
"    first = lines[0] * d;\n"
"    second = lines[1] * d;\n"
"    gl_Position = vec4(p, 0, 1);\n"
"}\n";

static const char ground_frag[] =
"uniform usampler2D words;\n"
"uniform usampler2D map;\n"                 /* for each character of both screens: its name, palette, flips, front, special: find_map() */
"uniform mediump sampler2D colors;\n"
"uniform mediump sampler2D mask;\n"
"uniform ivec4 how;\n"                      /* RPMD, 1: the first is divided, 2: some of it is hidden, see-through */
"uniform uint base[2];\n"                   /* a bitmap's place */
"uniform ivec4 whole[2];\n"                 /* how large all planes are, less 1; outside: 0: they go on, 1: nothing; where its characters begin in the map */
"uniform ivec2 most[2];\n"
"uniform uvec3 numbers;\n"                  /* palette | special, added to a number, which priority (1: 0, 2: 1, 3: both) */
"uniform vec4 mixed;\n"                     /* for dots that mix; for others it is 1, 1 */
"uniform int choice;\n"                     /* which mix: 0: none, 1: all, 2: by the pattern, 3: by the color */
"uniform vec3 added;\n"
"in vec2 at;\n"
"in vec3 first, second;\n"
"in vec2 dot_at;\n"
"out vec4 color_out;\n"
"uint word(uint a) { return texelFetch(words, ivec2(a >> 1 & 511u, a >> 10 & 511u), 0).r; }\n"
"uint one(uint a) { return word(a) >> (8u - (a & 1u) * 8u) & 255u; }\n"
"#ifdef TABLE\n"
"uniform uvec4 table[2];\n"                 /* the coefficients: 1: there are; words; where; mode */
"uniform vec4 scale[2];\n"                  /* kx, ky, xp, yp */
"bool turned(int n, vec3 l, out vec2 q)\n"
"{\n"
"    vec4 k = scale[n];\n"
"    if (table[n].x != 0u) {\n"
"        uint low = uint(floor(l.z));\n"
"        vec2 v;\n"
"        bvec2 off;\n"
"        for (uint i = 0u; i < 2u; i++) {\n"
"            float f;\n"
"            bool o;\n"
"            if (table[n].y != 0u) {\n"
"                uint w = word(table[n].z + (low + i) * 2u);\n"
"                o = (w & 0x8000u) != 0u;\n"
"                f = float(int(w << 17) >> 17) / 1024.0;\n"
"            } else {\n"
"                uint a = table[n].z + (low + i) * 4u, w = word(a) << 16 | word(a + 2u);\n"
"                o = (w & 0x80000000u) != 0u;\n"
"                f = float(int(w << 8) >> 8) / 65536.0;\n"
"            }\n"
"            if (i == 0u) { v.x = f; off.x = o; } else { v.y = f; off.y = o; }\n"
"        }\n"
"        if (off.x)\n"
"            return false;\n"
"        float f = off.y ? v.x : mix(v.x, v.y, fract(l.z));\n"
"        if (table[n].w == 0u) k.xy = vec2(f);\n"
"        else if (table[n].w == 1u) k.x = f;\n"
"        else if (table[n].w == 2u) k.y = f;\n"
"        else k.z = f * 256.0;\n"
"    }\n"
"    q = k.xy * l.xy + k.zw;\n"
"    return true;\n"
"}\n"
"#endif\n"
"vec4 ground()\n"
"{\n"
"    int n = PARAMETERS == 1 ? 1 : 0, marks = 0;\n"
"    vec2 q;\n"
"    if (MASKED != 0) {\n"
"        marks = int(texture(mask, at).r * 255.0 + 0.5);\n"
"        if ((marks & 2) != 0)\n"
"            return vec4(0);\n"
"    }\n"
"#ifdef TABLE\n"
"    if (PARAMETERS == 3)\n"
"        n = marks >> 2 & 1;\n"
"    bool there = true;\n"
"    if (n == 0 && DIVIDED != 0) {\n"
"        there = first.z > 0.0;\n"
"        q = first.xy / max(first.z, 1e-6);\n"
"    } else\n"
"        there = turned(n, n == 0 ? first : second, q);\n"
"    if (!there && PARAMETERS == 2) {\n"
"        n = 1;\n"
"        there = turned(1, second, q);\n"
"    }\n"
"    if (!there)\n"
"        return vec4(0);\n"
"#else\n"
"    q = n == 0 ? first.xy : second.xy;\n"
"    if (n == 0 && DIVIDED != 0) {\n"
"        if (first.z > 0.0)\n"
"            q /= first.z;\n"
"        else if (PARAMETERS == 2) {\n"
"            n = 1;\n"
"            q = second.xy;\n"
"        } else\n"
"            return vec4(0);\n"
"    }\n"
"#endif\n"
"    ivec2 p = ivec2(floor(q));\n"
"    if (OVER != 0 && whole[n].z != 0 && (any(lessThan(p, ivec2(0))) || any(greaterThanEqual(p, most[n]))))\n"
"        return vec4(0);\n"
"    p &= whole[n].xy;\n"
"    uint palette = numbers.x & 127u, where, index;\n"
"    bool front = false, special = (numbers.x & 256u) != 0u, rgb = false, seen;\n"
"#if FLAT\n"
"    where = base[n];\n"
"    index = uint(p.y * (whole[n].x + 1) + p.x);\n"
"#else\n"
"    {\n"
"        const int cell_shift = TWO != 0 ? 4 : 3, last = (1 << cell_shift) - 1;\n"
"        const uint bytes = FORMAT == 0 ? 32u : FORMAT == 1 ? 64u : FORMAT < 4 ? 128u : 256u;\n"
"        uint e = texelFetch(map, ivec2(p.x >> cell_shift, (p.y >> cell_shift) + whole[n].w), 0).r;\n"
"        ivec2 i = (p & last) ^ (ivec2(uvec2(e >> 22, e >> 23) & 1u) * last);\n"
"        where = (e & 0x7FFFu) * 32u + (TWO != 0 ? uint((i.y >> 3) * 2 + (i.x >> 3)) * bytes : 0u);\n"
"        palette = e >> 15 & 127u;\n"
"        front = (e & 0x1000000u) != 0u;\n"
"        special = (e & 0x2000000u) != 0u;\n"
"        index = uint((i.y & 7) * 8 + (i.x & 7));\n"
"    }\n"
"#endif\n"
"    if (SPLIT != 0 && (numbers.z & (front ? 2u : 1u)) == 0u)\n"
"        return vec4(0);\n"
"    uint d;\n"
"    vec4 color;\n"
"#if FORMAT == 0\n"
"    d = word(where + (index >> 1)) >> (12u - (index & 3u) * 4u) & 15u;\n"
"    seen = d != 0u;\n"
"    d += palette << 4;\n"
"#elif FORMAT == 1\n"
"    d = one(where + index);\n"
"    seen = d != 0u;\n"
"    d += (palette & 0x70u) << 4;\n"
"#elif FORMAT == 2\n"
"    d = word(where + index * 2u) & 0x7FFu;\n"
"    seen = d != 0u;\n"
"#elif FORMAT == 3\n"
"    d = word(where + index * 2u);\n"
"    seen = (d & 0x8000u) != 0u;\n"
"    color = vec4(vec3(uvec3(d, d >> 5, d >> 10) & 31u) / 31.0, 1);\n"
"#else\n"
"    d = word(where + index * 4u) << 16 | word(where + index * 4u + 2u);\n"
"    seen = (d & 0x80000000u) != 0u;\n"
"    color = vec4(vec3(uvec3(d, d >> 8, d >> 16) & 255u) / 255.0, 1);\n"
"#endif\n"
"    if (!seen && how.z != 0)\n"
"        return vec4(0);\n"
"#if FORMAT < 3\n"
"    color = texelFetch(colors, ivec2(d + numbers.y & 2047u, 0), 0);\n"
"#endif\n"
"    vec4 k = choice == 1 || choice == 2 && special || choice == 3 && color.a > 0.5 ? mixed : vec4(1);\n"
"    return vec4(clamp(color.rgb + added, 0.0, 1.0) * k.r, k.a);\n"
"}\n"
"uniform mediump sampler2D drawn;\n"          /* VDP1's picture, if some of it is next in front */
"uniform vec4 kinds[11];\n"
"uniform vec3 drawn_added;\n"
"uniform ivec2 which;\n"
"void main()\n"
"{\n"
"    vec4 c = vec4(0), k = vec4(0);\n"
"    if (OVER_IT != 0) {\n"
"        c = texelFetch(drawn, ivec2(vec2(at.x, 1.0 - at.y) * vec2(textureSize(drawn, 0))), 0);\n"
"        int kind = int(c.a * 255.0 + 0.5), level = kind >> 4;\n"
"        if (level >= which.x && level <= which.y) {\n"
"            k = kinds[min(kind & 15, 10)];\n"
"            c.rgb = clamp(c.rgb + drawn_added, 0.0, 1.0) * k.r;\n"
"            if (k.a == 1.0) {\n"              /* nothing of the ground is to be seen */
"                color_out = vec4(c.rgb, 1);\n"
"                return;\n"
"            }\n"
"        } else\n"
"            c.rgb = vec3(0);\n"
"    }\n"
"    vec4 g = ground();\n"
"    color_out = vec4(c.rgb + g.rgb * (1.0 - k.a), k.a + g.a * (1.0 - k.a));\n"
"}\n";

/* The player's colors: as fit.frag */
static const char look_frag[] =
"uniform sampler2D picture;\n"
"uniform vec4 look;\n"                      /* exponent, contrast, brightness, saturation */
"in vec2 at;\n"
"uniform vec3 lines;\n"                     /* how many the Saturn has for one dot here, how dark between them; how high it is */
"out vec4 color_out;\n"
"void main()\n"
"{\n"
"    vec3 c = texelFetch(picture, ivec2(vec2(at.x, 1.0 - at.y) * vec2(textureSize(picture, 0))), 0).rgb;\n"
"    c = pow(c, vec3(look.x));\n"
"    c = (c - 0.5) * look.y + 0.5 + look.z;\n"
"    c = mix(vec3(dot(c, vec3(0.299, 0.587, 0.114))), c, look.w);\n"
"    if (lines.y > 0.0) {\n"
"        float a = fract((lines.z - gl_FragCoord.y) * lines.x) - 0.5;\n"
"        c *= 1.0 + lines.y * (0.35 - 4.0 * a * a);\n"
"    }\n"
"    color_out = vec4(clamp(c, 0.0, 1.0), 1);\n"
"}\n";
