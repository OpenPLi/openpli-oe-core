/* SPDX-License-Identifier: GPL-2.0-or-later */
#include "KodiBackend.h"

#include <fcntl.h>
#include <linux/fb.h>
#include <stddef.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>

struct MaliNativeWindow
{
    uint16_t width;
    uint16_t height;
};

struct MaliBackendState
{
    struct MaliNativeWindow window;
};

static int initialize(void **state)
{
    *state = calloc(1, sizeof(struct MaliBackendState));
    return *state != NULL;
}

static void destroy(void *state)
{
    free(state);
}

static int create_default_handle(void *state, uintptr_t *handle)
{
    (void) state;
    /* This driver uses the default EGL display and window handle (zero). */
    *handle = 0;
    return 1;
}

static int get_mode(void *state, struct KodiBackendMode *mode)
{
    (void) state;
    struct fb_var_screeninfo info;
    int fd = open("/dev/fb0", O_RDONLY | O_CLOEXEC);
    if (fd < 0)
        return 0;

    int result = ioctl(fd, FBIOGET_VSCREENINFO, &info);
    close(fd);
    if (result < 0 || !info.xres || !info.yres)
        return 0;

    *mode = (struct KodiBackendMode) { info.xres, info.yres, 60.0f };
    return 1;
}

static int create_window(void *state, uintptr_t *window)
{
    struct MaliBackendState *backend = state;
    struct KodiBackendMode mode;

    if (!backend || !window || !get_mode(state, &mode) ||
        mode.width > UINT16_MAX || mode.height > UINT16_MAX)
        return 0;

    backend->window.width = (uint16_t)mode.width;
    backend->window.height = (uint16_t)mode.height;
    *window = (uintptr_t)&backend->window;
    return 1;
}

const struct KodiBackendV1 *kodi_backend_get_v1(void)
{
    static const struct KodiBackendV1 api = {
        .name = "mali",
        .initialize = initialize,
        .destroy = destroy,
        .create_display = create_default_handle,
        .create_window = create_window,
        .get_mode = get_mode,
    };
    return &api;
}
