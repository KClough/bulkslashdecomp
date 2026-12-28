/* A handheld with two screens (Anbernic's RG DS Plus): the window goes to the display that BULKSLASH_DISPLAY names, and the
 * BACK button, which is a device of its own that SDL takes for no controller, opens the settings */
#include <stdlib.h>
#include "../main.h"
#include "handheld.h"

static char panel[32];                         /* the display with the window, if it was named */

SDL_Window *window_on_display(int width, int height)
{
    const char *name = SDL_getenv("BULKSLASH_DISPLAY");
    SDL_PropertiesID p = SDL_CreateProperties();
    SDL_DisplayID *all, chosen = 0;
    SDL_Window *w;
    int i, count = 0;

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 0);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 0);
    all = SDL_GetDisplays(&count);
    for (i = 0; i < count; i++) {
        SDL_Rect r = { 0 };
        SDL_GetDisplayBounds(all[i], &r);
        log_line("display %s: %d x %d", SDL_GetDisplayName(all[i]), r.w, r.h);
        if (name && *name && SDL_strstr(SDL_GetDisplayName(all[i]), name))
            chosen = all[i];
    }
    if (chosen)
        SDL_strlcpy(panel, SDL_GetDisplayName(chosen), sizeof panel);
    SDL_free(all);
    if (name && *name && !chosen)
        log_line("there is no display %s", name);
    SDL_SetStringProperty(p, SDL_PROP_WINDOW_CREATE_TITLE_STRING, "Bulk Slash");
    SDL_SetNumberProperty(p, SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER, width);
    SDL_SetNumberProperty(p, SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER, height);
    SDL_SetBooleanProperty(p, SDL_PROP_WINDOW_CREATE_OPENGL_BOOLEAN, true);
    SDL_SetBooleanProperty(p, SDL_PROP_WINDOW_CREATE_RESIZABLE_BOOLEAN, true);
    if (chosen) {
        SDL_SetNumberProperty(p, SDL_PROP_WINDOW_CREATE_X_NUMBER, SDL_WINDOWPOS_CENTERED_DISPLAY(chosen));
        SDL_SetNumberProperty(p, SDL_PROP_WINDOW_CREATE_Y_NUMBER, SDL_WINDOWPOS_CENTERED_DISPLAY(chosen));
        SDL_SetBooleanProperty(p, SDL_PROP_WINDOW_CREATE_FULLSCREEN_BOOLEAN, true);
        settings.full_screen = 1;
    }
    w = SDL_CreateWindowWithProperties(p);
    SDL_DestroyProperties(p);
    return w;
}

#ifdef __linux__
#include <drm/drm.h>
#include <drm/drm_mode.h>
#include <errno.h>
#include <fcntl.h>
#include <linux/input.h>
#include <sys/ioctl.h>
#include <time.h>
#include <unistd.h>

static int back_open(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        unsigned char keys[KEY_MAX / 8 + 1] = { 0 };
        char path[32];
        int file;
        SDL_snprintf(path, sizeof path, "/dev/input/event%d", i);
        file = open(path, O_RDONLY | O_CLOEXEC);
        if (file < 0)
            continue;
        if (ioctl(file, EVIOCGBIT(EV_KEY, sizeof keys), keys) >= 0 && keys[BTN_Z / 8] >> BTN_Z % 8 & 1 && !(keys[BTN_SOUTH / 8] >> BTN_SOUTH % 8 & 1))
            return file;
        close(file);
    }
    return -1;
}

/* It sleeps in read() until the button is pressed */
static int SDLCALL back_works(void *data)
{
    const int file = (int)(intptr_t)data;
    struct input_event k;

    for (;;) {
        const ssize_t n = read(file, &k, sizeof k);
        SDL_Event e;
        if (n < 0 && errno == EINTR)
            continue;
        if (n != (ssize_t)sizeof k)
            break;
        if (k.type != EV_KEY || k.code != BTN_Z || k.value != 1)
            continue;
        SDL_zero(e);
        e.type = SDL_EVENT_KEY_DOWN;
        e.key.scancode = SDL_SCANCODE_F1;
        e.key.key = SDLK_F1;
        e.key.down = true;
        SDL_PushEvent(&e);
    }
    close(file);
    return 0;
}

void back_begin(void)
{
    const int file = back_open();

    log_line("BACK button: %s", file >= 0 ? "the settings" : "not found");
    if (file >= 0)
        SDL_DetachThread(SDL_CreateThread(back_works, "back", (void *)(intptr_t)file));
}
/* Which of the card's scanouts, counted from 0, feeds the display DSI-n; -1: not known */
static int find_pipe(int file)
{
    uint32_t crtcs[8], connectors[8];
    struct drm_mode_card_res all = { .crtc_id_ptr = (uintptr_t)crtcs, .connector_id_ptr = (uintptr_t)connectors, .count_crtcs = 8, .count_connectors = 8 };
    uint32_t i, k;

    if (SDL_strncmp(panel, "DSI-", 4) || ioctl(file, DRM_IOCTL_MODE_GETRESOURCES, &all) || all.count_crtcs > 8 || all.count_connectors > 8)
        return -1;
    for (i = 0; i < all.count_connectors; i++) {
        struct drm_mode_modeinfo mode;
        struct drm_mode_get_connector c = { .connector_id = connectors[i], .count_modes = 1, .modes_ptr = (uintptr_t)&mode };
        struct drm_mode_get_encoder e = { 0 };
        if (ioctl(file, DRM_IOCTL_MODE_GETCONNECTOR, &c) || c.connector_type != DRM_MODE_CONNECTOR_DSI || (int)c.connector_type_id != SDL_atoi(panel + 4))
            continue;
        e.encoder_id = c.encoder_id;
        if (ioctl(file, DRM_IOCTL_MODE_GETENCODER, &e))
            continue;
        for (k = 0; k < all.count_crtcs; k++)
            if (crtcs[k] == e.crtc_id)
                return (int)k;
    }
    return -1;
}

/* How long ago the panel began with a picture: 0 if that isn't known, or it hasn't 60 a second */
int panel_blank(Uint64 *ago)
{
    static int file = -2, pipe, counted;
    static double first;
    static unsigned first_number;
    static int steady = -1;                     /* are there 60 a second? */
    union drm_wait_vblank blank;
    struct timespec t;
    double now, then;

    if (file == -2) {
        file = open("/dev/dri/card0", O_RDWR | O_CLOEXEC);
        pipe = file >= 0 ? find_pipe(file) : -1;
        if (pipe < 0 && file >= 0) {
            close(file);
            file = -1;
        }
        if (file < 0)
            log_line("the panel's clock: not known");
    }
    if (file < 0 || !steady)
        return 0;
    SDL_zero(blank);
    blank.request.type = (enum drm_vblank_seq_type)(_DRM_VBLANK_RELATIVE | (pipe << _DRM_VBLANK_HIGH_CRTC_SHIFT & _DRM_VBLANK_HIGH_CRTC_MASK));
    if (ioctl(file, DRM_IOCTL_WAIT_VBLANK, &blank)) {
        steady = 0;
        log_line("the panel's clock can't be read");
        return 0;
    }
    clock_gettime(CLOCK_MONOTONIC, &t);
    now = (double)t.tv_sec + (double)t.tv_nsec / 1e9;
    then = (double)blank.reply.tval_sec + (double)blank.reply.tval_usec / 1e6;
    if (steady < 0) {                           /* measured over the first two seconds */
        const unsigned pictures = blank.reply.sequence - first_number;
        if (!counted++) {
            first = then;
            first_number = blank.reply.sequence;
        } else if (pictures >= 120) {
            const double rate = pictures / (then - first);
            steady = rate > 59.8 && rate < 60.2;
            log_line("the panel's clock: %.3f pictures a second", rate);
        }
        return 0;
    }
    if (now < then || now - then > 0.1)
        return 0;
    *ago = (Uint64)((now - then) * 1e9);
    return 1;
}
#else
void back_begin(void) { }
int panel_blank(Uint64 *ago) { (void)ago; return 0; }
#endif
