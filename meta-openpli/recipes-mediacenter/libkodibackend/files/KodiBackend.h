/* SPDX-License-Identifier: GPL-2.0-or-later */
#ifndef KODI_BACKEND_H
#define KODI_BACKEND_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

struct KodiBackendMode
{
    uint32_t width;
    uint32_t height;
    float refresh_rate;
};

struct KodiBackendV1
{
    const char *name;
    int (*initialize)(void **state);
    void (*destroy)(void *state);
    int (*create_display)(void *state, uintptr_t *display);
    int (*create_window)(void *state, uintptr_t *window);
    void (*destroy_display)(void *state);
    void (*destroy_window)(void *state);
    int (*get_mode)(void *state, struct KodiBackendMode *mode);
    int (*set_mode)(void *state, const struct KodiBackendMode *mode);
    int (*show_window)(void *state, int show);
};

const struct KodiBackendV1 *kodi_backend_get_v1(void);

#ifdef __cplusplus
}
#endif

#endif
