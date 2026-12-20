/* SPDX-License-Identifier: GPL-2.0-or-later */
#include "KodiBackend.h"

#include <fcntl.h>
#include <linux/fb.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>

/* Vu+ ships NXPL/Nexus without development headers. Keep this ABI in sync
 * with the declarations used by the working Vu+ WPE backend. */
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
typedef unsigned NEXUS_Error;

extern NEXUS_Error NxClient_Join(const void *settings);
extern void NxClient_Uninit(void);
extern void NXPL_RegisterNexusDisplayPlatform(NXPL_PlatformHandle *handle,
                                               NEXUS_DISPLAYHANDLE display);
extern void NXPL_UnregisterNexusDisplayPlatform(NXPL_PlatformHandle handle);
extern void NXPL_GetDefaultNativeWindowInfoEXT(NXPL_NativeWindowInfoEXT *info);
extern void *NXPL_CreateNativeWindowEXT(const NXPL_NativeWindowInfoEXT *info);
extern void NXPL_DestroyNativeWindow(void *nativeWindow);

struct VuplusV3DBackend
{
    NXPL_PlatformHandle platform;
    void *window;
    bool clientJoined;
};

static int read_enigma2_mode(struct KodiBackendMode *mode, bool *stretch)
{
    char name[64];
    FILE *file = fopen("/proc/stb/video/videomode", "r");
    if (!file)
        return 0;

    char *result = fgets(name, sizeof(name), file);
    fclose(file);
    if (!result)
        return 0;

    char *end;
    long lines = strtol(name, &end, 10);
    if (end == name || lines <= 0 ||
        (*end && *end != 'p' && *end != 'i' && *end != 'x'))
        return 0;

    if (lines == 480)
    {
        mode->width = 640;
        mode->height = 480;
    }
    else if (lines == 576)
    {
        mode->width = 720;
        mode->height = 576;
    }
    else if (lines >= 720)
    {
        /* Kodi's Solo 4K NXPL surface is rendered at 720p and stretched by
         * Nexus for 1080p and UHD output modes. */
        mode->width = 1280;
        mode->height = 720;
    }
    else
        return 0;

    mode->refresh_rate = 50.0f;
    if (stretch)
        *stretch = lines > 720;
    return 1;
}

static int read_mode(struct KodiBackendMode *mode, bool *stretch)
{
    struct fb_var_screeninfo info;
    uint32_t width = 1280;
    uint32_t height = 720;

    if (stretch)
        *stretch = false;
    if (read_enigma2_mode(mode, stretch))
        return 1;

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
    struct VuplusV3DBackend *backend;

    if (!state)
        return 0;
    *state = NULL;

    backend = calloc(1, sizeof(*backend));
    if (!backend)
        return 0;

    if (NxClient_Join(NULL) != 0)
    {
        free(backend);
        return 0;
    }
    backend->clientJoined = true;

    NXPL_RegisterNexusDisplayPlatform(&backend->platform, NULL);
    if (!backend->platform)
    {
        NxClient_Uninit();
        free(backend);
        return 0;
    }

    *state = backend;
    return 1;
}

static void destroy_window(void *state)
{
    struct VuplusV3DBackend *backend = state;

    if (backend && backend->window)
    {
        NXPL_DestroyNativeWindow(backend->window);
        backend->window = NULL;
    }
}

static void destroy_display(void *state)
{
    struct VuplusV3DBackend *backend = state;

    if (!backend)
        return;
    if (backend->platform)
    {
        NXPL_UnregisterNexusDisplayPlatform(backend->platform);
        backend->platform = NULL;
    }
    if (backend->clientJoined)
    {
        NxClient_Uninit();
        backend->clientJoined = false;
    }
}

static void destroy(void *state)
{
    struct VuplusV3DBackend *backend = state;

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
    struct VuplusV3DBackend *backend = state;
    struct KodiBackendMode mode;
    NXPL_NativeWindowInfoEXT info;

    if (!backend || !backend->platform || !window)
        return 0;
    if (backend->window)
    {
        *window = (uintptr_t)backend->window;
        return 1;
    }

    bool stretch = false;
    read_mode(&mode, &stretch);
    NXPL_GetDefaultNativeWindowInfoEXT(&info);
    info.x = 0;
    info.y = 0;
    info.width = mode.width;
    info.height = mode.height;
    info.stretch = stretch;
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
    return read_mode(mode, NULL);
}

const struct KodiBackendV1 *kodi_backend_get_v1(void)
{
    static const struct KodiBackendV1 api = {
        "v3d-nexus",
        initialize,
        destroy,
        create_display,
        create_window,
        destroy_display,
        destroy_window,
        get_mode,
        NULL, /* Nexus mode changes are managed by Enigma2. */
        NULL  /* NXPL creates a visible native window without a show API. */
    };
    return &api;
}
