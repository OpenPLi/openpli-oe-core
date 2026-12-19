#include <wpe/wpe-egl.h>
#include <glib-unix.h>

#include <sys/socket.h>
#include <unistd.h>
#include <cerrno>
#include <cstdint>
#include <cstring>
#include <vector>

namespace {

struct RendererHost { std::vector<int> clientFds; };
struct RendererBackend { int fd; };
struct ViewBackend {
    wpe_view_backend* backend;
    int uiFd;
    int rendererFd;
    guint sourceId;
};
struct RenderTarget {
    wpe_renderer_backend_egl_target* apiTarget;
    int fd;
    struct { uint16_t width; uint16_t height; } nativeWindow;
};
struct OffscreenTarget { };

static void* hostCreate() { return new RendererHost; }
static void hostDestroy(void* object)
{
    auto* host = static_cast<RendererHost*>(object);
    for (int fd : host->clientFds)
        close(fd);
    delete host;
}

// The renderer-host channel is a per-WebProcess lifetime channel. Frame
// completion uses a separate per-view socket, since a process can host views.
static int hostCreateClient(void* object)
{
    int fds[2];
    if (socketpair(AF_UNIX, SOCK_SEQPACKET | SOCK_CLOEXEC, 0, fds) < 0)
        return -1;
    static_cast<RendererHost*>(object)->clientFds.push_back(fds[0]);
    return fds[1];
}

static void* eglCreate(int fd)
{
    return new RendererBackend { fd };
}
static void eglDestroy(void* object)
{
    auto* backend = static_cast<RendererBackend*>(object);
    if (backend->fd >= 0)
        close(backend->fd);
    delete backend;
}
static EGLNativeDisplayType eglNativeDisplay(void*)
{
    // H8SE's Mali EGL implements EGL_DEFAULT_DISPLAY as a null native display.
    return static_cast<EGLNativeDisplayType>(0);
}
static uint32_t eglPlatform(void*) { return 0; }

static gboolean receiveFrame(gint fd, GIOCondition condition, gpointer data)
{
    auto* view = static_cast<ViewBackend*>(data);
    if (condition & (G_IO_HUP | G_IO_ERR)) {
        view->sourceId = 0;
        return G_SOURCE_REMOVE;
    }
    uint8_t message;
    ssize_t n = recv(fd, &message, sizeof(message), 0);
    if (n < 0 && errno == EINTR)
        return G_SOURCE_CONTINUE;
    if (n != 1) {
        view->sourceId = 0;
        return G_SOURCE_REMOVE;
    }

    wpe_view_backend_dispatch_frame_displayed(view->backend);
    // ACK is consumed by the renderer target, which then permits the next frame.
    (void)send(view->uiFd, &message, sizeof(message), MSG_NOSIGNAL);
    return G_SOURCE_CONTINUE;
}

static void* viewCreate(void*, wpe_view_backend* backend)
{
    int fds[2];
    if (socketpair(AF_UNIX, SOCK_SEQPACKET | SOCK_CLOEXEC, 0, fds) < 0)
        return nullptr;
    auto* view = new ViewBackend { backend, fds[0], fds[1], 0 };
    view->sourceId = g_unix_fd_add(view->uiFd, static_cast<GIOCondition>(G_IO_IN | G_IO_HUP | G_IO_ERR), receiveFrame, view);
    return view;
}
static void viewDestroy(void* object)
{
    auto* view = static_cast<ViewBackend*>(object);
    if (view->sourceId)
        g_source_remove(view->sourceId);
    close(view->uiFd);
    close(view->rendererFd);
    delete view;
}
static void viewInitialize(void*) { }
static int viewGetRendererHostFd(void* object)
{
    return dup(static_cast<ViewBackend*>(object)->rendererFd);
}

static void* targetCreate(wpe_renderer_backend_egl_target* apiTarget, int fd)
{
    return new RenderTarget { apiTarget, fd, { 0, 0 } };
}
static void targetDestroy(void* object)
{
    auto* target = static_cast<RenderTarget*>(object);
    if (target->fd >= 0)
        close(target->fd);
    delete target;
}
static void targetInitialize(void* object, void*, uint32_t width, uint32_t height)
{
    auto* target = static_cast<RenderTarget*>(object);
    target->nativeWindow.width = static_cast<uint16_t>(width);
    target->nativeWindow.height = static_cast<uint16_t>(height);
}
static EGLNativeWindowType targetNativeWindow(void* object)
{
    auto* target = static_cast<RenderTarget*>(object);
    return reinterpret_cast<EGLNativeWindowType>(&target->nativeWindow);
}
static void targetResize(void*, uint32_t, uint32_t) { }
static void targetFrameWillRender(void*) { }
static void targetFrameRendered(void* object)
{
    auto* target = static_cast<RenderTarget*>(object);
    uint8_t message = 1;
    if (send(target->fd, &message, sizeof(message), MSG_NOSIGNAL) != 1)
        return;

    // Keep one frame in flight. The UI process acknowledges after WebKit has
    // received its frame-displayed callback.
    for (;;) {
        ssize_t n = recv(target->fd, &message, sizeof(message), 0);
        if (n == 1) {
            wpe_renderer_backend_egl_target_dispatch_frame_complete(target->apiTarget);
            return;
        }
        if (n < 0 && errno == EINTR)
            continue;
        return;
    }
}
static void targetDeinitialize(void*) { }

static void* offscreenCreate() { return new OffscreenTarget; }
static void offscreenDestroy(void* object) { delete static_cast<OffscreenTarget*>(object); }
static void offscreenInitialize(void*, void*) { }
static EGLNativeWindowType offscreenNativeWindow(void*)
{
    // Null selects WebKit's pbuffer fallback (small WebKit integration patch).
    return static_cast<EGLNativeWindowType>(0);
}

static const wpe_renderer_host_interface hostInterface = {
    hostCreate, hostDestroy, hostCreateClient, nullptr, nullptr, nullptr, nullptr
};
static const wpe_renderer_backend_egl_interface eglInterface = {
    eglCreate, eglDestroy, eglNativeDisplay, eglPlatform, nullptr, nullptr, nullptr
};
static const wpe_renderer_backend_egl_target_interface targetInterface = {
    targetCreate, targetDestroy, targetInitialize, targetNativeWindow, targetResize,
    targetFrameWillRender, targetFrameRendered, targetDeinitialize,
    nullptr, nullptr, nullptr
};
static const wpe_renderer_backend_egl_offscreen_target_interface offscreenInterface = {
    offscreenCreate, offscreenDestroy, offscreenInitialize, offscreenNativeWindow,
    nullptr, nullptr, nullptr, nullptr
};
static const wpe_view_backend_interface viewInterface = {
    viewCreate, viewDestroy, viewInitialize, viewGetRendererHostFd,
    nullptr, nullptr, nullptr, nullptr
};

static void* loadObject(const char* name)
{
    if (!std::strcmp(name, "_wpe_renderer_host_interface")) return const_cast<wpe_renderer_host_interface*>(&hostInterface);
    if (!std::strcmp(name, "_wpe_renderer_backend_egl_interface")) return const_cast<wpe_renderer_backend_egl_interface*>(&eglInterface);
    if (!std::strcmp(name, "_wpe_renderer_backend_egl_target_interface")) return const_cast<wpe_renderer_backend_egl_target_interface*>(&targetInterface);
    if (!std::strcmp(name, "_wpe_renderer_backend_egl_offscreen_target_interface")) return const_cast<wpe_renderer_backend_egl_offscreen_target_interface*>(&offscreenInterface);
    if (!std::strcmp(name, "_wpe_view_backend_interface")) return const_cast<wpe_view_backend_interface*>(&viewInterface);
    return nullptr;
}

} // namespace

extern "C" __attribute__((visibility("default"))) const wpe_loader_interface _wpe_loader_interface = {
    loadObject, nullptr, nullptr, nullptr, nullptr
};
