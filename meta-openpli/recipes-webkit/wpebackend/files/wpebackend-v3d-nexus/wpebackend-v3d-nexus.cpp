#include <wpe/wpe-egl.h>
#include <glib-unix.h>
#include <EGL/egl.h>

#include <sys/socket.h>
#include <unistd.h>
#include <cerrno>
#include <cstdint>
#include <cstring>
#include <vector>

// The vendor driver ships the NXPL/Nexus libraries without development headers.
extern "C" {
typedef void* NXPL_PlatformHandle;
typedef void* NEXUS_DISPLAYHANDLE;
typedef struct {
    uint32_t width, height, x, y;
    bool stretch;
    uint32_t clientID, zOrder;
    struct { int a, b; bool subtract_cd; int c, d; bool subtract_e; int e; } colorBlend, alphaBlend;
    uint32_t magic;
} NXPL_NativeWindowInfoEXT;
typedef unsigned NEXUS_Error;
NEXUS_Error NxClient_Join(const void* settings);
void NxClient_Uninit(void);
void NXPL_RegisterNexusDisplayPlatform(NXPL_PlatformHandle*, NEXUS_DISPLAYHANDLE);
void NXPL_UnregisterNexusDisplayPlatform(NXPL_PlatformHandle);
void NXPL_GetDefaultNativeWindowInfoEXT(NXPL_NativeWindowInfoEXT*);
void* NXPL_CreateNativeWindowEXT(const NXPL_NativeWindowInfoEXT*);
void NXPL_DestroyNativeWindow(void*);
void NXPL_UpdateNativeWindowEXT(void*, NXPL_NativeWindowInfoEXT*);
}

namespace {
struct RendererHost { std::vector<int> clientFds; };
struct RendererBackend { int fd; NXPL_PlatformHandle platform; };
struct ViewBackend { wpe_view_backend* backend; int uiFd; int rendererFd; guint sourceId; };
struct RenderTarget { wpe_renderer_backend_egl_target* apiTarget; int fd; void* nativeWindow; NXPL_NativeWindowInfoEXT info; };
struct OffscreenTarget {};

static void* hostCreate() { return new RendererHost; }
static void hostDestroy(void* object)
{
    auto* host = static_cast<RendererHost*>(object);
    for (int fd : host->clientFds) close(fd);
    delete host;
}
static int hostCreateClient(void* object)
{
    int fds[2];
    if (socketpair(AF_UNIX, SOCK_SEQPACKET | SOCK_CLOEXEC, 0, fds) < 0) return -1;
    static_cast<RendererHost*>(object)->clientFds.push_back(fds[0]);
    return fds[1];
}
static void* eglCreate(int fd)
{
    // Vu+ requires the NxClient join used by its native EGL applications.
    const NEXUS_Error result = NxClient_Join(nullptr);
    if (result) {
        g_warning("NxClient_Join failed: %u", result);
        if (fd >= 0) close(fd);
        return nullptr;
    }
    NXPL_PlatformHandle platform = nullptr;
    NXPL_RegisterNexusDisplayPlatform(&platform, nullptr);
    if (!platform) {
        g_warning("NXPL_RegisterNexusDisplayPlatform returned no platform handle");
        NxClient_Uninit();
        if (fd >= 0) close(fd);
        return nullptr;
    }
    return new RendererBackend { fd, platform };
}
static void eglDestroy(void* object)
{
    auto* backend = static_cast<RendererBackend*>(object);
    if (backend->platform) {
        NXPL_UnregisterNexusDisplayPlatform(backend->platform);
        NxClient_Uninit();
    }
    if (backend->fd >= 0) close(backend->fd);
    delete backend;
}
static EGLNativeDisplayType eglNativeDisplay(void*) { return EGL_DEFAULT_DISPLAY; }
static uint32_t eglPlatform(void*) { return 0; }

static gboolean receiveFrame(gint fd, GIOCondition condition, gpointer data)
{
    auto* view = static_cast<ViewBackend*>(data);
    if (condition & (G_IO_HUP | G_IO_ERR)) { view->sourceId = 0; return G_SOURCE_REMOVE; }
    uint8_t message;
    ssize_t n = recv(fd, &message, sizeof(message), 0);
    if (n < 0 && errno == EINTR) return G_SOURCE_CONTINUE;
    if (n != 1) { view->sourceId = 0; return G_SOURCE_REMOVE; }
    wpe_view_backend_dispatch_frame_displayed(view->backend);
    (void)send(view->uiFd, &message, sizeof(message), MSG_NOSIGNAL);
    return G_SOURCE_CONTINUE;
}
static void* viewCreate(void*, wpe_view_backend* backend)
{
    int fds[2];
    if (socketpair(AF_UNIX, SOCK_SEQPACKET | SOCK_CLOEXEC, 0, fds) < 0) return nullptr;
    auto* view = new ViewBackend { backend, fds[0], fds[1], 0 };
    view->sourceId = g_unix_fd_add(view->uiFd, static_cast<GIOCondition>(G_IO_IN | G_IO_HUP | G_IO_ERR), receiveFrame, view);
    return view;
}
static void viewDestroy(void* object)
{
    auto* view = static_cast<ViewBackend*>(object);
    if (view->sourceId) g_source_remove(view->sourceId);
    close(view->uiFd); close(view->rendererFd); delete view;
}
static void viewInitialize(void*) {}
static int viewGetRendererHostFd(void* object) { return dup(static_cast<ViewBackend*>(object)->rendererFd); }

static void* targetCreate(wpe_renderer_backend_egl_target* apiTarget, int fd)
{
    auto* target = new RenderTarget { apiTarget, fd, nullptr, {} };
    NXPL_GetDefaultNativeWindowInfoEXT(&target->info);
    return target;
}
static void targetDestroy(void* object)
{
    auto* target = static_cast<RenderTarget*>(object);
    if (target->nativeWindow) NXPL_DestroyNativeWindow(target->nativeWindow);
    if (target->fd >= 0) close(target->fd);
    delete target;
}
static void targetInitialize(void* object, void* backendObject, uint32_t width, uint32_t height)
{
    auto* target = static_cast<RenderTarget*>(object);
    if (!backendObject) {
        g_warning("Cannot initialize Nexus render target: backend initialization failed");
        return;
    }
    target->info.x = target->info.y = 0;
    target->info.width = width; target->info.height = height;
    target->info.stretch = false;
    target->info.clientID = 0;
    target->info.zOrder = 0;
    if (target->nativeWindow)
        NXPL_UpdateNativeWindowEXT(target->nativeWindow, &target->info);
    else {
        target->nativeWindow = NXPL_CreateNativeWindowEXT(&target->info);
    }
    if (!target->nativeWindow) {
        g_warning("NXPL_CreateNativeWindowEXT failed for %ux%u", width, height);
        return;
    }
}
static EGLNativeWindowType targetNativeWindow(void* object)
{
    return reinterpret_cast<EGLNativeWindowType>(static_cast<RenderTarget*>(object)->nativeWindow);
}
static void targetResize(void* object, uint32_t width, uint32_t height)
{
    auto* target = static_cast<RenderTarget*>(object);
    if (!target->nativeWindow || (target->info.width == width && target->info.height == height))
        return;
    target->info.width = width;
    target->info.height = height;
    NXPL_UpdateNativeWindowEXT(target->nativeWindow, &target->info);
}
static void targetFrameWillRender(void*) {}
static void targetFrameRendered(void* object)
{
    auto* target = static_cast<RenderTarget*>(object);
    uint8_t message = 1;
    if (send(target->fd, &message, sizeof(message), MSG_NOSIGNAL) != 1) return;
    for (;;) {
        ssize_t n = recv(target->fd, &message, sizeof(message), 0);
        if (n == 1) { wpe_renderer_backend_egl_target_dispatch_frame_complete(target->apiTarget); return; }
        if (n < 0 && errno == EINTR) continue;
        return;
    }
}
static void targetDeinitialize(void* object)
{
    auto* target = static_cast<RenderTarget*>(object);

    if (target->nativeWindow) {
        NXPL_DestroyNativeWindow(target->nativeWindow);
        target->nativeWindow = nullptr;
    }
}

static void* offscreenCreate() { return new OffscreenTarget; }
static void offscreenDestroy(void* object) { delete static_cast<OffscreenTarget*>(object); }
static void offscreenInitialize(void*, void*) {}
static EGLNativeWindowType offscreenNativeWindow(void*) { return static_cast<EGLNativeWindowType>(0); }

static const wpe_renderer_host_interface hostInterface = { hostCreate, hostDestroy, hostCreateClient, nullptr, nullptr, nullptr, nullptr };
static const wpe_renderer_backend_egl_interface eglInterface = { eglCreate, eglDestroy, eglNativeDisplay, eglPlatform, nullptr, nullptr, nullptr };
static const wpe_renderer_backend_egl_target_interface targetInterface = { targetCreate, targetDestroy, targetInitialize, targetNativeWindow, targetResize, targetFrameWillRender, targetFrameRendered, targetDeinitialize, nullptr, nullptr, nullptr };
static const wpe_renderer_backend_egl_offscreen_target_interface offscreenInterface = { offscreenCreate, offscreenDestroy, offscreenInitialize, offscreenNativeWindow, nullptr, nullptr, nullptr, nullptr };
static const wpe_view_backend_interface viewInterface = { viewCreate, viewDestroy, viewInitialize, viewGetRendererHostFd, nullptr, nullptr, nullptr, nullptr };

static void* loadObject(const char* name)
{
    if (!std::strcmp(name, "_wpe_renderer_host_interface")) return const_cast<wpe_renderer_host_interface*>(&hostInterface);
    if (!std::strcmp(name, "_wpe_renderer_backend_egl_interface")) return const_cast<wpe_renderer_backend_egl_interface*>(&eglInterface);
    if (!std::strcmp(name, "_wpe_renderer_backend_egl_target_interface")) return const_cast<wpe_renderer_backend_egl_target_interface*>(&targetInterface);
    if (!std::strcmp(name, "_wpe_renderer_backend_egl_offscreen_target_interface")) return const_cast<wpe_renderer_backend_egl_offscreen_target_interface*>(&offscreenInterface);
    if (!std::strcmp(name, "_wpe_view_backend_interface")) return const_cast<wpe_view_backend_interface*>(&viewInterface);
    return nullptr;
}
}

extern "C" __attribute__((visibility("default"))) const wpe_loader_interface _wpe_loader_interface = { loadObject, nullptr, nullptr, nullptr, nullptr };
