/* Draws the picture with SDL's GPU interface.
 *
 * The shaders (port/shaders) read the Saturn's video memory as it is. First VDP1's sprites and polygons go into three
 * pictures (color, kind, coverage), then one pass does VDP2's layers, priorities, windows and color calculation. */
#include <math.h>
#include <stdlib.h>
#include "main.h"
#include "phone.h"
#include "touch.h"
#include "state.h"
#include "game.h"
#include "shaders.h"

enum { VRAM = 0x80000, REST = 2048 + 0x120 / 2, REGISTERS = 0x05F80000, COLORS = 0x05F00000,
       FILM = 4096, FILM_ROOM = FILM + 288 * 208 };     /* after the rest: a film's picture; in the two before it its size, and how */

typedef struct {
    float place[4], texture[3], shade[3], seen[3], speed[2];
    Uint32 command[4];
} Vertex;

typedef struct {
    Uint32 first, count;
    int window, shadow;
} Batch;

static SDL_GPUDevice *gpu;
static SDL_Window *window;
static SDL_GPUGraphicsPipeline *quad_pipeline[3], *shadow_pipeline[3], *screen_pipeline[2],
    /* 1: with what the effects need, 2: and motion blur */
     *fit_pipeline, *menu_pipeline, *copy_pipeline, *touch_pipeline,
    *corners_pipeline, *shine_pipeline, *effects_pipeline, *blur_pipeline;
#if MOBILE                                   /* with the edges drawn anew: the others are the lean ones */
static SDL_GPUGraphicsPipeline *quad_anew[3], *screen_anew[2], *sky_pipeline;
static SDL_GPUGraphicsPipeline *screen_bare[2], *screen_one[2];     /* for the tiles with no scroll screen, and with one: see panels_where() */
static SDL_GPUGraphicsPipeline *dots_pipeline, *edges_pipeline, *screen_kept[2], *kept_bare[2], *kept_one[2], *sprites_pipeline, *quad_kept[3];    /* the same in steps, for stages: see layers_dots() */
static SDL_GPUGraphicsPipeline *places_pipeline;
static SDL_GPUTexture *places;              /* a small copy of targets[2], for the ambient occlusion */
static SDL_GPUTexture *panels[3], *grounds[3];      /* the layers' dots, their kinds, their edges */
static SDL_GPUTexture *sprites[3];          /* the same of VDP1's pictures */
static int panels_old;
static int tiles_old = 1;                   /* the scroll screens may be others now: see draw_tiles() */
#endif
/* which of the settings can be had already; on a phone some come later: see later() */
static struct { int effects, blur, corners, glow, anew, kept, tiles; } have = { !MOBILE, !MOBILE, !MOBILE, !MOBILE, !MOBILE, 0, 0 };
static SDL_GPUBuffer *vertex_buffer;
#if MOBILE                                   /* VDP1's memory, VDP2's and the rest; for phones in textures of a word each dot */
static SDL_GPUTexture *saturn[3];
#else
static SDL_GPUBuffer *saturn[3];
#endif
static SDL_GPUTransferBuffer *upload, *rest_upload;
static SDL_GPUTexture *targets[4], *drawn, *scene, *world, *sky, *effects, *blurred, *corners, *near_glow[2], *wide_glow[2];
static SDL_GPUTexture *output, *menu_texture;       /* output: as large as in the window */
static SDL_GPUSampler *sampler, *between;           /* the nearest dot, or between four */
static int width, height;               /* of the picture as it is drawn */
static int output_width, output_height;
static int alone_width, alone_height;   /* without a window */
static float least = 1;                 /* see render_least() */
static SDL_Rect place;                  /* of the picture in the window */
static int fresh;                       /* the game made something new since the last picture */
static double stage_time;               /* in the game's frames */
static float part;                      /* the way from the frame before to this one, 0 to 1 */
static Vertex *vertices;
static int vertex_count, vertex_room, buffer_room;
static Batch *batches;
static int batch_count, batch_room;

#define PLACES SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT     /* as formats[2] */
static const SDL_GPUTextureFormat formats[4] = { SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT,
    SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT,
    SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT };
#define output_format SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM
#define GLOW SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT
#define EDGES SDL_GPU_TEXTUREFORMAT_R8G8_UNORM

static void *check(void *made, const char *what)
{
    if (!made)
        fail("%s: %s", what, SDL_GetError());
    return made;
}

static SDL_GPUShader *shader(const Uint32 *code, size_t size, int fragment, int samplers, int buffers, int uniforms)
{
    SDL_GPUShaderCreateInfo info;

    SDL_zero(info);
    info.code = (const Uint8 *)code;
    info.code_size = size;
    info.entrypoint = "main";
    info.format = SDL_GPU_SHADERFORMAT_SPIRV;
    info.stage = fragment ? SDL_GPU_SHADERSTAGE_FRAGMENT : SDL_GPU_SHADERSTAGE_VERTEX;
    info.num_samplers = (Uint32)(samplers + (MOBILE ? buffers : 0));
    info.num_storage_buffers = (Uint32)(MOBILE ? 0 : buffers);
    info.num_uniform_buffers = (Uint32)uniforms;
    return check(SDL_CreateGPUShader(gpu, &info), "A shader can't be used");
}
#define SHADER(name, ...) shader(name, sizeof name, __VA_ARGS__)

static SDL_GPUBuffer *buffer(Uint32 size, SDL_GPUBufferUsageFlags usage)
{
    SDL_GPUBufferCreateInfo info;

    SDL_zero(info);
    info.size = size;
    info.usage = usage;
    return check(SDL_CreateGPUBuffer(gpu, &info), "Not enough video memory");
}

#if MOBILE
/* A texture of so many words, so many of them in a row */
static SDL_GPUTexture *words(Uint32 count, Uint32 across)
{
    SDL_GPUTextureCreateInfo info;

    SDL_zero(info);
    info.type = SDL_GPU_TEXTURETYPE_2D;
    info.format = SDL_GPU_TEXTUREFORMAT_R32_UINT;
    info.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER;
    info.width = across;
    info.height = (count + across - 1) / across;
    info.layer_count_or_depth = info.num_levels = 1;
    return check(SDL_CreateGPUTexture(gpu, &info), "Not enough video memory");
}

static void send_words(SDL_GPUCopyPass *pass, SDL_GPUTransferBuffer *from, Uint32 offset, SDL_GPUTexture *to, Uint32 count, Uint32 across)
{
    const SDL_GPUTextureTransferInfo a = { from, offset, across, 0 };
    SDL_GPUTextureRegion b;

    SDL_zero(b);
    b.texture = to;
    b.w = across;
    b.h = (count + across - 1) / across;
    b.d = 1;
    SDL_UploadToGPUTexture(pass, &a, &b, true);
}
#endif

/* For 2 to 4 of the targets; a shadow makes what is there darker */
static SDL_GPUGraphicsPipeline *make_quads(int shadow, int count, int lean)
{
    static const SDL_GPUVertexAttribute attributes[] = {
        { 0, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, 0 },
        { 1, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3, 16 },
        { 2, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3, 28 },
        { 3, 0, SDL_GPU_VERTEXELEMENTFORMAT_UINT4, 60 },
        { 5, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, 52 },
        { 4, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3, 40 },
    };
    SDL_GPUVertexBufferDescription one = { 0, sizeof(Vertex), SDL_GPU_VERTEXINPUTRATE_VERTEX, 0 };
    SDL_GPUGraphicsPipelineCreateInfo info;
    SDL_GPUColorTargetDescription to[4];
    SDL_GPUShader *v = SHADER(quad_vert, 0, 0, 0, 0), *f = lean == 3 ? SHADER(quad_kept_frag, 1, 3, 3, 2) : lean == 2 ? SHADER(quad_anew_frag, 1, 0, 3, 2) : lean ? SHADER(quad_lean_frag, 1, 0, 3, 2) : SHADER(quad_frag, 1, 0, 3, 1);
    SDL_GPUGraphicsPipeline *made;
    int i;

    SDL_zero(info);
    SDL_zeroa(to);
    for (i = 0; i < 4; i++) {
        SDL_GPUColorTargetBlendState *b = &to[i].blend_state;
        to[i].format = formats[i];
        b->enable_blend = true;
        b->src_color_blendfactor = b->src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        b->dst_color_blendfactor = b->dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA;
        b->color_blend_op = b->alpha_blend_op = SDL_GPU_BLENDOP_ADD;
    }
    to[1].blend_state.dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ZERO;     /* the kind is the last one's, how much it hides adds up */
    info.vertex_shader = v;
    info.fragment_shader = f;
    info.vertex_input_state.vertex_buffer_descriptions = &one;
    info.vertex_input_state.num_vertex_buffers = 1;
    info.vertex_input_state.vertex_attributes = attributes;
    info.vertex_input_state.num_vertex_attributes = 6;
    info.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    info.rasterizer_state.enable_depth_clip = true;
    info.target_info.color_target_descriptions = to;
    info.target_info.num_color_targets = (Uint32)count;
    if (shadow) {
        to[0].blend_state.src_color_blendfactor = SDL_GPU_BLENDFACTOR_ZERO;
        to[0].blend_state.src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ZERO;
        to[0].blend_state.dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        for (i = 1; i < 4; i++)
            to[i].blend_state.enable_color_write_mask = true;   /* and nothing is written */
    }
    made = SDL_CreateGPUGraphicsPipeline(gpu, &info);
    SDL_ReleaseGPUShader(gpu, v);
    SDL_ReleaseGPUShader(gpu, f);
    return made;
}

static SDL_GPUGraphicsPipeline *screen_wide(SDL_GPUShader *f, SDL_GPUTextureFormat format, int over, int count)
{
    SDL_GPUGraphicsPipelineCreateInfo info;
    SDL_GPUColorTargetDescription to[3];
    SDL_GPUShader *v = SHADER(screen_vert, 0, 0, 0, 0);
    SDL_GPUGraphicsPipeline *made;

    SDL_zero(info);
    info.rasterizer_state.enable_depth_clip = true;         /* some phones can't do without */
    SDL_zeroa(to);
    to[0].format = to[1].format = to[2].format = format;
    if (over) {                             /* what is there shows through it */
        to[0].blend_state.enable_blend = true;
        to[0].blend_state.src_color_blendfactor = SDL_GPU_BLENDFACTOR_SRC_ALPHA;
        to[0].blend_state.dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA;
        to[0].blend_state.src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ZERO;
        to[0].blend_state.dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        to[0].blend_state.color_blend_op = to[0].blend_state.alpha_blend_op = SDL_GPU_BLENDOP_ADD;
    }
    info.vertex_shader = v;
    info.fragment_shader = f;
    info.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    info.target_info.color_target_descriptions = to;
    info.target_info.num_color_targets = (Uint32)count;
    made = SDL_CreateGPUGraphicsPipeline(gpu, &info);
    SDL_ReleaseGPUShader(gpu, v);
    SDL_ReleaseGPUShader(gpu, f);
    return made;
}

/* ---- getting ready ---- */

static void send_menu(SDL_GPUCommandBuffer *commands, SDL_Surface *s);
static void send_picture(SDL_GPUCommandBuffer *commands, SDL_Surface *s, SDL_GPUTexture **to);

/* The controls on the screen: their pictures are made when they are first needed */
static SDL_GPUTexture *touch_pictures[TOUCH_IMAGES];

static int get_touch(SDL_GPUCommandBuffer *commands, TouchPart *parts)
{
    static int version;
    const int n = touch_pipeline ? touch_parts(parts) : 0;
    int i;

    if (n && version != touch_version()) {
        version = touch_version();
        for (i = 0; i < TOUCH_IMAGES; i++) {
            SDL_ReleaseGPUTexture(gpu, touch_pictures[i]);
            touch_pictures[i] = NULL;
        }
    }
    for (i = 0; i < n; i++)
        if (!touch_pictures[parts[i].image]) {
            SDL_Surface *s = check(touch_image(parts[i].image, parts[i].size), "Not enough memory");
            send_picture(commands, s, &touch_pictures[parts[i].image]);
            SDL_DestroySurface(s);
        }
    return n;
}

static int size_is_wrong;                   /* set_vsync() is to have the pictures made anew */

/* When Android changes the window, the pictures may keep the size they had: it stretches them then. New ones get the right one */
static void right_size(int w, int h)
{
    static int was_w, was_h, tries;
    static Uint64 since;
    int window_w = 0, window_h = 0;

    SDL_GetWindowSizeInPixels(window, &window_w, &window_h);
    if (w != was_w || h != was_h) {
        log_line("pictures of %d x %d for a window of %d x %d", w, h, window_w, window_h);
        was_w = w;
        was_h = h;
        tries = 0;
        since = SDL_GetTicks();
    }
    if (w == window_w && h == window_h)
        since = SDL_GetTicks();
    else if (MOBILE && SDL_GetTicks() - since > 500 && tries < 3) {
        tries++;
        since = SDL_GetTicks();
        size_is_wrong = 1;
    }
}

static void to_screen(SDL_GPUCommandBuffer *commands, SDL_GPUTexture *screen, Uint32 w, Uint32 h, SDL_GPUTexture *what, SDL_Rect r)
{
    SDL_GPUColorTargetInfo to;
    SDL_GPUTextureSamplerBinding from = { what, sampler };
    SDL_GPUViewport v = { (float)r.x, (float)r.y, (float)r.w, (float)r.h, 0, 1 };
    SDL_GPURenderPass *pass;
    TouchPart parts[TOUCH_PARTS];
    const int count = (right_size((int)w, (int)h), touch_screen((int)w, (int)h), get_touch(commands, parts));
    int i;

    SDL_zero(to);
    to.texture = screen;
    to.load_op = SDL_GPU_LOADOP_CLEAR;
    to.store_op = SDL_GPU_STOREOP_STORE;
    pass = SDL_BeginGPURenderPass(commands, &to, 1, NULL);
    SDL_BindGPUGraphicsPipeline(pass, copy_pipeline);
    SDL_SetGPUViewport(pass, &v);
    SDL_BindGPUFragmentSamplers(pass, 0, &from, 1);
    SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
    if (count)
        SDL_BindGPUGraphicsPipeline(pass, touch_pipeline);
    for (i = 0; i < count; i++) {
        const SDL_GPUViewport place_of_it = { (float)parts[i].x, (float)parts[i].y, (float)parts[i].size, (float)parts[i].size, 0, 1 };
        from.texture = touch_pictures[parts[i].image];
        SDL_SetGPUViewport(pass, &place_of_it);
        SDL_BindGPUFragmentSamplers(pass, 0, &from, 1);
        SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
    }
    SDL_EndGPURenderPass(pass);
}

/* The graphics driver translates each shader for its card. That takes seconds the first time, so it is done beside the
 * window, several at once, while the window says so. */
typedef struct {
    SDL_GPUGraphicsPipeline **to;
    const Uint32 *code;                 /* NULL: the quads */
    size_t size;
    int samplers, buffers, uniforms, count, shadow;         /* count: targets */
    SDL_GPUTextureFormat format;
    const char *name;
    int lean;                           /* quads: 1: the lean ones, 2: with the edges drawn anew too, 3: with those that are kept */
} Job;
#define SCREEN(to, name, samplers, buffers, uniforms, format, count) \
    { &to, name, sizeof name, samplers, buffers, uniforms, count, 0, format, #name, 0 }
#define QUADS(to, count, shadow, lean) { &to, NULL, 0, lean == 3 ? 3 : 0, 3, 1, count, shadow, 0, #to, lean }
#if MOBILE
#define VDP2 vdp2_lean_frag
#else
#define VDP2 vdp2_frag
#endif
static const Job jobs[] = {             /* those that take longest first */
    SCREEN(screen_pipeline[0], VDP2, 2, 3, 1 + MOBILE, output_format, 1),
    SCREEN(screen_pipeline[1], VDP2, 2, 3, 1 + MOBILE, output_format, 3),
    QUADS(quad_pipeline[0], 2, 0, MOBILE), QUADS(quad_pipeline[1], 3, 0, MOBILE), QUADS(quad_pipeline[2], 4, 0, MOBILE),
    QUADS(shadow_pipeline[0], 2, 1, MOBILE), QUADS(shadow_pipeline[1], 3, 1, MOBILE), QUADS(shadow_pipeline[2], 4, 1, MOBILE),
#if MOBILE
    SCREEN(fit_pipeline, fit_frag, 1, 0, 1, output_format, 1),
    SCREEN(sky_pipeline, vdp2_sky_frag, 2, 3, 2, output_format, 1),
};
static const Job effect_jobs[] = {
#endif
    SCREEN(effects_pipeline, effects_frag, 8, 0, 1, output_format, 1),
    SCREEN(blur_pipeline, blur_frag, 6, 0, 1, output_format, 1),
#if !MOBILE
    SCREEN(fit_pipeline, fit_frag, 1, 0, 1, output_format, 1),
#endif
    SCREEN(corners_pipeline, corners_frag, 1, 0, 1, SDL_GPU_TEXTUREFORMAT_R16G16_FLOAT, 1),
#if MOBILE
    SCREEN(places_pipeline, copy_frag, 1, 0, 0, PLACES, 1),
#endif
    SCREEN(shine_pipeline, glow_frag, 1, 0, 1, GLOW, 1),
#if MOBILE
    SCREEN(screen_bare[0], vdp2_bare_frag, 2, 3, 2, output_format, 1),
    SCREEN(screen_bare[1], vdp2_bare_frag, 2, 3, 2, output_format, 3),
    SCREEN(screen_one[0], vdp2_one_frag, 2, 3, 2, output_format, 1),
    SCREEN(screen_one[1], vdp2_one_frag, 2, 3, 2, output_format, 3),
#endif
};
#if MOBILE
static const Job anew_jobs[] = {
    SCREEN(screen_anew[0], vdp2_anew_frag, 2, 3, 2, output_format, 1),
    SCREEN(screen_anew[1], vdp2_anew_frag, 2, 3, 2, output_format, 3),
    QUADS(quad_anew[0], 2, 0, 2), QUADS(quad_anew[1], 3, 0, 2), QUADS(quad_anew[2], 4, 0, 2),
    SCREEN(dots_pipeline, vdp2_dots_frag, 2, 3, 2, output_format, 2),
    SCREEN(edges_pipeline, edges_frag, 1, 0, 1, EDGES, 1),
    SCREEN(sprites_pipeline, quad_dots_frag, 0, 3, 2, output_format, 2),
    QUADS(quad_kept[0], 2, 0, 3), QUADS(quad_kept[1], 3, 0, 3), QUADS(quad_kept[2], 4, 0, 3),
    SCREEN(screen_kept[0], vdp2_kept_frag, 8, 3, 2, output_format, 1),
    SCREEN(screen_kept[1], vdp2_kept_frag, 8, 3, 2, output_format, 3),
    SCREEN(kept_bare[0], vdp2_kept_bare_frag, 8, 3, 2, output_format, 1),
    SCREEN(kept_bare[1], vdp2_kept_bare_frag, 8, 3, 2, output_format, 3),
    SCREEN(kept_one[0], vdp2_kept_one_frag, 8, 3, 2, output_format, 1),
    SCREEN(kept_one[1], vdp2_kept_one_frag, 8, 3, 2, output_format, 3),
};
#endif
enum { JOBS = SDL_arraysize(jobs), WORKERS = 6 };
static SDL_AtomicInt jobs_taken, jobs_made, jobs_done;      /* jobs_done: tried out too */
static SDL_AtomicInt may_show;          /* the card has nothing to do: the window can be drawn to without waiting */

static SDL_GPUTexture *small_texture(SDL_GPUTextureFormat format)
{
    SDL_GPUTextureCreateInfo info;

    SDL_zero(info);
    info.format = format;
    info.usage = SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER;
    info.width = info.height = info.layer_count_or_depth = info.num_levels = 1;
    return check(SDL_CreateGPUTexture(gpu, &info), "Not enough video memory");
}

/* For the shaders that read it; samplers: how many others they have */
static void bind_memory(SDL_GPURenderPass *pass, int samplers)
{
#if MOBILE
    SDL_GPUTextureSamplerBinding from[3];
    int i;

    for (i = 0; i < 3; i++) {
        from[i].texture = saturn[i];
        from[i].sampler = sampler;
    }
    SDL_BindGPUFragmentSamplers(pass, (Uint32)samplers, from, 3);
#else
    (void)samplers;
    SDL_BindGPUFragmentStorageBuffers(pass, 0, saturn, 3);
#endif
}

/* Some drivers wait with the work until something is drawn: draws nothing, once, into textures of one dot */
static void try_out(const Job *job)
{
    static const Uint8 nothing[1024];
    static const SDL_Rect nowhere;
    SDL_GPUCommandBuffer *commands = check(SDL_AcquireGPUCommandBuffer(gpu), "The graphics card doesn't answer");
    SDL_GPUBuffer *corner = NULL;
    SDL_GPUTexture *seen = small_texture(output_format), *drawn_to[4];
    SDL_GPUTextureSamplerBinding from[8];
    SDL_GPUColorTargetInfo to[4];
    SDL_GPUBufferBinding vertex;
    SDL_GPURenderPass *pass;
    SDL_GPUFence *done;
    int i;

    SDL_zeroa(to);
    for (i = 0; i < job->count; i++) {
        to[i].texture = drawn_to[i] = small_texture(job->code ? job->format : formats[i]);
        to[i].load_op = SDL_GPU_LOADOP_CLEAR;
        to[i].store_op = SDL_GPU_STOREOP_STORE;
    }
    for (i = 0; i < 8; i++) {
        from[i].texture = seen;
        from[i].sampler = sampler;
    }
    SDL_PushGPUVertexUniformData(commands, 0, nothing, sizeof nothing);
    SDL_PushGPUFragmentUniformData(commands, 0, nothing, sizeof nothing);
#if MOBILE
    SDL_PushGPUFragmentUniformData(commands, 1, nothing, sizeof nothing);
#endif
    pass = SDL_BeginGPURenderPass(commands, to, (Uint32)job->count, NULL);
    SDL_BindGPUGraphicsPipeline(pass, *job->to);
    SDL_SetGPUScissor(pass, &nowhere);
    if (!job->code) {
        SDL_zero(vertex);
        vertex.buffer = corner = buffer(sizeof(Vertex) * 3, SDL_GPU_BUFFERUSAGE_VERTEX);
        SDL_BindGPUVertexBuffers(pass, 0, &vertex, 1);
    }
    if (job->samplers)
        SDL_BindGPUFragmentSamplers(pass, 0, from, (Uint32)job->samplers);
    if (job->buffers)
        bind_memory(pass, job->samplers);
    SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
    SDL_EndGPURenderPass(pass);
    done = SDL_SubmitGPUCommandBufferAndAcquireFence(commands);
    if (done) {
        SDL_WaitForGPUFences(gpu, true, &done, 1);
        SDL_ReleaseGPUFence(gpu, done);
    }
    for (i = 0; i < job->count; i++)
        SDL_ReleaseGPUTexture(gpu, drawn_to[i]);
    SDL_ReleaseGPUTexture(gpu, seen);
    if (corner)
        SDL_ReleaseGPUBuffer(gpu, corner);
}

static SDL_GPUGraphicsPipeline *do_job(const Job *job)
{
    const Uint64 from = SDL_GetTicks();
    SDL_GPUGraphicsPipeline *made = job->code ?
        screen_wide(shader(job->code, job->size, 1, job->samplers, job->buffers, job->uniforms), job->format, 0, job->count) :
        make_quads(job->shadow, job->count, job->lean);

    if (MOBILE)                              /* for the log a player sends: which one a phone can't do */
        log_line("%s, %d: %d ms%s%s", job->name, job->count, (int)(SDL_GetTicks() - from), made ? "" : ", failed: ",
                 made ? "" : SDL_GetError());
    return made;
}

static int SDLCALL work(void *data)
{
    int i;

    (void)data;
    while ((i = SDL_AddAtomicInt(&jobs_taken, 1)) < JOBS) {
        *jobs[i].to = check(do_job(&jobs[i]), "The graphics card can't draw this");
        SDL_AddAtomicInt(&jobs_made, 1);
    }
    return 0;
}

#if MOBILE
/* What the game can do without is made while it plays: some phones' drivers take very long over a shader, or never come
 * back from one, or refuse it. What isn't there is left out */
static SDL_AtomicInt later_works;           /* 1: a thread is at it */

static int SDLCALL later(void *what)
{
    const int anew = what != NULL, n = anew ? SDL_arraysize(anew_jobs) : SDL_arraysize(effect_jobs);
    int i;

    SDL_SetCurrentThreadPriority(SDL_THREAD_PRIORITY_LOW);
    for (i = 0; i < n; i++) {
        const Job *job = anew ? &anew_jobs[i] : &effect_jobs[i];
        SDL_SetAtomicPointer((void **)job->to, do_job(job));
    }
    SDL_SetAtomicInt(&later_works, 0);
    return 0;
}

static int there(SDL_GPUGraphicsPipeline **p) { return SDL_GetAtomicPointer((void **)p) != NULL; }

/* Before each picture: they don't change while it is drawn */
static void look(void)
{
    static int asked, asked_anew, saved = 1;
    SDL_Thread *t = NULL;

    have.effects = there(&effects_pipeline);
    have.blur = there(&blur_pipeline);
    have.corners = there(&corners_pipeline) && there(&places_pipeline);
    have.glow = there(&shine_pipeline);
    have.anew = there(&quad_anew[0]) && there(&quad_anew[1]) && there(&quad_anew[2]) && there(&screen_anew[0]) &&
                there(&screen_anew[1]);
    have.kept = have.anew && there(&dots_pipeline) && there(&edges_pipeline) && there(&screen_kept[0]) && there(&screen_kept[1]) &&
                there(&sprites_pipeline) && there(&quad_kept[0]) && there(&quad_kept[1]) && there(&quad_kept[2]) &&
                there(&kept_bare[0]) && there(&kept_bare[1]) && there(&kept_one[0]) && there(&kept_one[1]);
    have.tiles = there(&screen_bare[0]) && there(&screen_bare[1]) && there(&screen_one[0]) && there(&screen_one[1]);
    if (SDL_GetAtomicInt(&later_works))
        return;
    if (!saved) {                           /* not while one is made: some drivers crash */
#if PHONE
        phone_shaders_save(gpu);
#endif
        saved = 1;
    }
    if (!asked || (settings.smooth_textures == 2 && !asked_anew)) {
        SDL_SetAtomicInt(&later_works, 1);
        t = SDL_CreateThread(later, "shaders", asked ? &have : NULL);
        if (asked)
            asked_anew = 1;
        asked = 1;
        saved = 0;
        if (t)
            SDL_DetachThread(t);
        else
            SDL_SetAtomicInt(&later_works, 0);
    }
}
#endif

static int SDLCALL try_all(void *data)
{
    int i;

    (void)data;
    while (SDL_GetAtomicInt(&jobs_made) < JOBS)
        SDL_Delay(5);
    for (i = 0; i < JOBS; i++) {
        while (SDL_GetAtomicInt(&may_show))             /* first the window shows how far it is */
            SDL_Delay(1);
        try_out(&jobs[i]);
        SDL_AddAtomicInt(&jobs_done, 1);
        SDL_SetAtomicInt(&may_show, 1);
    }
    return 0;
}

static void show_loading(float done)
{
    static float shown = -1;
    SDL_GPUCommandBuffer *commands;
    SDL_GPUTexture *screen = NULL;
    Uint32 w = 0, h = 0;

    if (done == shown)
        return;
    commands = check(SDL_AcquireGPUCommandBuffer(gpu), "The graphics card doesn't answer");
    if (SDL_AcquireGPUSwapchainTexture(commands, window, &screen, &w, &h) && screen) {
        shown = done;
        const float size = SDL_min((float)w / 320, (float)h / 240);
        const SDL_Rect r = { (int)((float)w - 320 * size) / 2, (int)((float)h - 240 * size) / 2, (int)(320 * size), (int)(240 * size) };
        send_menu(commands, menu_loading(done));
        to_screen(commands, screen, w, h, menu_texture, r);
    }
    SDL_SubmitGPUCommandBuffer(commands);
}

int render_start(void)
{
#if MOBILE && SDL_VERSION_ATLEAST(3, 4, 0)  /* some lack what SDL asks for by itself, and nothing here needs */
    const SDL_PropertiesID p = SDL_CreateProperties();

    SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_SHADERS_SPIRV_BOOLEAN, true);
    SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_DEBUGMODE_BOOLEAN, false);      /* it is on by itself, and slow */
    SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_FEATURE_CLIP_DISTANCE_BOOLEAN, false);
    SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_FEATURE_DEPTH_CLAMPING_BOOLEAN, false);
    SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_FEATURE_INDIRECT_DRAW_FIRST_INSTANCE_BOOLEAN, false);
    SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_FEATURE_ANISOTROPY_BOOLEAN, false);
#if PHONE
    phone_driver_device();
#endif
    gpu = SDL_CreateGPUDeviceWithProperties(p);
    SDL_DestroyProperties(p);
#if PHONE
    if (gpu) {
        const SDL_PropertiesID is = SDL_GetGPUDeviceProperties(gpu);
        log_line("graphics card %s, driver %s %s", phone_card(SDL_GetStringProperty(is, SDL_PROP_GPU_DEVICE_NAME_STRING, "?")),
                 SDL_GetStringProperty(is, SDL_PROP_GPU_DEVICE_DRIVER_NAME_STRING, "?"),
                 SDL_GetStringProperty(is, SDL_PROP_GPU_DEVICE_DRIVER_INFO_STRING, "?"));
        phone_shaders_load(gpu);
    }
#endif
#else
    gpu = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV, false, NULL);
#endif
    return gpu != NULL;
}

int render_init(SDL_Window *w, int without_x, int without_y)
{
    SDL_GPUSamplerCreateInfo nearest;
    SDL_GPUTransferBufferCreateInfo t;
    SDL_Thread *workers[WORKERS + 1];
    const int count = MOBILE ? 2 :      /* Turnip needs much memory for each */
                      SDL_clamp(SDL_GetNumLogicalCPUCores() - 1, 1, WORKERS);
    const Uint64 began = SDL_GetTicks();
    int i;

    window = w;
    alone_width = without_x;
    alone_height = without_y;
    if (window && !SDL_ClaimWindowForGPUDevice(gpu, window))
        return 0;
    SDL_zero(nearest);
    nearest.address_mode_u = nearest.address_mode_v = nearest.address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    sampler = check(SDL_CreateGPUSampler(gpu, &nearest), "The graphics card can't draw this");
    nearest.min_filter = nearest.mag_filter = SDL_GPU_FILTER_LINEAR;
    between = check(SDL_CreateGPUSampler(gpu, &nearest), "The graphics card can't draw this");
#if MOBILE
    saturn[0] = words(VRAM / 4, 512);
    saturn[1] = words(VRAM / 4, 512);
    saturn[2] = words(FILM_ROOM, 256);
#else
    saturn[0] = buffer(VRAM, SDL_GPU_BUFFERUSAGE_GRAPHICS_STORAGE_READ);
    saturn[1] = buffer(VRAM, SDL_GPU_BUFFERUSAGE_GRAPHICS_STORAGE_READ);
    saturn[2] = buffer(FILM_ROOM * 4, SDL_GPU_BUFFERUSAGE_GRAPHICS_STORAGE_READ);
#endif
    SDL_zero(t);
    t.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
    t.size = VRAM * 2;
    upload = check(SDL_CreateGPUTransferBuffer(gpu, &t), "Not enough video memory");
    t.size = FILM_ROOM * 4;
    rest_upload = check(SDL_CreateGPUTransferBuffer(gpu, &t), "Not enough video memory");
    menu_pipeline = check(screen_wide(SHADER(copy_frag, 1, 1, 0, 0), output_format, 1, 1), "The graphics card can't draw this");
    if (window)
        copy_pipeline = check(screen_wide(SHADER(copy_frag, 1, 1, 0, 0), SDL_GetGPUSwapchainTextureFormat(gpu, window), 0, 1),
                              "The graphics card can't draw this");
    if (window)
        touch_pipeline = check(screen_wide(SHADER(copy_frag, 1, 1, 0, 0), SDL_GetGPUSwapchainTextureFormat(gpu, window), 1, 1),
                               "The graphics card can't draw this");
    SDL_SetAtomicInt(&may_show, 1);
    for (i = 0; i <= count; i++) {
        workers[i] = SDL_CreateThread(i < count ? work : try_all, "shaders", NULL);
        if (!workers[i])
            fail("No thread: %s", SDL_GetError());
    }
    while (SDL_GetAtomicInt(&jobs_done) < JOBS) {
        events();
        SDL_Delay(2);
        if (!SDL_GetAtomicInt(&may_show))
            continue;
        if (window && SDL_GetTicks() - began > 200)         /* later starts are quick: nothing flashes by */
            show_loading((float)(SDL_GetAtomicInt(&jobs_made) + SDL_GetAtomicInt(&jobs_done)) / (2 * JOBS));
        if (SDL_GetAtomicInt(&jobs_made) == JOBS)
            SDL_SetAtomicInt(&may_show, 0);
    }
    for (i = 0; i <= count; i++)
        SDL_WaitThread(workers[i], NULL);
#if PHONE
    phone_shaders_save(gpu);
#endif
    if (window)
        pace_begin(gpu);
    return 1;
}

/* 0: the card can't make one so large */
static int try_picture(SDL_GPUTexture **to, SDL_GPUTextureFormat format, int w, int h)
{
    SDL_GPUTextureCreateInfo info;

    SDL_ReleaseGPUTexture(gpu, *to);
    SDL_zero(info);
    info.type = SDL_GPU_TEXTURETYPE_2D;
    info.format = format;
    info.usage = SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER;
    info.width = (Uint32)SDL_max(w, 1);
    info.height = (Uint32)SDL_max(h, 1);
    info.layer_count_or_depth = info.num_levels = 1;
    *to = SDL_CreateGPUTexture(gpu, &info);
    return *to != NULL;
}

static void picture(SDL_GPUTexture **to, SDL_GPUTextureFormat format, int w, int h)
{
    if (!try_picture(to, format, w, h))
        fail("Not enough video memory: %s", SDL_GetError());
}

/* All that is as large as what is drawn */
enum { PICTURES = 14 + MOBILE };
typedef struct { SDL_GPUTexture *all[PICTURES]; int x, y; } Pictures;
/* Another size: one is made per picture shown, since all at once can take 30 ms. Not on a thread: SDL doesn't expect that */
static Pictures made;
static int made_count;                      /* 0: none is wanted */

static int make_one(Pictures *p, int i)
{
    const int y = SDL_min(p->y, 540), x = p->x * y / p->y;

#if MOBILE
    if (i == 14)                            /* far fewer waits for the memory than with the large one */
        return try_picture(&p->all[i], PLACES, x / 2, y / 2);
#endif
    if (i < 9)
        return try_picture(&p->all[i], i < 4 ? formats[i] : output_format, p->x, p->y);
    if (i == 9)
        return try_picture(&p->all[i], SDL_GPU_TEXTUREFORMAT_R16G16_FLOAT, MOBILE ? x / 2 : x, MOBILE ? y / 2 : y);   /* soft shadows: fewer do */
    return try_picture(&p->all[i], GLOW, x / (i < 12 ? 2 : 8), y / (i < 12 ? 2 : 8));
}

/* The new ones take the old ones' places. What the card still draws with the old ones SDL keeps until then */
static void take(Pictures *p)
{
    SDL_GPUTexture **const to[PICTURES] = { &targets[0], &targets[1], &targets[2], &targets[3], &drawn, &scene, &world, &effects, &blurred,
                                            &corners, &near_glow[0], &near_glow[1], &wide_glow[0], &wide_glow[1],
#if MOBILE
                                            &places,
#endif
    };
    int i;

    for (i = 0; i < PICTURES; i++) {
        SDL_ReleaseGPUTexture(gpu, *to[i]);
        *to[i] = p->all[i];
        p->all[i] = NULL;
    }
    width = p->x;
    height = p->y;
}

/* The settings ask for more than the card can do: the pictures there are stay, and the window's own size is next */
static void too_large(void)
{
    int i;

    if (!drawn || (!settings.resolution && settings.sampling == 1))
        fail("Not enough video memory: %s", SDL_GetError());
    log_line("no pictures of %d x %d: %s", made.x, made.y, SDL_GetError());
    for (i = 0; i < PICTURES; i++) {
        SDL_ReleaseGPUTexture(gpu, made.all[i]);
        made.all[i] = NULL;
    }
    made_count = 0;
    settings.resolution = 0;
    settings.sampling = 1;
}

/* w and h: how large the picture is in the window. It is drawn as large as the settings say */
static void set_size(int w, int h)
{
    static const int lines[] = { 0, 0, 480, 720, 1080, 1440, 2160, 2880, 4320 };
    static int asked_x, asked_y;
    int lowest, times = settings.sampling, x = w, y = h, at_once = !window || !drawn;

    if (w < 1 || h < 1)
        return;
    if (settings.resolution == 1) {         /* the Saturn's own dots */
        x = screen_width + 2 * wide_extra();
        y = screen_height + 2 * tall_extra();
        times = 1;
    } else if (settings.resolution > 1) {
        y = lines[settings.resolution];
        /* what is finer than the monitor smooths the edges already: both together would be 16 dots for one with 4K and 2 x 2 on
         * a monitor of 1080 lines, which few cards can do */
        y = SDL_min(y * times, SDL_max(y, h * times));
        times = 1;
        x = (int)lroundf((float)y * (float)w / (float)h);
    }
    while (times > 1 && (x * times > 16384 || y * times > 16384))
        times--;
    x = SDL_clamp(x * times, 1, 16384);
    y = SDL_clamp(y * times, 1, 16384);
    if (x != asked_x || y != asked_y) {
        if (asked_y)
            pace_size((float)y / (float)asked_y);
        pace_forget();
        at_once = 1;
    }
    asked_x = x;
    asked_y = y;
    /* a phone's dots are small, and its card is slow: fewer lines than it has are better than fewer pictures */
    lowest = MOBILE ? SDL_min(h, 600) : h;
    least = y > lowest ? (float)lowest / (float)y : 1;
    if (pace_stage())                       /* the game loads: nobody sees that it takes a moment */
        at_once = 1;
    if (pace_ease() < 1 && least < 1) {
        const float by = SDL_max(pace_ease(), least);
        x = (int)lroundf((float)x * by);
        y = (int)lroundf((float)y * by);
    }
    if (w != output_width || h != output_height)
        picture(&output, output_format, w, h);
    output_width = w;
    output_height = h;
    if (!made_count) {
        if (x == width && y == height)
            return;
        made.x = x;
        made.y = y;
    } else if (at_once && (x != made.x || y != made.y)) {
        made.x = x;
        made.y = y;
        made_count = 0;
    }
    do
        if (!make_one(&made, made_count++)) {
            too_large();
            return;
        }
    while (at_once && made_count < PICTURES);
    if (made_count == PICTURES) {
        made_count = 0;
        take(&made);
        pace_rest(0);                       /* what the card took until now was for the old ones */
    }
}

float render_least(void) { return least; }

/* ---- the sprites and polygons ---- */

static Vertex *new_vertices(int n, int window_number, int shadow)
{
    Batch *b = batch_count ? &batches[batch_count - 1] : 0;

    if (vertex_count + n > vertex_room) {
        vertex_room = (vertex_count + n) * 2 + 4096;
        vertices = check(realloc(vertices, (size_t)vertex_room * sizeof *vertices), "Not enough memory");
    }
    if (!b || b->window != window_number || b->shadow != shadow) {
        if (batch_count == batch_room) {
            batch_room = batch_room * 2 + 64;
            batches = check(realloc(batches, (size_t)batch_room * sizeof *batches), "Not enough memory");
        }
        b = &batches[batch_count++];
        b->first = (Uint32)vertex_count;
        b->count = 0;
        b->window = window_number;
        b->shadow = shadow;
    }
    b->count += (Uint32)n;
    vertex_count += n;
    return &vertices[vertex_count - n];
}

static double volume(const Quad *q, int a, int b, int c)
{
    return q->x[a] * ((double)q->y[b] * q->w[c] - (double)q->w[b] * q->y[c]) -
           q->y[a] * ((double)q->x[b] * q->w[c] - (double)q->w[b] * q->x[c]) +
           q->w[a] * ((double)q->x[b] * q->y[c] - (double)q->y[b] * q->x[c]);
}

/* How the picture is spread over the quad: as if it were a square seen from somewhere. Where that can't be (three
 * corners, or a twisted one), each half is spread for itself. */
static void spread(const Quad *q, float by[4])
{
    double v[4], low, high;
    int i;

    v[0] = volume(q, 1, 2, 3);
    v[1] = volume(q, 0, 2, 3);
    v[2] = volume(q, 0, 1, 3);
    v[3] = volume(q, 0, 1, 2);
    low = high = v[0];
    for (i = 1; i < 4; i++) {
        low = v[i] < low ? v[i] : low;
        high = v[i] > high ? v[i] : high;
    }
    if (high < 0) {
        const double t = -low;
        low = -high;
        high = t;
    }
    for (i = 0; i < 4; i++)
        by[i] = low > 0 && high < low * 64 ? (float)(high / fabs(v[i])) : 1;
}

/* How many of VDP1's dots a picture has across: a stage's is wider */
static float across(void) { return (float)(screen_width + 2 * wide_extra()); }
static float down(void) { return (float)(screen_height + 2 * tall_extra()); }

/* How strongly the ground mirrors in this stage: its water, or its floor */
static int mirrors(void)
{
    static const char what[7] = { 1, 2, 0, 0, 2, 1, 2 };

    if (stage_number < 0 || stage_number > 6 || !what[stage_number])
        return 0;
    return what[stage_number] == 1 ? settings.water : settings.floors;
}

static int glow_on(void) { return have.glow ? settings.glow : 0; }
static int corners_on(void) { return have.corners ? settings.corners : 0; }

static int has_water(void) { return stage_number == 0 || stage_number == 5; }

static int effects_wanted(void)
{
    if (stage_number < 0 || !have.effects)
        return 0;
    if (settings.motion_blur && have.blur && !motion_cut())
        return 2;
    return glow_on() || corners_on() || settings.explosion_light || mirrors();
}

#define FASTEST 4000.0f                     /* dots in a frame: what is stored has 16 bits */

/* whole: as it is at the end of the game's frame, q: as it is shown */
static void add_quad(const Quad *q, const Quad *whole, int kind)
{
    static const int order[6] = { 0, 1, 2, 0, 2, 3 };
    static const float us[4] = { 0, 1, 1, 0 }, vs[4] = { 0, 0, 1, 1 };
    Vertex four[4], *to;
    float by[4];
    const float aside = (float)wide_extra() * (q->radar ? 1 + panels_out() : 1);
    const float below = (float)tall_extra() * (q->radar ? 1 - panels_out() : 1);
    const Uint32 flags = q->mark ? 16 | 128 : q->shine & SHINES ? 32 : q->shine ? 48 : q->flat || q->radar ? 16 : (q->model ? 64 : 0) | (q->dull ? 128 : 0);
    const float size = q->hud || q->radar ? 1 : 1 / zoomed_out();
    const float middle_x = (float)screen_width / 2 * (1 - size) + aside, middle_y = (float)screen_height / 2 * (1 - size) + below;
    int i, j;

    if (!(q->w[0] > 0) && !(q->w[1] > 0) && !(q->w[2] > 0) && !(q->w[3] > 0))
        return;
    spread(q, by);
    for (i = 0; i < 4; i++) {
        Vertex *v = &four[i];
        const u16 shade = q->mode & 4 ? r16u(0x05C00000u + q->gouraud * 8u + (u32)i * 2) : 0x4210;
        v->place[0] = (q->x[i] * size + middle_x * q->w[i]) * 2 / across() - q->w[i];
        v->place[1] = q->w[i] - (q->y[i] * size + middle_y * q->w[i]) * 2 / down();
        v->place[2] = q->w[i] - q->front;
        v->place[3] = q->w[i];
        v->texture[0] = (q->control & 16 ? 1 - us[i] : us[i]) * by[i];
        v->texture[1] = (q->control & 32 ? 1 - vs[i] : vs[i]) * by[i];
        v->texture[2] = by[i];
        for (j = 0; j < 3; j++)
            v->shade[j] = (float)((shade >> (j * 5) & 31) - 16) / 31;
        v->command[0] = (Uint32)q->picture << 16 | q->size;
        v->command[1] = (Uint32)q->mode << 16 | q->color;
        v->command[2] = (Uint32)kind | flags;
        v->seen[0] = (q->x[i] - (float)screen_width / 2 * q->w[i]) / seen_from();
        v->seen[1] = (q->y[i] - (float)screen_height / 2 * q->w[i]) / seen_from();
        v->seen[2] = q->w[i];
        v->command[3] = 0;
        v->speed[0] = v->speed[1] = 0;
        if (settings.motion_blur && q->w[i] > 1e-3f && q->before_w[i] > 1e-3f && !motion_cut()) {
            const float x = whole->x[i] / SDL_max(whole->w[i], 1e-3f) - q->before_x[i] / q->before_w[i];
            const float y = whole->y[i] / SDL_max(whole->w[i], 1e-3f) - q->before_y[i] / q->before_w[i];
            v->speed[0] = SDL_clamp(size * x, -FASTEST, FASTEST);
            v->speed[1] = SDL_clamp(size * y, -FASTEST, FASTEST);
        }
    }
    to = new_vertices(6, q->window, (q->mode & 7) == 1);
    for (i = 0; i < 6; i++)
        to[i] = four[order[i]];
}

/* A line, as a quad one dot wide */
static void add_line(const Quad *q, int a, int b)
{
    Quad line = *q;
    const float half = q->hud || q->radar ? 0.5f : 0.5f * zoomed_out();
    float x0, y0, x1, y1, dx, dy, length;
    int i;

    if (q->w[a] <= q->front || q->w[b] <= q->front)
        return;
    x0 = q->x[a] / q->w[a] + 0.5f;
    y0 = q->y[a] / q->w[a] + 0.5f;
    x1 = q->x[b] / q->w[b] + 0.5f;
    y1 = q->y[b] / q->w[b] + 0.5f;
    dx = x1 - x0;
    dy = y1 - y0;
    length = sqrtf(dx * dx + dy * dy);
    dx = length > 0 ? dx / length * half : half;
    dy = length > 0 ? dy / length * half : 0;
    line.x[0] = x0 - dx + dy; line.y[0] = y0 - dy - dx;
    line.x[1] = x1 + dx + dy; line.y[1] = y1 + dy - dx;
    line.x[2] = x1 + dx - dy; line.y[2] = y1 + dy + dx;
    line.x[3] = x0 - dx - dy; line.y[3] = y0 - dy + dx;
    line.w[0] = line.w[1] = line.w[2] = line.w[3] = 1;
    line.front = 0;
    line.model = 0;
    for (i = 0; i < 4; i++) {               /* its ends, not the polygon's corners */
        const int end = i == 0 || i == 3 ? a : b;
        line.before_x[i] = q->before_x[end];
        line.before_y[i] = q->before_y[end];
        line.before_w[i] = q->before_w[end];
    }
    add_quad(&line, &line, 4);
}

static void make_vertices(void)
{
    int i;

    vertex_count = batch_count = 0;
    for (i = 0; i < quad_count; i++) {
        Quad half;
        const Quad *q = &quads[i];
        const int kind = q->control & 15;
        if (part < 1 && q->thing >= 0) {
            int j;
            half = *q;
            for (j = 0; j < 4; j++) {
                half.x[j] = q->before_x[j] + (q->x[j] - q->before_x[j]) * part;
                half.y[j] = q->before_y[j] + (q->y[j] - q->before_y[j]) * part;
                half.w[j] = q->before_w[j] + (q->w[j] - q->before_w[j]) * part;
            }
            q = &half;
        }
        if (kind == 5 || kind == 7) {
            add_line(q, 0, 1);
            add_line(q, 1, 2);
            add_line(q, 2, 3);
            add_line(q, 3, 0);
        } else if (kind == 6)
            add_line(q, 0, 1);
        else if (kind < 5)
            add_quad(q, &quads[i], kind);
    }
}

/* ---- the frame ---- */

/* The colors as 8 bits each, however the game keeps them; then the registers */
static void fill_rest(Uint32 *to)
{
    const int mode = r16u(REGISTERS + 0x0E) >> 12 & 3;
    u32 i;

    for (i = 0; i < 2048; i++) {
        u32 c;
        if (mode >= 2) {
            c = r32u(COLORS + (i & 1023) * 4);
            to[i] = (c & 0xFFFFFF) | c >> 31 << 24;
        } else {
            c = r16u(COLORS + (mode ? i : i & 1023) * 2);
            to[i] = (c & 31) * 255 / 31 | (c >> 5 & 31) * 255 / 31 << 8 | (c >> 10 & 31) * 255 / 31 << 16 | c >> 15 << 24;
        }
    }
    for (i = 0; i < 0x90; i++)
        to[2048 + i] = r16u(REGISTERS + i * 2);
}

static void send(SDL_GPUCopyPass *pass, SDL_GPUTransferBuffer *from, Uint32 offset, SDL_GPUBuffer *to, Uint32 size)
{
    SDL_GPUTransferBufferLocation a = { from, offset };
    SDL_GPUBufferRegion b = { to, 0, size };

    SDL_UploadToGPUBuffer(pass, &a, &b, true);
}

#if MOBILE
/* ---- "Drawn" for VDP1's pictures: each one's edges are worked out once for a frame of the game ---- */

enum { SHEET_WIDE = 2048, SHEET_HIGH = 1024, STICKERS = 1024 };
typedef struct { Uint32 command[2], at; } Sticker;      /* at: where it is on the sheet, and the highest bit; 0: there was no room */
static Sticker stickers[STICKERS];
static int sticker_count, stickers_old = 1;
static int keeps_sprites;

static int SDLCALL higher(const void *a, const void *b)
{
    const Sticker *s = a, *t = b;
    const int x = (int)(s->command[0] & 255), y = (int)(t->command[0] & 255);

    if (x != y)
        return y - x;
    return s->command[0] != t->command[0] ? (s->command[0] < t->command[0] ? -1 : 1) : (s->command[1] > t->command[1]) - (s->command[1] < t->command[1]);
}

/* Which pictures are there, where does each one go? Writes that to the vertices */
static void find_stickers(void)
{
    enum { SLOTS_ = STICKERS * 4 };
    static Sint16 slots[SLOTS_];            /* 1 more than the number of a sticker */
    static Sint16 of[STICKERS];
    static Sticker now[STICKERS], sorted[STICKERS];
    static Sint16 *whose;
    static int room;
    int i, k, n = 0, x = 0, y = 0, high = 0;

    keeps_sprites = have.kept && settings.smooth_textures == 2;
    if (!keeps_sprites) {
        stickers_old = 1;
        return;
    }
    if (room < vertex_count) {
        room = vertex_count * 2;
        whose = check(realloc(whose, (size_t)room * sizeof *whose), "Not enough memory");
    }
    SDL_zeroa(slots);
    for (i = 0; i < vertex_count; i += 6) {             /* six for a quad */
        const Uint32 *c = vertices[i].command, how = c[1] & 0x00F8FFFFu;
        Uint32 slot = (c[0] * 2654435761u ^ how * 2246822519u) >> 20;
        whose[i] = 0;
        if ((c[2] & 15) > 3 || (c[1] >> 16 & 7) == 1 || !(c[0] >> 8 & 63) || !(c[0] & 255))
            continue;
        while ((k = slots[slot % SLOTS_]) && (now[k - 1].command[0] != c[0] || now[k - 1].command[1] != how))
            slot++;
        if (!k && n < STICKERS) {
            now[n].command[0] = c[0];
            now[n].command[1] = how;
            now[n].at = (Uint32)n;
            slots[slot % SLOTS_] = (Sint16)(k = ++n);
        }
        whose[i] = (Sint16)k;
    }
    SDL_memcpy(sorted, now, (size_t)n * sizeof *now);
    SDL_qsort(sorted, (size_t)n, sizeof *sorted, higher);
    for (i = 0; i < n; i++) {
        const int w = (int)(sorted[i].command[0] >> 8 & 63) * 8 + 4, h = (int)(sorted[i].command[0] & 255) + 4;
        of[sorted[i].at] = (Sint16)i;
        if (x + w > SHEET_WIDE) {
            x = 0;
            y += high;
            high = 0;
        }
        high = SDL_max(high, h);
        sorted[i].at = y + h > SHEET_HIGH ? 0 : 1u << 31 | (Uint32)y << 16 | (Uint32)x;
        x += w;
    }
    for (i = 0; i < vertex_count; i++) {
        const int w = whose[i - i % 6];
        vertices[i].command[3] = w ? sorted[of[w - 1]].at : 0;
    }
    if (n != sticker_count || SDL_memcmp(sorted, stickers, (size_t)n * sizeof *sorted)) {
        SDL_memcpy(stickers, sorted, (size_t)n * sizeof *sorted);
        sticker_count = n;
        stickers_old = 1;
    }
}

static void draw_stickers(SDL_GPUCommandBuffer *commands)
{
    static const Sint32 all[4] = { 0, 0, SHEET_WIDE - 1, SHEET_HIGH - 1 };
    SDL_GPUTextureSamplerBinding from = { NULL, sampler };
    SDL_GPUColorTargetInfo t[2];
    SDL_GPURenderPass *pass;
    int step, i;

    for (i = 0; i < 3 && !sprites[i]; i++)
        picture(&sprites[i], i == 2 ? EDGES : output_format, SHEET_WIDE, SHEET_HIGH);
    from.texture = sprites[0];
    for (step = 0; step < 2; step++) {
        SDL_zeroa(t);
        for (i = 0; i < 2; i++) {
            t[i].texture = sprites[step ? 2 : i];
            t[i].load_op = SDL_GPU_LOADOP_DONT_CARE;
            t[i].store_op = SDL_GPU_STOREOP_STORE;
        }
        pass = SDL_BeginGPURenderPass(commands, t, step ? 1 : 2, NULL);
        SDL_BindGPUGraphicsPipeline(pass, step ? edges_pipeline : sprites_pipeline);
        if (step) {
            SDL_BindGPUFragmentSamplers(pass, 0, &from, 1);
            SDL_PushGPUFragmentUniformData(commands, 0, all, sizeof all);
        } else
            bind_memory(pass, 0);
        for (i = 0; i < sticker_count; i++) {
            const Sticker *s = &stickers[i];
            const struct { Sint32 where[4]; Uint32 what[4]; } piece = {
                { (Sint32)(s->at & 0xFFFF), (Sint32)(s->at >> 16 & 0x7FFF), 0, 0 }, { s->command[0], s->command[1], 0, 0 } };
            const int w = (int)(s->command[0] >> 8 & 63) * 8, h = (int)(s->command[0] & 255), around = step ? 2 : 0;
            const SDL_Rect r = { piece.where[0] + around, piece.where[1] + around, w + 4 - 2 * around, h + 4 - 2 * around };
            if (!s->at)
                continue;
            if (!step)
                SDL_PushGPUFragmentUniformData(commands, 0, &piece, sizeof piece);
            SDL_SetGPUScissor(pass, &r);
            SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
        }
        SDL_EndGPURenderPass(pass);
    }
    stickers_old = 0;
}
#endif

static void send_all(SDL_GPUCommandBuffer *commands)
{
    SDL_GPUTransferBuffer *more = NULL;
    SDL_GPUCopyPass *pass;
    const Uint32 size = (Uint32)vertex_count * sizeof(Vertex);
    static Uint32 rest[REST];
    const u32 *film;
    Uint32 rest_sent = 0;
    int w = 0, h = 0, changed = 0;

#if MOBILE
    panels_old |= fresh;
    tiles_old |= fresh;
    stickers_old |= fresh;
    find_stickers();
#endif
    if (fresh) {
        Uint8 *p = check(SDL_MapGPUTransferBuffer(gpu, upload, true), "Video memory can't be written");
        memcpy(p, at(0x05C00000u), VRAM);
        memcpy(p + VRAM, at(0x05E00000u), VRAM);
        fill_rest(rest);
        SDL_UnmapGPUTransferBuffer(gpu, upload);
    }
    film = movie_picture(&w, &h, &changed);
    if (fresh || changed) {
        Uint32 *p = check(SDL_MapGPUTransferBuffer(gpu, rest_upload, true), "Video memory can't be written");
        memcpy(p, rest, sizeof rest);
        p[FILM - 1] = film ? (Uint32)(w << 16 | h) : 0;
        p[FILM - 2] = (Uint32)settings.smooth_films;
        if (film)
            memcpy(p + FILM, film, (size_t)(w * h) * 4);
        SDL_UnmapGPUTransferBuffer(gpu, rest_upload);
        rest_sent = film ? FILM_ROOM : FILM;
    }
    if (vertex_count) {
        SDL_GPUTransferBufferCreateInfo t;
        SDL_zero(t);
        t.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
        t.size = size;
        more = check(SDL_CreateGPUTransferBuffer(gpu, &t), "Not enough video memory");
        memcpy(check(SDL_MapGPUTransferBuffer(gpu, more, false), "Video memory can't be written"), vertices, size);
        SDL_UnmapGPUTransferBuffer(gpu, more);
        if (vertex_count > buffer_room) {
            SDL_ReleaseGPUBuffer(gpu, vertex_buffer);
            buffer_room = vertex_count * 2;
            vertex_buffer = buffer((Uint32)buffer_room * sizeof(Vertex), SDL_GPU_BUFFERUSAGE_VERTEX);
        }
    }
#if MOBILE
    SDL_PushGPUFragmentUniformData(commands, 1, rest + 2048, 0x90 * 4);
#endif
    pass = SDL_BeginGPUCopyPass(commands);
    if (fresh) {
#if MOBILE
        send_words(pass, upload, 0, saturn[0], VRAM / 4, 512);
        send_words(pass, upload, VRAM, saturn[1], VRAM / 4, 512);
    }
    if (rest_sent)
        send_words(pass, rest_upload, 0, saturn[2], rest_sent, 256);
#else
        send(pass, upload, 0, saturn[0], VRAM);
        send(pass, upload, VRAM, saturn[1], VRAM);
    }
    if (rest_sent)
        send(pass, rest_upload, 0, saturn[2], rest_sent * 4);
#endif
    if (more)
        send(pass, more, 0, vertex_buffer, size);
    SDL_EndGPUCopyPass(pass);
    SDL_ReleaseGPUTransferBuffer(gpu, more);
}

static SDL_Rect scissor_of(const Window *w)
{
    SDL_Rect r;
    const int wide = width, high = height;
    const float x = (float)wide / across(), y = (float)high / down(), aside = (float)wide_extra(), above = (float)tall_extra();
    const int all = w->left <= 0 && w->right >= screen_width - 1;           /* then the sides belong to it too */
    const float left = all ? 0 : (float)w->left + aside, right = all ? across() : (float)(w->right + 1) + aside;
    const int full = w->top <= 0 && w->bottom >= screen_height - 1;
    const float top = full ? 0 : (float)w->top + above, bottom = full ? down() : (float)(w->bottom + 1) + above;

    r.x = SDL_clamp((int)lroundf(left * x), 0, wide);
    r.y = SDL_clamp((int)lroundf(top * y), 0, high);
    r.w = SDL_clamp((int)lroundf(right * x), r.x, wide) - r.x;
    r.h = SDL_clamp((int)lroundf(bottom * y), r.y, high) - r.y;
    return r;
}

/* How many dots VDP2 shows */
static void vdp2_size(float *w, float *h)
{
    static const int across[4] = { 320, 352, 640, 704 }, down[4] = { 224, 240, 256, 256 };
    const int tvmd = r16u(REGISTERS);

    *w = (float)across[tvmd & 3];
    *h = (float)(down[tvmd >> 4 & 3] * ((tvmd >> 6 & 3) == 3 ? 2 : 1));
}

static float sky_off[3];                    /* 1: there is a picture of the sky; how far it is from whole dots */

#if MOBILE
static int anew(void) { return have.anew && settings.smooth_textures == 2; }
static SDL_GPUGraphicsPipeline *quads_with(int more) { return anew() ? quad_anew[more] : quad_pipeline[more]; }
static SDL_GPUGraphicsPipeline *screen_with(int more) { return anew() ? screen_anew[more] : screen_pipeline[more]; }
#else
static SDL_GPUGraphicsPipeline *quads_with(int more) { return quad_pipeline[more]; }
static SDL_GPUGraphicsPipeline *screen_with(int more) { return screen_pipeline[more]; }
#endif

typedef struct {                            /* what vdp2.frag knows */
    float size[4];
    Uint32 options[4];
    float sides[4], world[4];
    Turning turning[2];
#if MOBILE
    Sint32 room[2][4], region[4];
#endif
} View;

#if MOBILE
/* ---- "Drawn" in a stage, for phones: edges are found once per dot of the layers, not per dot of the screen ---- */

enum { AROUND = 1024, SKY_HIGH = 512 };     /* as in vdp2.frag */

/* Is all of it as this expects? In the stages it is: nothing is made larger or line by line but the ground. In the menus there is none */
static int can_keep(const View *v)
{
    const int which = r16u(REGISTERS + 0xB0) & 3;
    float wide, high;
    int i;

    vdp2_size(&wide, &high);                /* 320 x 224; the title is 640 x 448 */
    if (!have.kept || settings.smooth_textures != 2 || wide > 640 || high > 448 || (stage_number >= 0 && wide > 320) ||
        (r16u(REGISTERS + 0x22) & 31) || r16u(REGISTERS + 0x9A))
        return 0;
    if ((r16u(REGISTERS + 0x20) >> 4 & 1) &&
        (stage_number < 0 || !settings.calm_ground || which == 3 ||
         (which != 1 && v->turning[0].at[26] == 0 && (r16u(REGISTERS + 0xB4) & 13) != 1) ||
         (which != 0 && r16u(REGISTERS + 0xB4) >> 8 & 1)))
        return 0;
    for (i = 0; i < 4; i++) {               /* how large a step is, across and down: whole ones */
        const u32 step = REGISTERS + 0x78 + (u32)(i >> 1) * 16 + (u32)(i & 1) * 4;
        if ((r16u(REGISTERS + 0x20) >> (i >> 1) & 1) && ((r16u(step) & 7) != 1 || r16u(step + 2) >> 8))
            return 0;
    }
    return 1;
}

/* Where a place of the screen is on the ground (0) or the sky (1); 0: nowhere */
static int turned(const Turning *t, int number, double x, double y, double to[2])
{
    const float *a = t->at;
    int i;

    if (!number && a[26] == 0)              /* by the game's table: where it cuts, and without smooth motion */
        return ground_by_table(t, x, y, to) > 0;
    if (!number) {
        const double below = a[6] * x + a[7] * y + a[8];
        to[0] = (a[0] * x + a[1] * y + a[2]) / below;
        to[1] = (a[3] * x + a[4] * y + a[5]) / below;
        return below > 1e-6;
    }
    for (i = 0; i < 2; i++) {
        const float *m = a + 7 + i * 3;
        to[i] = a[21 + i] * (m[0] * (a[0] + a[3] * y + a[5] * x - a[13]) + m[1] * (a[1] + a[4] * y + a[6] * x - a[14]) + m[2] * (a[2] - a[15])) +
                m[0] * (a[13] - a[16]) + m[1] * (a[14] - a[17]) + m[2] * (a[15] - a[18]) + a[16 + i] + a[19 + i];
    }
    return 1;
}

/* Which of its dots are seen, and not so far away that one of the screen has several: from and to */
static void find_room(const View *v, int number, int alone, Sint32 room[4])
{
    enum { X = 32, Y = 24 };
    const double cell_x = v->size[0] / X, cell_y = v->size[1] / Y, zoom = v->world[0];
    const double one_x = v->size[0] / width * zoom, one_y = v->size[1] / height * zoom;
    static double at[Y + 1][X + 1][2];
    static char near[Y + 1][X + 1], far[Y + 1][X + 1];
    double low[2] = { 1e9, 1e9 }, high[2] = { -1e9, -1e9 };
    int x, y, i, k, cut_off = 0;

    for (y = 0; y <= Y; y++)
        for (x = 0; x <= X; x++) {
            const double sx = v->world[1] + (x * cell_x - v->sides[0] - v->world[1]) * zoom, sy = v->world[2] + (y * cell_y - v->sides[2] - v->world[2]) * zoom;
            double right[2], down_[2], most, unused[2];
            const int there = turned(&v->turning[number], number, sx, sy, at[y][x]) &&
                              turned(&v->turning[number], number, sx + one_x, sy, right) && turned(&v->turning[number], number, sx, sy + one_y, down_);
            most = there ? SDL_max(hypot(right[0] - at[y][x][0], right[1] - at[y][x][1]), hypot(down_[0] - at[y][x][0], down_[1] - at[y][x][1])) : 1e9;
            near[y][x] = most <= 1 && (!number || alone || !turned(&v->turning[0], 0, sx, sy, unused));
            far[y][x] = most > 2;
        }
    for (y = 0; y < Y; y++)
        for (x = 0; x < X; x++) {
            if (!near[y][x] && !near[y][x + 1] && !near[y + 1][x] && !near[y + 1][x + 1])
                continue;
            for (i = 0; i < 4; i++)
                if (far[y + (i >> 1)][x + (i & 1)])
                    cut_off = 1;            /* somewhere on the way it gets too far away */
                else
                    for (k = 0; k < 2; k++) {
                        low[k] = SDL_min(low[k], at[y + (i >> 1)][x + (i & 1)][k]);
                        high[k] = SDL_max(high[k], at[y + (i >> 1)][x + (i & 1)][k]);
                    }
        }
    SDL_memset(room, 0, 4 * sizeof *room);
    if (low[0] > high[0])
        return;
    for (k = 0; k < 2; k++) {
        const double more = cut_off ? SDL_max((double)width / X, (double)height / Y) + 1 : 1, middle = (low[k] + high[k]) / 2;
        const double most = (number && k ? SKY_HIGH : AROUND) / 2 - 8;
        room[k] = (Sint32)floor(SDL_max(low[k] - more, middle - most));
        room[2 + k] = (Sint32)ceil(SDL_min(high[k] + more, middle + most));
    }
}

/* Both steps for a part of a layer: how much of it, and more dots around it for the edges */
typedef struct { Sint32 region[4], part[4]; SDL_Rect r; } Piece;

static void draw_pieces(SDL_GPUCommandBuffer *commands, View *v, SDL_GPUTexture *const to[3], const Piece *pieces, int count)
{
    SDL_GPUTextureSamplerBinding from[2];
    SDL_GPUColorTargetInfo t[2];
    SDL_GPURenderPass *pass;
    int step, i;

    for (step = 0; step < 2; step++) {
        SDL_zeroa(t);
        for (i = 0; i < 2; i++) {
            t[i].texture = to[step ? 2 : i];
            t[i].load_op = SDL_GPU_LOADOP_DONT_CARE;
            t[i].store_op = SDL_GPU_STOREOP_STORE;
            from[i].texture = step ? to[0] : targets[i];
            from[i].sampler = sampler;
        }
        pass = SDL_BeginGPURenderPass(commands, t, step ? 1 : 2, NULL);
        SDL_BindGPUGraphicsPipeline(pass, step ? edges_pipeline : dots_pipeline);
        SDL_BindGPUFragmentSamplers(pass, 0, from, step ? 1 : 2);
        if (!step)
            bind_memory(pass, 2);
        for (i = 0; i < count; i++) {
            SDL_Rect r = pieces[i].r;
            if (step) {
                SDL_PushGPUFragmentUniformData(commands, 0, pieces[i].part, sizeof pieces[i].part);
            } else {
                SDL_memcpy(v->region, pieces[i].region, sizeof v->region);
                SDL_PushGPUFragmentUniformData(commands, 0, v, sizeof *v);
            }
            if (step && pieces[i].region[0] < 4) {      /* around a panel is another one */
                r.x += 2;
                r.y += 2;
                r.w -= 4;
                r.h -= 4;
            }
            SDL_SetGPUScissor(pass, &r);
            SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
        }
        SDL_EndGPURenderPass(pass);
    }
}

static void layers_dots(SDL_GPUCommandBuffer *commands, View *v)
{
    const int which = r16u(REGISTERS + 0xB0) & 3, on = r16u(REGISTERS + 0x20);
    static int layout_before = -1;
    float wide, high;
    Piece pieces[8];
    int i, n = 0, x, y, layout, place_x, place_y, beside;

    vdp2_size(&wide, &high);
    layout = wide > 320 || high > 240;
    place_x = layout ? 656 : 341;
    place_y = layout ? 464 : 256;
    beside = layout ? 2 : 3;
    if (layout != layout_before) {
        layout_before = layout;
        for (i = 0; i < 3; i++) {
            picture(&panels[i], i == 2 ? EDGES : output_format, beside * place_x, 2 * place_y);
            if (!grounds[i])
                picture(&grounds[i], i == 2 ? EDGES : output_format, AROUND, AROUND + SKY_HIGH);
        }
        panels_old = 1;
    }
    for (i = 0; i < 4 && panels_old; i++)
        if (on >> i & 1) {
            const Sint32 left = i % beside * place_x, top = i / beside * place_y;
            pieces[n++] = (Piece){ { i, left, top }, { left, top, 1023, 1023 }, { left, top, (int)wide + 8, (int)high + 8 } };
        }
    if (n)
        draw_pieces(commands, v, panels, pieces, n);
    panels_old = 0;
    n = 0;
    for (i = 0; i < 2 && on >> 4 & 1; i++) {
        const Sint32 top = i ? AROUND : 0, high = i ? SKY_HIGH : AROUND;
        SDL_zeroa(v->room[i]);
        if (which == !i)
            continue;
        find_room(v, i, which == 1, v->room[i]);
        for (y = v->room[i][1] - 2; y < v->room[i][3] + 2; y = (y | (high - 1)) + 1)        /* it goes around: up to four pieces */
            for (x = v->room[i][0] - 2; x < v->room[i][2] + 2 && v->room[i][0] < v->room[i][2]; x = (x | (AROUND - 1)) + 1) {
                Piece *p = &pieces[n++];
                *p = (Piece){ { 4 + i, 0, top }, { 0, top, AROUND - 1, high - 1 }, { x & (AROUND - 1), top + (y & (high - 1)), 0, 0 } };
                p->r.w = SDL_min((x | (AROUND - 1)) + 1, v->room[i][2] + 2) - x;
                p->r.h = SDL_min((y | (high - 1)) + 1, v->room[i][3] + 2) - y;
            }
    }
    if (n)
        draw_pieces(commands, v, grounds, pieces, n);
    v->region[0] = place_x;
    v->region[1] = place_y;
    v->region[2] = beside;
}

/* ---- Where a stage's picture has no panels ----
 * Most of it is only the ground, the sky and VDP1's picture. A shorter shader draws that; the whole one the tiles with a dot of a
 * scroll screen in them. The picture is the same. */

enum { TILE = 16, TILES_X = 512, TILES_Y = 288, MOST_RECTS = 512 };       /* dots of the picture; up to 8K */
static Uint8 panel_tiles[TILES_Y][TILES_X];

/* As panel_place() in vdp2.frag, for the middle of a dot */
static int panel_place(int n, const View *v, float *x, float *y)
{
    const float out_by = v->sides[0] * v->sides[1];
    float left = n == 0 && *y < 40 ? 0 : *y < 176 ? 88 : 100, right = *y < 192 ? 248 : 232;

    if (v->sides[2] > 0) {
        const float move = v->sides[2] * v->sides[1];
        if (*y + move < 112)
            *y += move;
        else if (*y - move >= 112)
            *y -= move;
        else
            return 0;
        return *y >= 0 && *y < 224;
    }
    if (v->sides[0] == 0)
        return 1;
    if (n == 0 && *y >= 88 && *y < 112) {
        left = 0;
        right = 1000;
    }
    if (left > 0 && *x + out_by < left)
        *x += out_by;
    else if (*x - out_by >= right)
        *x -= out_by;
    else if (*x < left || *x >= right)
        return 0;
    return *x >= 0 && *x < 320;
}

/* Has a cell of a scroll screen no dot at all? As cells() in vdp2.frag */
static int cell_empty(int n, u32 x, u32 y)
{
    const u32 character = n < 2 ? r16u(REGISTERS + 0x28) >> (n * 8) & 255u : r16u(REGISTERS + 0x2A) >> ((n - 2) * 4) & 15u;
    const u32 format = n < 2 ? character >> 4 & (n ? 3u : 7u) : character >> 1 & 1u, two = character & 1;
    const u32 pattern = r16u(REGISTERS + 0x30 + (u32)n * 2), size = r16u(REGISTERS + 0x3A) >> (n * 2) & 3u;
    const u32 pages_x = 1 + (size & 1), pages_y = 1 + (size >> 1), shift = two ? 4 : 3, side = two ? 32 : 64, bytes = pattern & 0x8000 ? 2 : 4;
    const u32 cell_bytes = format == 0 ? 32 : format == 1 ? 64 : format < 4 ? 128 : 256;
    u32 which, map, base, e, name, i;
    int flip_x, flip_y;

    x &= pages_x * 1024 - 1;
    y &= pages_y * 1024 - 1;
    which = y / (pages_y * 512) * 2 + x / (pages_x * 512);
    x &= pages_x * 512 - 1;
    y &= pages_y * 512 - 1;
    map = r16u(REGISTERS + 0x40 + (u32)n * 4 + (which & ~1u)) >> ((which & 1) * 8) & 63u;
    map |= (r16u(REGISTERS + 0x3C) >> (n * 4) & 7u) << 6;
    base = ((map & ~(pages_x * pages_y - 1)) + y / 512 * pages_x + x / 512) * side * side * bytes;
    x &= 511;
    y &= 511;
    base += ((y >> shift) * side + (x >> shift)) * bytes;
    e = r16u(0x05E00000u + (base & (VRAM - 1)));
    if (bytes == 2) {
        const u32 extra = pattern & 31;
        flip_x = !(pattern & 0x4000) && (e & 0x400);
        flip_y = !(pattern & 0x4000) && (e & 0x800);
        if (!(pattern & 0x4000))
            name = two ? (e & 0x3FF) << 2 | (extra & 3) | (extra >> 2 & 7) << 12 : (e & 0x3FF) | extra << 10;
        else
            name = two ? (e & 0xFFF) << 2 | (extra & 3) | (extra >> 4 & 1) << 14 : (e & 0xFFF) | (extra >> 2 & 7) << 12;
    } else {
        name = r16u(0x05E00000u + ((base + 2) & (VRAM - 1))) & 0x7FFF;
        flip_x = (e & 0x4000) != 0;
        flip_y = (e & 0x8000) != 0;
    }
    base = name * 32;
    if (two)
        base += (((y >> 3 & 1) ^ (u32)!!flip_y) * 2 + ((x >> 3 & 1) ^ (u32)!!flip_x)) * cell_bytes;
    for (i = 0; i < cell_bytes; i += 4)
        if (r32u(0x05E00000u + ((base + i) & (VRAM - 1))))
            return 0;
    return 1;
}

/* Marks the tiles with panels, a bit for each scroll screen; 0: this picture isn't as it expects, the whole shader is needed everywhere */
static int panels_where(const View *v, int kept)
{
    const int on = r16u(REGISTERS + 0x20), which = r16u(REGISTERS + 0xB0) & 3;
    const float dot_x = (float)width / v->size[0], dot_y = (float)height / v->size[1];
    const float move_x = v->sides[0] * v->sides[1], move_y = v->sides[2] * v->sides[1];
    int n, x, y, i, k, s;

    if (stage_number < 0 || (settings.smooth_textures == 2 && !kept) || v->size[0] - 2 * v->sides[0] != 320 || v->size[1] - 2 * v->sides[2] != 224 ||
        width > TILES_X * TILE || height > TILES_Y * TILE || (r16u(REGISTERS + 0x22) & 31) || r16u(REGISTERS + 0x9A) || !(on & 16) || which == 3 ||
        (which != 0 && (r16u(REGISTERS + 0xB4) >> 8 & 1)))
        return 0;
    SDL_zeroa(panel_tiles);
    for (n = 0; n < 4; n++) {
        const u32 a = REGISTERS + (n < 2 ? 0x70 + (u32)n * 16 : 0x90 + (u32)(n - 2) * 4);
        int from_x, from_y;
        if (!(on >> n & 1) || !(r16u(REGISTERS + 0xF8 + ((u32)n & 2)) >> ((n & 1) * 8) & 7))
            continue;
        if (on >> (8 + n) & 1)              /* no dot of it is seen through */
            return 0;
        if (n < 2 && ((r16u(REGISTERS + 0x28) >> (n * 8) & 2) || (r16u(a + 8) & 7) != 1 || r16u(a + 10) >> 8 || (r16u(a + 12) & 7) != 1 || r16u(a + 14) >> 8))
            return 0;                       /* a bitmap, or not in its own size */
        from_x = r16u(a) & 0x7FF;
        from_y = r16u(a + (n < 2 ? 4 : 2)) & 0x7FF;
        for (y = from_y & ~7; y <= from_y + 224; y += 8)
            for (x = from_x & ~7; x <= from_x + 320; x += 8) {
                if (cell_empty(n, (u32)x, (u32)y))
                    continue;
                for (s = -1; s <= 1; s++) {         /* where can it be on the screen? */
                    float low_x = 1e9f, low_y = 1e9f, high_x = -1e9f, high_y = -1e9f;
                    int x0, x1, y0, y1;
                    for (i = -1; i <= 8; i++)
                        for (k = -1; k <= 8; k++) {
                            const float at_x = (float)(x + i - from_x) + 0.5f - (float)s * move_x;
                            const float at_y = (float)(y + k - from_y) + 0.5f - (float)s * move_y;
                            float to_x = at_x, to_y = at_y;
                            if (!panel_place(n, v, &to_x, &to_y) || fabsf(to_x - at_x - (float)s * move_x) > 0.01f || fabsf(to_y - at_y - (float)s * move_y) > 0.01f)
                                continue;
                            low_x = SDL_min(low_x, at_x);
                            low_y = SDL_min(low_y, at_y);
                            high_x = SDL_max(high_x, at_x);
                            high_y = SDL_max(high_y, at_y);
                        }
                    if (low_x > high_x)
                        continue;
                    x0 = SDL_clamp((int)((low_x + v->sides[0] - 1.5f) * dot_x) - 1, 0, width - 1) / TILE;
                    y0 = SDL_clamp((int)((low_y + v->sides[2] - 1.5f) * dot_y) - 1, 0, height - 1) / TILE;
                    x1 = SDL_clamp((int)((high_x + v->sides[0] + 1.5f) * dot_x) + 1, 0, width - 1) / TILE;
                    y1 = SDL_clamp((int)((high_y + v->sides[2] + 1.5f) * dot_y) + 1, 0, height - 1) / TILE;
                    for (; y0 <= y1; y0++)
                        for (i = x0; i <= x1; i++)
                            panel_tiles[y0][i] |= (Uint8)(1 << n);
                    if (move_x == 0 && move_y == 0)
                        break;
                }
            }
    }
    return 1;
}

/* The tiles with nothing (0), with only one scroll screen (1 to 4) or with more (5), as few rectangles */
static int panel_rects(int with, SDL_Rect *to)
{
    const int across_ = (width + TILE - 1) / TILE, down_ = (height + TILE - 1) / TILE;
    static const Uint8 kinds[16] = { 0, 1, 2, 5, 3, 5, 5, 5, 4, 5, 5, 5, 5, 5, 5, 5 };
    static Uint8 left[TILES_Y][TILES_X];
    int x, y, x1, y1, count = 0;

    for (y = 0; y < down_; y++)
        for (x = 0; x < across_; x++)
            left[y][x] = kinds[panel_tiles[y][x]] == with;
    for (y = 0; y < down_; y++)
        for (x = 0; x < across_; x = x1) {
            x1 = x + 1;
            if (!left[y][x])
                continue;
            while (x1 < across_ && left[y][x1])
                x1++;
            for (y1 = y + 1; y1 < down_ && !SDL_memcmp(&left[y1][x], &left[y][x], (size_t)(x1 - x)); y1++)
                SDL_memset(&left[y1][x], 0, (size_t)(x1 - x));
            if (count == MOST_RECTS)
                return -1;
            to[count++] = (SDL_Rect){ x * TILE, y * TILE, SDL_min(x1 * TILE, width) - x * TILE, SDL_min(y1 * TILE, height) - y * TILE };
        }
    return count;
}

/* The picture tile by tile, each kind with the shortest shader that can draw it; 0: nothing is drawn yet, the whole one has to */
static int draw_tiles(SDL_GPUCommandBuffer *commands, SDL_GPURenderPass *pass, const View *v, int more, int kept)
{
    static SDL_Rect rects[6][MOST_RECTS];
    static int counts[6], good;
    static struct { float size[2], sides[3]; int wide, high, kept, textures, stage; } was;      /* what they were looked up for */
    View one = *v;
    int with, i;

    /* The pictures between two frames of the game have the same panels */
    if (tiles_old || was.size[0] != v->size[0] || was.size[1] != v->size[1] || was.sides[0] != v->sides[0] || was.sides[1] != v->sides[1] ||
        was.sides[2] != v->sides[2] || was.wide != width || was.high != height || was.kept != kept ||
        was.textures != settings.smooth_textures || was.stage != stage_number) {
        SDL_memcpy(was.size, v->size, sizeof was.size);
        SDL_memcpy(was.sides, v->sides, sizeof was.sides);
        was.wide = width, was.high = height, was.kept = kept, was.textures = settings.smooth_textures, was.stage = stage_number;
        tiles_old = 0;
        good = panels_where(v, kept);
        for (with = 0; good && with < 6; with++)
            good = (counts[with] = panel_rects(with, rects[with])) >= 0;
    }
    if (!good)
        return 0;
    for (with = 5; with >= 0; with--) {     /* the whole one is bound already */
        if (with < 5 && counts[with]) {
            SDL_BindGPUGraphicsPipeline(pass, kept ? (with ? kept_one[more] : kept_bare[more]) : with ? screen_one[more] : screen_bare[more]);
            one.options[0] = (Uint32)SDL_max(with - 1, 0);
            SDL_PushGPUFragmentUniformData(commands, 0, &one, sizeof one);
        }
        for (i = 0; i < counts[with]; i++) {
            SDL_SetGPUScissor(pass, &rects[with][i]);
            SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
        }
    }
    return 1;
}
#endif

static void draw_all(SDL_GPUCommandBuffer *commands)
{
    View frame;
    int kept = 0;
    const int more = effects_wanted();
    SDL_GPUColorTargetInfo to[4];
    SDL_GPUTextureSamplerBinding from[8];
    SDL_GPURenderPass *pass;
    int i;

    SDL_zeroa(to);
    SDL_zero(frame);
    frame.size[0] = across();
    frame.size[1] = down();
    frame.size[2] = (float)width / across();
    frame.size[3] = (float)height / down();
    frame.options[0] = (Uint32)settings.smooth_mesh;
    frame.options[1] = (Uint32)(have.anew ? settings.smooth_textures : SDL_min(settings.smooth_textures, 1));
    frame.options[2] = (Uint32)settings.calm_ground;
    frame.options[3] = mirrors() ? (Uint32)(stage_number + 1) : 0;
    frame.sides[0] = (float)wide_extra();
    frame.sides[1] = panels_out();
    frame.sides[2] = (float)tall_extra();
    frame.sides[3] = (float)glow_on();
    frame.world[0] = zoomed_out();
    frame.world[1] = (float)screen_width / 2;
    frame.world[2] = (float)screen_height / 2;
    turning_screens(frame.turning, part);
#if MOBILE
    if (keeps_sprites && stickers_old)
        draw_stickers(commands);
#endif
    SDL_PushGPUFragmentUniformData(commands, 0, &frame, sizeof frame);
    for (i = 0; i < 4; i++) {
        to[i].texture = targets[i];
        to[i].load_op = SDL_GPU_LOADOP_CLEAR;
        to[i].store_op = SDL_GPU_STOREOP_STORE;
    }
    pass = SDL_BeginGPURenderPass(commands, to, 2 + (Uint32)more, NULL);
    if (vertex_count) {
        SDL_GPUBufferBinding v = { vertex_buffer, 0 };
        int shadow = -1;
        SDL_BindGPUVertexBuffers(pass, 0, &v, 1);
        for (i = 0; i < batch_count; i++) {
            const SDL_Rect r = scissor_of(&windows[batches[i].window]);
            if (!r.w || !r.h)
                continue;
            if (shadow != batches[i].shadow) {
                shadow = batches[i].shadow;
#if MOBILE
                if (keeps_sprites && !shadow) {
                    int k;
                    for (k = 0; k < 3; k++) {
                        from[k].texture = sprites[k];
                        from[k].sampler = sampler;
                    }
                    SDL_BindGPUGraphicsPipeline(pass, quad_kept[more]);
                    SDL_BindGPUFragmentSamplers(pass, 0, from, 3);
                    bind_memory(pass, 3);
                } else
#endif
                {
                    SDL_BindGPUGraphicsPipeline(pass, shadow ? shadow_pipeline[more] : quads_with(more));
                    bind_memory(pass, 0);
                }
            }
            SDL_SetGPUScissor(pass, &r);
            SDL_DrawGPUPrimitives(pass, batches[i].count, 1, batches[i].first, 0);
        }
    }
    SDL_EndGPURenderPass(pass);
#if PHONE
    phone_time(gpu, commands, PART_SPRITES);
#endif

    vdp2_size(&frame.size[0], &frame.size[1]);
    frame.size[0] += 2 * frame.sides[0];
    frame.size[1] += 2 * frame.sides[2];
#if MOBILE
    kept = can_keep(&frame);
    if (kept)
        layers_dots(commands, &frame);
    else
        panels_old = 1;
    for (i = 0; i < 6 && kept; i++) {
        from[2 + i].texture = i < 3 ? panels[i] : grounds[i - 3];
        from[2 + i].sampler = sampler;
    }
#endif
    SDL_PushGPUFragmentUniformData(commands, 0, &frame, sizeof frame);
    to[0].texture = drawn;
    to[1].texture = scene;
    to[2].texture = world;
    pass = SDL_BeginGPURenderPass(commands, to, more ? 3 : 1, NULL);
#if MOBILE
    SDL_BindGPUGraphicsPipeline(pass, kept ? screen_kept[more != 0] : screen_with(more != 0));
#else
    SDL_BindGPUGraphicsPipeline(pass, screen_with(more != 0));
#endif
    for (i = 0; i < 2; i++) {
        from[i].texture = targets[i];
        from[i].sampler = sampler;
    }
    SDL_BindGPUFragmentSamplers(pass, 0, from, kept ? 8 : 2);
    bind_memory(pass, kept ? 8 : 2);
#if MOBILE
    if (!have.tiles || !draw_tiles(commands, pass, &frame, more != 0, kept))
#endif
        SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
    SDL_EndGPURenderPass(pass);
#if PHONE
    phone_time(gpu, commands, PART_SCREEN);
#endif

    sky_off[0] = 0;
    if (more && mirrors() && has_water() && sky_seen(&frame.turning[1], part, &frame.world[1], &frame.world[2])) {
        sky_off[0] = 1;                     /* for the water: the whole sky, on the screen or not */
        for (i = 0; i < 2; i++) {
            sky_off[1 + i] = frame.world[1 + i] - floorf(frame.world[1 + i]);
            frame.world[1 + i] = floorf(frame.world[1 + i]);
        }
        frame.world[3] = 1;
        if (!sky)
            picture(&sky, output_format, 2048, 512);
        SDL_PushGPUFragmentUniformData(commands, 0, &frame, sizeof frame);
        to[0].texture = sky;
        pass = SDL_BeginGPURenderPass(commands, to, 1, NULL);
#if MOBILE
        SDL_BindGPUGraphicsPipeline(pass, sky_pipeline);
#else
        SDL_BindGPUGraphicsPipeline(pass, screen_with(0));
#endif
        SDL_BindGPUFragmentSamplers(pass, 0, from, 2);
        bind_memory(pass, 2);
        SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
        SDL_EndGPURenderPass(pass);
    }
}

/* ---- effects on a stage's picture ---- */

typedef struct {
    float screen[4], eye[4], ground[4], more[4], lights[64][4], camera[3][4], was[3][4], extra[4], sky[4];
} Space;

/* The middle color of a sprite's picture, from some of its dots; 0: it is hardly there */
static float color_of(const Quad *q, float to[3])
{
    enum { ACROSS = 8 };
    const int w = (q->size >> 8 & 63) * 8, h = q->size & 255, format = q->mode >> 3 & 7;
    const int colors = r16u(REGISTERS + 0x0E) >> 12 & 3;
    const u32 from = 0x05C00000u + q->picture * 8u, bank = (r16u(REGISTERS + 0xE4) >> 4 & 7u) << 8;
    int x, y, count = 0;

    to[0] = to[1] = to[2] = 0;
    if (!w || !h || (q->control & 15) > 3)
        return 0;
    for (y = 0; y < ACROSS; y++)
        for (x = 0; x < ACROSS; x++) {
            const u32 n = (u32)(((y * 2 + 1) * h / (2 * ACROSS)) * w + (x * 2 + 1) * w / (2 * ACROSS));
            u32 c, dot;
            if (format < 2) {
                dot = r8u(from + n / 2) >> (n & 1 ? 0 : 4) & 15;
                if (!dot)
                    continue;
                c = format ? r16u(0x05C00000u + ((q->color * 8u + dot * 2) & 0x7FFFE)) : (q->color & 0xFFF0u) | dot;
            } else if (format < 5) {
                dot = r8u(from + n);
                if (!dot)
                    continue;
                c = (q->color & 0xFF00u) | dot;
            } else {
                c = r16u(from + n * 2);
                if (!(c & 0x8000))
                    continue;
            }
            if (!(c & 0x8000)) {
                const u32 k = (c & 0x7FF) + bank;
                if (colors >= 2) {
                    const u32 v = r32u(COLORS + (k & 1023) * 4);
                    c = (v >> 3 & 31) | (v >> 11 & 31) << 5 | (v >> 19 & 31) << 10;
                } else
                    c = r16u(COLORS + (k & (colors ? 2047u : 1023u)) * 2);
            }
            to[0] += (float)(c & 31) / 31;
            to[1] += (float)(c >> 5 & 31) / 31;
            to[2] += (float)(c >> 10 & 31) / 31;
            count++;
        }
    for (x = 0; x < 3 && count; x++)
        to[x] /= (float)count;
    return (float)count / (ACROSS * ACROSS);
}

/* The brightest and largest of what shines gives light to what is near: one light for each run of a thing's quads */
static int find_lights(Space *s)
{
    enum { MOST = 32 };
    float worth[MOST];
    int i, j, k, next, count = 0;

    for (i = 0; i < quad_count; i = next) {
        float sum[3] = { 0 }, color[3], x = 0, y = 0, z = 0, size = 0, all = 0, value;
        int at, quads_of = 0;
        for (next = i; next < quad_count && (next == i || quads[next].thing == quads[i].thing) && quads_of < 12; next++) {
            const Quad *q = &quads[next];
            float much, mx = 0, my = 0, mz = 0, left = 1e9f, right = -1e9f;
            if (!q->shine || q->thing < 0)
                break;
            if (q->flat)
                continue;
            for (j = 0; j < 4; j++) {
                const float w = SDL_max(q->before_w[j] + (q->w[j] - q->before_w[j]) * part, 1);
                const float at_x = (q->before_x[j] + (q->x[j] - q->before_x[j]) * part) / w;
                mx += at_x / 4;
                my += (q->before_y[j] + (q->y[j] - q->before_y[j]) * part) / w / 4;
                mz += w / 4;
                left = SDL_min(left, at_x);
                right = SDL_max(right, at_x);
            }
            if (!q->model)
                mz = (float)(0x7FFF - (int)q->depth);
            much = color_of(q, color);
            value = SDL_max(color[0], SDL_max(color[1], color[2]));
            much = SDL_min(much * 2, 1) * SDL_clamp((value - 0.4f) * 2, 0.0f, 1.0f) * (q->shine & SHINES ? 1 : 0.4f);
            quads_of++;
            if (much < 0.05f)
                continue;
            for (k = 0; k < 3; k++)
                sum[k] += color[k] * much;
            x += mx * much;
            y += my * much;
            z += mz * much;
            all += much;
            size = SDL_max(size, (right - left) * mz / seen_from());
        }
        if (next == i)
            next++;
        if (all <= 0 || size < 4)
            continue;
        x /= all;
        y /= all;
        z /= all;
        all = SDL_min(all, 1);
        value = all * size * size / SDL_max(z, 1);
        for (at = count; at > 0 && worth[at - 1] < value; at--)
            if (at < MOST) {
                worth[at] = worth[at - 1];
                memcpy(s->lights[at * 2], s->lights[at * 2 - 2], 8 * sizeof(float));
            }
        if (at == MOST)
            continue;
        if (count < MOST)
            count++;
        worth[at] = value;
        s->lights[at * 2][0] = (x - (float)screen_width / 2) * z / seen_from();
        s->lights[at * 2][1] = (y - (float)screen_height / 2) * z / seen_from();
        s->lights[at * 2][2] = z;
        s->lights[at * 2][3] = SDL_clamp(size * 3, 80, 700);
        value = SDL_max(sum[0], SDL_max(sum[1], sum[2]));
        for (j = 0; j < 3; j++)
            s->lights[at * 2 + 1][j] = sum[j] / value * all;
        s->lights[at * 2 + 1][3] = 0;
    }
    return count;
}

/* One pass over all of a picture */
static void pass_over(SDL_GPUCommandBuffer *commands, SDL_GPUGraphicsPipeline *how, SDL_GPUTexture *to, int count,
                      SDL_GPUTexture *const *from, int smooth, const void *uniform, size_t size)
{
    SDL_GPUTextureSamplerBinding b[8];
    SDL_GPUColorTargetInfo t;
    SDL_GPURenderPass *pass;
    int i;

    for (i = 0; i < count; i++) {
        b[i].texture = from[i];
        b[i].sampler = i >= smooth ? between : sampler;
    }
    SDL_zero(t);
    t.texture = to;
    t.load_op = SDL_GPU_LOADOP_DONT_CARE;
    t.store_op = SDL_GPU_STOREOP_STORE;
    if (uniform)
        SDL_PushGPUFragmentUniformData(commands, 0, uniform, (Uint32)size);
    pass = SDL_BeginGPURenderPass(commands, &t, 1, NULL);
    SDL_BindGPUGraphicsPipeline(pass, how);
    SDL_BindGPUFragmentSamplers(pass, 0, b, (Uint32)count);
    SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
    SDL_EndGPURenderPass(pass);
}

static void glow(SDL_GPUCommandBuffer *commands, SDL_GPUTexture *from, SDL_GPUTexture *const to[2], int lines, float reach)
{
    const float shape = (float)width / (float)height;
    float how[4] = { 0, 1 / ((float)lines * shape), 1 / (float)lines, 0 };

    pass_over(commands, shine_pipeline, to[0], 1, &from, 0, how, sizeof how);
    how[0] = 1;
    how[1] = reach / 8 / shape;
    how[2] = 0;
    pass_over(commands, shine_pipeline, to[1], 1, &to[0], 0, how, sizeof how);
    how[1] = 0;
    how[2] = reach / 8;
    pass_over(commands, shine_pipeline, to[0], 1, &to[1], 0, how, sizeof how);
}

/* The picture that is to be shown: drawn, or with the effects */
static SDL_GPUTexture *with_effects(SDL_GPUCommandBuffer *commands)
{
    static const float water[3] = { 0, 0.17f, 0.6f }, shine[3] = { 0, 0.6f, 0.96f }, spread_by[3] = { 0, 0.4f, 0.8f };
    static const float dark[3] = { 0, 0.45f, 0.8f }, light[3] = { 0, 0.9f, 1.7f }, bright[3] = { 0, 0.55f, 1.1f };
    SDL_GPUTexture *from[8];
    const int more = effects_wanted();
    Space s;

    if (!more) {
#if PHONE
        phone_time(gpu, commands, PART_LIGHT);
#endif
        return drawn;
    }
    SDL_zero(s);
    s.screen[0] = across();
    s.screen[1] = down();
    s.screen[2] = across() / 2;
    s.screen[3] = down() / 2;
    s.eye[0] = seen_from() / zoomed_out();
    s.eye[1] = (float)ground_seen(s.ground, part);
    s.eye[2] = dark[corners_on()];
    s.eye[3] = light[settings.explosion_light];
    s.more[0] = bright[glow_on()];
    s.more[1] = settings.explosion_light ? (float)find_lights(&s) : 0;
    if (camera_seen(s.camera, s.was, part)) {
        const int floor = !has_water();
        s.extra[0] = floor ? shine[mirrors()] : water[mirrors()];
        s.more[2] = floor ? 0 : 1.0f;        /* a floor has no ripples */
        s.more[3] = (float)floor;
        s.extra[2] = more == 2 ? spread_by[settings.motion_blur] : 0;
    }
    s.extra[1] = (float)fmod((stage_time + part) / 30.0, 1000);
    s.extra[3] = more == 2 ? 0 : 1;
    SDL_memcpy(s.sky, sky_off, sizeof sky_off);
    if (corners_on()) {
#if MOBILE
        pass_over(commands, places_pipeline, places, 1, &targets[2], 1, NULL, 0);
        pass_over(commands, corners_pipeline, corners, 1, &places, 1, &s, sizeof s);
#else
        pass_over(commands, corners_pipeline, corners, 1, &targets[2], 1, &s, sizeof s);
#endif
    }
    if (glow_on()) {
        glow(commands, scene, near_glow, SDL_min(height, 540) / 2, 0.035f);
        glow(commands, near_glow[0], wide_glow, SDL_min(height, 540) / 8, 0.16f);
    }
#if PHONE
    phone_time(gpu, commands, PART_LIGHT);
#endif
    from[0] = drawn;
    from[1] = scene;
    from[2] = targets[2];
    from[3] = corners;
    from[4] = near_glow[0];
    from[5] = wide_glow[0];
    from[6] = world;
    from[7] = sky_off[0] ? sky : world;
    pass_over(commands, effects_pipeline, effects, 8, from, 4, &s, sizeof s);
    if (more < 2)
        return effects;
    from[3] = targets[3];
    from[4] = world;
    from[5] = effects;
    pass_over(commands, blur_pipeline, blurred, 6, from, 5, &s, sizeof s);
    return blurred;
}

/* The picture as large as in the window with the player's colors, and the menu over it */
static void finish(SDL_GPUCommandBuffer *commands)
{
    static const float dark[4] = { 0, 0.25f, 0.5f, 0.8f }, sharp[3] = { 0, 0.15f, 0.35f };
    SDL_GPUTexture *from = with_effects(commands);
    struct { float size[4], look[4], lines[4]; } frame;

#if PHONE
    phone_time(gpu, commands, PART_EFFECTS);
#endif
    SDL_zero(frame);
    frame.size[0] = (float)width;
    frame.size[1] = (float)height;
    frame.size[2] = (float)width / (float)output_width;
    frame.size[3] = (float)height / (float)output_height;
    frame.look[0] = powf(0.9f, (float)settings.gamma) * (settings.tv_colors ? 2.5f / 2.2f : 1);
    frame.look[1] = 1 + (float)settings.contrast * 0.08f;
    frame.look[2] = (float)settings.brightness * 0.04f;
    frame.look[3] = 1 + (float)settings.saturation * 0.2f;
    frame.lines[0] = down() / (float)output_height;
    frame.lines[1] = frame.lines[0] < 0.5f ? dark[settings.scan_lines] : 0;     /* a line needs some dots to be dark between */
    frame.lines[2] = sharp[settings.sharper];
    pass_over(commands, fit_pipeline, output, 1, &from, 1, &frame, sizeof frame);
    if (menu_shown() || settings.show_fps) {
        const float w = (float)SDL_min(output_width, output_height * 4 / 3), h = w * 3 / 4;
        const SDL_GPUViewport v = { ((float)output_width - w) / (menu_shown() ? 2 : 1), menu_shown() ? ((float)output_height - h) / 2 : 0, w, h, 0, 1 };
        menu_place(place.x + v.x, place.y + v.y, w / 320);
        SDL_GPUTextureSamplerBinding b = { menu_texture, sampler };
        SDL_GPUColorTargetInfo to;
        SDL_GPURenderPass *pass;
        SDL_zero(to);
        to.texture = output;
        to.load_op = SDL_GPU_LOADOP_LOAD;
        to.store_op = SDL_GPU_STOREOP_STORE;
        pass = SDL_BeginGPURenderPass(commands, &to, 1, NULL);
        SDL_BindGPUGraphicsPipeline(pass, menu_pipeline);
        SDL_SetGPUViewport(pass, &v);
        SDL_BindGPUFragmentSamplers(pass, 0, &b, 1);
        SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
        SDL_EndGPURenderPass(pass);
    }
}

static void send_menu(SDL_GPUCommandBuffer *commands, SDL_Surface *s) { send_picture(commands, s, &menu_texture); }

/* It makes the texture, if there is none yet */
static void send_picture(SDL_GPUCommandBuffer *commands, SDL_Surface *s, SDL_GPUTexture **where)
{
    SDL_GPUTransferBufferCreateInfo t;
    SDL_GPUTransferBuffer *b;
    SDL_GPUTextureTransferInfo from;
    SDL_GPUTextureRegion to;
    SDL_GPUCopyPass *pass;
    Uint8 *p;
    int y;

    if (!*where) {
        SDL_GPUTextureCreateInfo info;
        SDL_zero(info);
        info.type = SDL_GPU_TEXTURETYPE_2D;
        info.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
        info.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER;
        info.width = (Uint32)s->w;
        info.height = (Uint32)s->h;
        info.layer_count_or_depth = info.num_levels = 1;
        *where = check(SDL_CreateGPUTexture(gpu, &info), "Not enough video memory");
    }
    SDL_zero(t);
    SDL_zero(from);
    SDL_zero(to);
    t.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
    t.size = (Uint32)(s->w * s->h * 4);
    b = check(SDL_CreateGPUTransferBuffer(gpu, &t), "Not enough video memory");
    p = check(SDL_MapGPUTransferBuffer(gpu, b, false), "Video memory can't be written");
    for (y = 0; y < s->h; y++)
        memcpy(p + y * s->w * 4, (const Uint8 *)s->pixels + y * s->pitch, (size_t)s->w * 4);
    SDL_UnmapGPUTransferBuffer(gpu, b);
    from.transfer_buffer = b;
    to.texture = *where;
    to.w = (Uint32)s->w;
    to.h = (Uint32)s->h;
    to.d = 1;
    pass = SDL_BeginGPUCopyPass(commands);
    SDL_UploadToGPUTexture(pass, &from, &to, true);
    SDL_EndGPUCopyPass(pass);
    SDL_ReleaseGPUTransferBuffer(gpu, b);
}

/* A picture is 4:3, but a stage's may have another shape, or the window's */
float picture_shape(void)
{
    enum { WINDOW = 5 };
    static const float shapes[WINDOW] = { 4.0f / 3, 16.0f / 10, 16.0f / 9, 64.0f / 27, 32.0f / 9 };
    int w = alone_width, h = alone_height;

    if (window)
        SDL_GetWindowSizeInPixels(window, &w, &h);
    if (settings.shape < WINDOW)
        return shapes[settings.shape];
    return h > 0 ? SDL_clamp((float)w / (float)h, 9.0f / 16, 32.0f / 9) : 4.0f / 3;
}

/* The largest picture in w by h */
static SDL_Rect picture_in(int w, int h)
{
    const float shape = across() / (float)screen_width / (down() / (float)screen_height) * 4 / 3;
    SDL_Rect r;

    r.w = SDL_min(w, (int)lroundf((float)h * shape));
    r.h = SDL_min(h, (int)lroundf((float)w / shape));
    if (w - r.w < 6)                /* the dots beside it are whole ones: no thin black edge */
        r.w = w;
    if (h - r.h < 6)
        r.h = h;
    r.x = (w - r.w) / 2;
    r.y = (h - r.h) / 2;
    return r;
}

static void count_picture(SDL_GPUCommandBuffer *commands)
{
    static Uint64 since;
    static int count, fps;
    const Uint64 now = SDL_GetTicks();

    count++;
    if (now - since >= 500) {
        fps = (int)(((Uint64)count * 1000 + (now - since) / 2) / (now - since));
        if (now - since > 2000)         /* it was off, or the game stood still */
            fps = 0;
        since = now;
        count = 0;
    }
    send_menu(commands, menu_fps(fps));
}

static void hand_over(SDL_GPUCommandBuffer *commands, Uint64 from, SDL_GPUFence *drawn_by_then)
{
    SDL_GPUFence *done = SDL_SubmitGPUCommandBufferAndAcquireFence(commands);

    if (!done)
        fail("The graphics card stopped: %s", SDL_GetError());
    pace_work(from, drawn_by_then, done);
}

/* The window can be gone for a moment: an Android app on its way to the background, or back. 1: this picture is left out */
static int no_screen(SDL_GPUCommandBuffer *commands)
{
#if PHONE
    static Uint64 since;
    static Uint64 last;
    const Uint64 now = SDL_GetTicks();

    if (now - last > 1000)
        since = now;
    last = now;
    if (now - since < 10000) {
        SDL_CancelGPUCommandBuffer(commands);
        SDL_Delay(10);
        return 1;
    }
#endif
    (void)commands;
    fail("The window can't be drawn to: %s", SDL_GetError());
    return 0;
}

/* Without this SDL may use a swapchain that is gone */
static int minimized(void) { return !PHONE && window && SDL_GetWindowFlags(window) & SDL_WINDOW_MINIMIZED; }

void render_stay(void)
{
    SDL_GPUCommandBuffer *commands;
    SDL_GPUTexture *screen = NULL;
    const Uint64 from = SDL_GetTicksNS();
    Uint32 w = 0, h = 0;

    if (!window || !output || minimized())
        return;
    commands = check(SDL_AcquireGPUCommandBuffer(gpu), "The graphics card doesn't answer");
    if (!SDL_WaitAndAcquireGPUSwapchainTexture(commands, window, &screen, &w, &h) && no_screen(commands))
        return;
    perf_add(TIME_WAIT, from);
    if (screen)
        to_screen(commands, screen, w, h, output, picture_in((int)w, (int)h));
    hand_over(commands, 0, NULL);
}

static int same;

/* The game works on its next frame already: only a film goes on, all else stays as it was drawn */
void render_again(int on) { same = on; }

/* With vsync a picture waits for the monitor. Without, the newest is shown at once, and may tear if the driver can't avoid it */
static int waits = 1;

int render_waits(void) { return waits; }

static void set_vsync(void)
{
    static int asked = 1;
    SDL_GPUPresentMode mode = SDL_GPU_PRESENTMODE_VSYNC;

    if (!window || (settings.vsync == asked && !size_is_wrong))
        return;
    size_is_wrong = 0;
    asked = settings.vsync;
    if (!asked && SDL_WindowSupportsGPUPresentMode(gpu, window, SDL_GPU_PRESENTMODE_MAILBOX))
        mode = SDL_GPU_PRESENTMODE_MAILBOX;
    else if (!asked && SDL_WindowSupportsGPUPresentMode(gpu, window, SDL_GPU_PRESENTMODE_IMMEDIATE))
        mode = SDL_GPU_PRESENTMODE_IMMEDIATE;
    if (SDL_SetGPUSwapchainParameters(gpu, window, SDL_GPU_SWAPCHAINCOMPOSITION_SDR, mode))
        waits = mode == SDL_GPU_PRESENTMODE_VSYNC;
    log_line("vsync %s: %s", asked ? "on" : "off", waits ? "waits for the monitor" : mode == SDL_GPU_PRESENTMODE_MAILBOX ?
        "the newest picture" : "may tear");
}

void render_frame(float to_now)
{
    SDL_GPUCommandBuffer *commands;
    SDL_GPUCommandBuffer *own = NULL;
    SDL_GPUTexture *screen = NULL;
    SDL_GPUFence *done = NULL;
    Uint64 from = SDL_GetTicksNS(), given = 0;
    Uint32 w = 0, h = 0;
    SDL_Rect r;

    if (minimized())
        return;
    set_vsync();
#if MOBILE
    look();
#endif
    commands = check(SDL_AcquireGPUCommandBuffer(gpu), "The graphics card doesn't answer");
    if (window && !SDL_WaitAndAcquireGPUSwapchainTexture(commands, window, &screen, &w, &h) && no_screen(commands))
        return;
    if (window && !screen) {                /* it is minimized */
        SDL_SubmitGPUCommandBuffer(commands);
        return;
    }
    perf_add(TIME_WAIT, from);
    from = SDL_GetTicksNS();
    if (screen) {                           /* the picture by itself: pace.c takes the time */
        own = commands;
        commands = check(SDL_AcquireGPUCommandBuffer(gpu), "The graphics card doesn't answer");
    }
    r = window ? picture_in((int)w, (int)h) : picture_in(alone_width, alone_height);
    set_size(r.w, r.h);
    place = r;
    if (!same) {
        part = motion_cut() ? 1 : to_now;
        make_vertices();
    }
#if PHONE
    phone_time(gpu, commands, PART_START);
#endif
    send_all(commands);
    fresh = 0;
    if (menu_shown())
        send_menu(commands, menu_picture());
    else if (settings.show_fps)
        count_picture(commands);
    draw_all(commands);
#if PHONE
    phone_time(gpu, commands, PART_SKY);
#endif
    finish(commands);
#if PHONE
    phone_time(gpu, commands, PART_END);
#endif
    perf_add(TIME_PICTURE, from);
    if (own) {
        given = SDL_GetTicksNS();
        done = SDL_SubmitGPUCommandBufferAndAcquireFence(commands);
        commands = own;
    }
    if (screen)
        to_screen(commands, screen, w, h, output, r);
    from = SDL_GetTicksNS();
    hand_over(commands, given, done);
    perf_add(TIME_HAND, from);
    if (!menu_shown())
        perf_picture(width, height);
}

/* The last picture, for to_do */
static int read_output(int (*to_do)(SDL_Surface *s, void *with), void *with)
{
    SDL_GPUTransferBufferCreateInfo t;
    SDL_GPUTransferBuffer *b;
    SDL_GPUCommandBuffer *commands;
    SDL_GPUCopyPass *pass;
    SDL_GPUTextureRegion from;
    SDL_GPUTextureTransferInfo to;
    SDL_GPUFence *done;
    SDL_Surface *s;
    int ok = 0;

    if (!output)
        return 0;
    SDL_zero(t);
    SDL_zero(from);
    SDL_zero(to);
    t.usage = SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD;
    t.size = (Uint32)(output_width * output_height * 4);
    b = check(SDL_CreateGPUTransferBuffer(gpu, &t), "Not enough video memory");
    from.texture = output;
    from.w = (Uint32)output_width;
    from.h = (Uint32)output_height;
    from.d = 1;
    to.transfer_buffer = b;
    commands = SDL_AcquireGPUCommandBuffer(gpu);
    pass = SDL_BeginGPUCopyPass(commands);
    SDL_DownloadFromGPUTexture(pass, &from, &to);
    SDL_EndGPUCopyPass(pass);
    done = SDL_SubmitGPUCommandBufferAndAcquireFence(commands);
    SDL_WaitForGPUFences(gpu, true, &done, 1);
    SDL_ReleaseGPUFence(gpu, done);
    s = SDL_CreateSurfaceFrom(output_width, output_height, SDL_PIXELFORMAT_XBGR8888, SDL_MapGPUTransferBuffer(gpu, b, false), output_width * 4);
    if (s)
        ok = to_do(s, with);
    SDL_DestroySurface(s);
    SDL_UnmapGPUTransferBuffer(gpu, b);
    SDL_ReleaseGPUTransferBuffer(gpu, b);
    return ok;
}

/* as a .bmp */
static int save_bmp(SDL_Surface *s, void *path) { return SDL_SaveBMP(s, path); }
int render_save(const char *path) { return read_output(save_bmp, (void *)(uintptr_t)path); }

/* Each dot is the middle of all that it stands for */
typedef struct { u32 *to; int most_wide, most_high, wide, high; } Small;
static int make_small(SDL_Surface *s, void *with)
{
    Small *m = with;
    int x, y, i, k, c;

    m->wide = m->most_wide;
    m->high = SDL_max(s->h * m->most_wide / s->w, 1);
    if (m->high > m->most_high) {
        m->high = m->most_high;
        m->wide = SDL_max(s->w * m->most_high / s->h, 1);
    }
    for (y = 0; y < m->high; y++)
        for (x = 0; x < m->wide; x++) {
            const int left = x * s->w / m->wide, right = SDL_max((x + 1) * s->w / m->wide, left + 1);
            const int top = y * s->h / m->high, bottom = SDL_max((y + 1) * s->h / m->high, top + 1);
            u32 sum[3] = { 0 }, count = 0;
            for (i = top; i < bottom; i += 2)
                for (k = left; k < right; k += 2, count++)
                    for (c = 0; c < 3; c++)
                        sum[c] += ((const Uint8 *)s->pixels)[i * s->pitch + k * 4 + c];
            m->to[y * m->wide + x] = 0xFF000000u | sum[2] / count << 16 | sum[1] / count << 8 | sum[0] / count;
        }
    return 1;
}

int render_picture(u32 *to, int most_wide, int most_high, int *wide, int *high)
{
    Small m = { to, most_wide, most_high, 0, 0 };
    const int ok = read_output(make_small, &m);

    *wide = m.wide;
    *high = m.high;
    return ok;
}

void render_end(void)
{
    int i;

    if (!gpu)
        return;
    pace_end();
#if MOBILE
    {
        const Uint64 from = SDL_GetTicks();
        while (SDL_GetAtomicInt(&later_works) && SDL_GetTicks() - from < 3000)
            SDL_Delay(10);
        if (SDL_GetAtomicInt(&later_works)) {       /* the driver is still at a shader: nothing can be taken from it */
            log_line("the driver isn't done with a shader");
#if PHONE
            phone_end();
#endif
            fflush(NULL);
            _Exit(0);
        }
    }
#endif
    SDL_WaitForGPUIdle(gpu);
    for (i = 0; i < TOUCH_IMAGES; i++)
        SDL_ReleaseGPUTexture(gpu, touch_pictures[i]);
    if (window)
        SDL_ReleaseWindowFromGPUDevice(gpu, window);
    SDL_DestroyGPUDevice(gpu);
    gpu = NULL;
}

/* Its copies of the game's memory are sent anew for each frame */
void render_state(void)
{
    KEEP(stage_time);
    if (state_loads())
        fresh = 1;
}

void render_new(void)
{
    fresh = 1;
    stage_time++;
}
