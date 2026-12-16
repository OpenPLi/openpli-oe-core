/* SPDX-License-Identifier: GPL-2.0-or-later */
#include "KodiBackend.h"

#include <fcntl.h>
#include <linux/fb.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>

typedef void *NXPL_PlatformHandle;
typedef void *NEXUS_DISPLAYHANDLE;

typedef struct
{
    uint32_t width;
    uint32_t height;
    uint32_t x;
    uint32_t y;
    bool stretch;
    uint32_t clientID;
    uint32_t zOrder;
    struct
    {
        int a;
        int b;
        bool subtract_cd;
        int c;
        int d;
        bool subtract_e;
        int e;
    } colorBlend, alphaBlend;
    uint32_t magic;
} NXPL_NativeWindowInfoEXT;

extern int NEXUS_Platform_AuthenticatedJoin(const void *settings);
extern void NXPL_RegisterNexusDisplayPlatform(NXPL_PlatformHandle *handle,
                                               NEXUS_DISPLAYHANDLE display);
extern void NXPL_UnregisterNexusDisplayPlatform(NXPL_PlatformHandle handle);
extern void NXPL_GetDefaultNativeWindowInfoEXT(NXPL_NativeWindowInfoEXT *info);
extern void *NXPL_CreateNativeWindowEXT(const NXPL_NativeWindowInfoEXT *info);
extern void NXPL_DestroyNativeWindow(void *nativeWindow);
extern void NXPL_ShowNativeWindowEXT(void *nativeWindow, bool show);

struct V3DBackend
{
    NXPL_PlatformHandle platform;
    void *window;
};

static int read_mode(struct KodiBackendMode *mode)
{
    struct fb_var_screeninfo info;
    uint32_t width = 1280;
    uint32_t height = 720;
    int fd = open("/dev/fb0", O_RDONLY | O_CLOEXEC);

    if (fd >= 0)
    {
        if (ioctl(fd, FBIOGET_VSCREENINFO, &info) == 0 && info.xres && info.yres)
        {
            width = info.xres;
            height = info.yres;
        }
        close(fd);
    }

    mode->width = width;
    mode->height = height;
    mode->refresh_rate = 50.0f;
    return 1;
}

static int initialize(void **state)
{
    struct V3DBackend *backend = calloc(1, sizeof(*backend));
    if (!backend)
        return 0;

    if (NEXUS_Platform_AuthenticatedJoin(NULL) != 0)
    {
        free(backend);
        return 0;
    }

    NXPL_RegisterNexusDisplayPlatform(&backend->platform, NULL);
    if (!backend->platform)
    {
        free(backend);
        return 0;
    }

    *state = backend;
    return 1;
}

static void destroy_window(void *state)
{
    struct V3DBackend *backend = state;
    if (backend && backend->window)
    {
        NXPL_ShowNativeWindowEXT(backend->window, false);
        NXPL_DestroyNativeWindow(backend->window);
        backend->window = NULL;
    }
}

static void destroy_display(void *state)
{
    struct V3DBackend *backend = state;
    if (backend && backend->platform)
    {
        NXPL_UnregisterNexusDisplayPlatform(backend->platform);
        backend->platform = NULL;
    }
}

static void destroy(void *state)
{
    struct V3DBackend *backend = state;
    if (!backend)
        return;
    destroy_window(backend);
    destroy_display(backend);
    free(backend);
}

static int create_display(void *state, uintptr_t *display)
{
    if (!state || !display)
        return 0;
    *display = 0; /* EGL_DEFAULT_DISPLAY */
    return 1;
}

static int create_window(void *state, uintptr_t *window)
{
    struct V3DBackend *backend = state;
    struct KodiBackendMode mode;
    NXPL_NativeWindowInfoEXT info;

    if (!backend || !backend->platform || !window)
        return 0;
    if (backend->window)
    {
        *window = (uintptr_t)backend->window;
        return 1;
    }

    read_mode(&mode);
    NXPL_GetDefaultNativeWindowInfoEXT(&info);
    info.x = 0;
    info.y = 0;
    info.width = mode.width;
    info.height = mode.height;
    info.stretch = false;
    info.clientID = 0;
    info.zOrder = 0;

    backend->window = NXPL_CreateNativeWindowEXT(&info);
    if (!backend->window)
        return 0;

    *window = (uintptr_t)backend->window;
    return 1;
}

static int get_mode(void *state, struct KodiBackendMode *mode)
{
    if (!state || !mode)
        return 0;
    return read_mode(mode);
}

static int show_window(void *state, int show)
{
    struct V3DBackend *backend = state;
    if (!backend || !backend->window)
        return 0;
    NXPL_ShowNativeWindowEXT(backend->window, show != 0);
    return 1;
}

const struct KodiBackendV1 *kodi_backend_get_v1(void)
{
    static const struct KodiBackendV1 api = {
        .name = "v3d-nxpl",
        .initialize = initialize,
        .destroy = destroy,
        .create_display = create_display,
        .create_window = create_window,
        .destroy_display = destroy_display,
        .destroy_window = destroy_window,
        .get_mode = get_mode,
        .set_mode = NULL,
        .show_window = show_window,
    };
    return &api;
}
