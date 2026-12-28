/* The second screen of a handheld. SDL's KMSDRM drives one display well, so this one is driven here, on SDL's own device:
 * buffers of the display's memory that OpenGL draws in, shown at its next refresh. Nothing is copied. */
#include "../main.h"
#include "bottom.h"

static int there;

#ifdef __linux__
#include <drm/drm.h>
#include <drm/drm_fourcc.h>
#include <drm/drm_mode.h>
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES2/gl2ext.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>

enum { BUFFERS = 4 };                           /* on the panel, on its way there, waiting, being drawn */
static struct { uint32_t fb; GLuint frame; } buffers[BUFFERS];
static int file = -1, next, shown = -1, waiting = -1, flipping = -1, is_set;
static uint32_t crtc, connector;
static struct drm_mode_modeinfo mode;
static SDL_Semaphore *flip_asked;
static SDL_AtomicInt flip_state;                /* 0: nothing, 1: asked for, 2: done */
static int flip_worked;
static int flips_late, flips_lost, flips_passed;       /* taken only after a while; not taken; the thread was still at the one before */

static int control(unsigned long request, void *with)
{
    int r;

    do
        r = ioctl(file, request, with);
    while (r == -1 && (errno == EINTR || errno == EAGAIN));
    return r;
}

/* The display DSI-n, and a scanout for it: what feeds it now, or one that no other display has */
static int find_display(const char *name)
{
    uint32_t connectors[16], crtcs[8], encoders[8], i, k, used = 0;
    struct drm_mode_card_res all = { .crtc_id_ptr = (uintptr_t)crtcs, .connector_id_ptr = (uintptr_t)connectors, .count_crtcs = 8, .count_connectors = 16 };
    struct drm_mode_modeinfo modes[8];

    if (SDL_strncmp(name, "DSI-", 4) || control(DRM_IOCTL_MODE_GETRESOURCES, &all) || all.count_crtcs > 8 || all.count_connectors > 16)
        return 0;
    for (i = 0; i < all.count_connectors; i++) {
        struct drm_mode_get_connector c = { .connector_id = connectors[i], .count_modes = 8, .modes_ptr = (uintptr_t)modes, .count_encoders = 8, .encoders_ptr = (uintptr_t)encoders };
        struct drm_mode_get_encoder e = { 0 };
        if (control(DRM_IOCTL_MODE_GETCONNECTOR, &c))
            continue;
        e.encoder_id = c.encoder_id;
        if (c.encoder_id && control(DRM_IOCTL_MODE_GETENCODER, &e))
            e.crtc_id = 0;
        if (c.connector_type != DRM_MODE_CONNECTOR_DSI || (int)c.connector_type_id != SDL_atoi(name + 4)) {
            for (k = 0; k < all.count_crtcs; k++)
                used |= (Uint32)(crtcs[k] == e.crtc_id) << k;
            continue;
        }
        if (c.connection != 1 || !c.count_modes || c.count_modes > 8)
            continue;
        connector = c.connector_id;
        crtc = e.crtc_id;
        mode = modes[0];
        for (k = 0; k < c.count_modes; k++)
            if (modes[k].type & DRM_MODE_TYPE_PREFERRED)
                mode = modes[k];
    }
    for (i = 0; connector && !crtc && i < all.count_connectors; i++) {
        struct drm_mode_get_connector c = { .connector_id = connector, .count_modes = 8, .modes_ptr = (uintptr_t)modes, .count_encoders = 8, .encoders_ptr = (uintptr_t)encoders };
        struct drm_mode_get_encoder e = { 0 };
        if (control(DRM_IOCTL_MODE_GETCONNECTOR, &c) || i >= c.count_encoders || i >= 8)
            break;
        e.encoder_id = encoders[i];
        if (!control(DRM_IOCTL_MODE_GETENCODER, &e))
            for (k = 0; k < all.count_crtcs && !crtc; k++)
                if (e.possible_crtcs >> k & 1 && !(used >> k & 1))
                    crtc = crtcs[k];
    }
    return connector && crtc;
}

static int make_buffers(void)
{
    const PFNEGLCREATEIMAGEKHRPROC create = (PFNEGLCREATEIMAGEKHRPROC)SDL_EGL_GetProcAddress("eglCreateImageKHR");
    const PFNGLEGLIMAGETARGETRENDERBUFFERSTORAGEOESPROC storage =
        (PFNGLEGLIMAGETARGETRENDERBUFFERSTORAGEOESPROC)SDL_GL_GetProcAddress("glEGLImageTargetRenderbufferStorageOES");
    const EGLDisplay display = SDL_EGL_GetCurrentDisplay();
    int i;

    if (!create || !storage || !display)
        return 0;
    for (i = 0; i < BUFFERS; i++) {
        struct drm_mode_create_dumb made = { .width = mode.hdisplay, .height = mode.vdisplay, .bpp = 32 };
        struct drm_mode_map_dumb map = { 0 };
        struct drm_mode_fb_cmd2 fb = { .width = mode.hdisplay, .height = mode.vdisplay, .pixel_format = DRM_FORMAT_XRGB8888 };
        struct drm_prime_handle prime = { .flags = DRM_CLOEXEC | DRM_RDWR };
        EGLImageKHR image;
        GLuint b;
        int ok;

        if (control(DRM_IOCTL_MODE_CREATE_DUMB, &made))
            return 0;
        fb.handles[0] = map.handle = prime.handle = made.handle;
        fb.pitches[0] = made.pitch;
        if (control(DRM_IOCTL_MODE_ADDFB2, &fb) || control(DRM_IOCTL_PRIME_HANDLE_TO_FD, &prime))
            return 0;
        buffers[i].fb = fb.fb_id;
        if (!control(DRM_IOCTL_MODE_MAP_DUMB, &map)) {      /* dark */
            void *p = mmap(NULL, made.size, PROT_WRITE, MAP_SHARED, file, (off_t)map.offset);
            if (p != MAP_FAILED) {
                memset(p, 0, made.size);
                munmap(p, made.size);
            }
        }
        {
            const EGLint how[] = { EGL_WIDTH, mode.hdisplay, EGL_HEIGHT, mode.vdisplay, EGL_LINUX_DRM_FOURCC_EXT, DRM_FORMAT_XRGB8888,
                                   EGL_DMA_BUF_PLANE0_FD_EXT, prime.fd, EGL_DMA_BUF_PLANE0_OFFSET_EXT, 0, EGL_DMA_BUF_PLANE0_PITCH_EXT, (EGLint)made.pitch, EGL_NONE };
            image = create(display, EGL_NO_CONTEXT, EGL_LINUX_DMA_BUF_EXT, NULL, how);
        }
        close(prime.fd);
        if (image == EGL_NO_IMAGE_KHR)
            return 0;
        glGenRenderbuffers(1, &b);
        glBindRenderbuffer(GL_RENDERBUFFER, b);
        storage(GL_RENDERBUFFER, image);
        glGenFramebuffers(1, &buffers[i].frame);
        glBindFramebuffer(GL_FRAMEBUFFER, buffers[i].frame);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, b);
        ok = glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        if (!ok)
            return 0;
    }
    return 1;
}

static int flip(int i)
{
    struct drm_mode_crtc_page_flip to = { .crtc_id = crtc, .fb_id = buffers[i].fb };

    return !ioctl(file, DRM_IOCTL_MODE_PAGE_FLIP, &to);
}

/* The call can wait for the card, so it has its own thread. This panel doesn't refresh when the top one does: the picture before may
 * still be on its way to it, then a little later it takes this one */
static int SDLCALL flipper(void *data)
{
    int i;

    (void)data;
    for (;;) {
        SDL_WaitSemaphore(flip_asked);
        if (SDL_GetAtomicInt(&flip_state) != 1)
            continue;
        for (i = 0; !(flip_worked = flip(flipping)) && errno == EBUSY && i < 15; i++)
            SDL_Delay(1);
        flips_late += flip_worked && i;
        flips_lost += !flip_worked;
        SDL_SetAtomicInt(&flip_state, 2);
    }
    return 0;
}

static void begin_display(SDL_Window *window, const char *name)
{
    SDL_Thread *t = NULL;

    file = (int)SDL_GetNumberProperty(SDL_GetWindowProperties(window), SDL_PROP_WINDOW_KMSDRM_DRM_FD_NUMBER, -1);
    if (file >= 0 && find_display(name) && make_buffers()) {
        flip_asked = SDL_CreateSemaphore(0);
        t = flip_asked ? SDL_CreateThread(flipper, "second screen", NULL) : NULL;
    }
    if (t) {
        SDL_DetachThread(t);
        there = 1;
        waiting = 0;                            /* dark until the first one */
        next = 1;
    }
    log_line("second screen %s: %s", name, there ? "the panels" : "can't be used");
}

static void show_display(void)
{
    if (SDL_GetAtomicInt(&flip_state) == 1) {   /* the last is still on its way: after the next picture */
        flips_passed++;
        return;
    }
    if (SDL_GetAtomicInt(&flip_state) == 2) {
        if (flip_worked)
            shown = flipping;
        else if (waiting < 0)
            waiting = flipping;                 /* once more, if there is no newer one */
        flipping = -1;
        SDL_SetAtomicInt(&flip_state, 0);
    }
    if (waiting < 0)
        return;
    if (!is_set) {
        struct drm_mode_crtc to = { .crtc_id = crtc, .fb_id = buffers[waiting].fb, .mode_valid = 1, .set_connectors_ptr = (uintptr_t)&connector, .count_connectors = 1, .mode = mode };
        if (control(DRM_IOCTL_MODE_SETCRTC, &to))
            log_line("second screen: it can't be set");
        is_set = 1;
        shown = waiting;
        waiting = -1;
        return;
    }
    flipping = waiting;
    waiting = -1;
    SDL_SetAtomicInt(&flip_state, 1);
    SDL_SignalSemaphore(flip_asked);
}

static GLuint frame_of_display(int *width, int *height)
{
    *width = mode.hdisplay;
    *height = mode.vdisplay;
    return buffers[next].frame;
}

static void done_for_display(void)
{
    int i;

    waiting = next;
    for (i = 0; i < BUFFERS && (i == shown || i == waiting || i == flipping); i++)
        ;
    next = i;
}

static void end_display(void)
{
    int i;

    for (i = 0; i < 200 && SDL_GetAtomicInt(&flip_state) == 1; i++)
        SDL_Delay(1);
    log_line("second screen: %d pictures taken late, %d not taken, %d passed over", flips_late, flips_lost, flips_passed);
}
#else
static void begin_display(SDL_Window *window, const char *name) { (void)window; (void)name; }
static void show_display(void) { }
static GLuint frame_of_display(int *width, int *height) { *width = *height = 0; return 0; }
static void done_for_display(void) { }
static void end_display(void) { }
#endif

static GLuint picture;                          /* only a picture, for tests */

void bottom_begin(SDL_Window *window)
{
    const char *name = SDL_getenv("BULKSLASH_BOTTOM");

    if (!name || !*name)
        return;
    if (!SDL_strcmp(name, "picture")) {
        GLuint b;
        glGenRenderbuffers(1, &b);
        glBindRenderbuffer(GL_RENDERBUFFER, b);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_RGBA8, 1024, 768);
        glGenFramebuffers(1, &picture);
        glBindFramebuffer(GL_FRAMEBUFFER, picture);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, b);
        there = 1;
    } else if (window)
        begin_display(window, name);
}

int bottom_there(void) { return there; }

GLuint bottom_frame(int *width, int *height)
{
    if (!picture)
        return frame_of_display(width, height);
    *width = 1024;
    *height = 768;
    return picture;
}

void bottom_done(void) { if (!picture) done_for_display(); }
void bottom_show(void) { if (there && !picture) show_display(); }
void bottom_end(void) { if (there && !picture) end_display(); there = 0; }
