#include <wpe/wpe-egl.h>
#include <EGL/egl.h>
#include <GLES2/gl2.h>

#include <sys/socket.h>
#include <unistd.h>

#include <atomic>
#include <cerrno>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <thread>

namespace {

struct FrameAcknowledger {
    explicit FrameAcknowledger(int descriptor)
        : fd(descriptor)
    {
    }

    int fd;
    std::atomic<bool> failed { false };
    std::atomic<unsigned> frames { 0 };
};

void acknowledgeFrames(FrameAcknowledger& acknowledger)
{
    uint8_t message;
    for (;;) {
        const ssize_t received = recv(acknowledger.fd, &message, sizeof(message), 0);
        if (received < 0 && errno == EINTR)
            continue;
        if (received != 1)
            return;
        if (send(acknowledger.fd, &message, sizeof(message), MSG_NOSIGNAL) != 1) {
            acknowledger.failed = true;
            return;
        }
        ++acknowledger.frames;
    }
}

void frameComplete(void* data)
{
    ++*static_cast<std::atomic<unsigned>*>(data);
}

bool drawTestPattern(unsigned width, unsigned height, unsigned phase)
{
    const int halfWidth = static_cast<int>(width / 2);
    const int halfHeight = static_cast<int>(height / 2);
    const GLfloat colors[4][3] = {
        { 1.0f, phase ? 0.1f : 0.0f, 0.0f },
        { 0.0f, 1.0f, phase ? 0.1f : 0.0f },
        { 0.0f, phase ? 0.1f : 0.0f, 1.0f },
        { 1.0f, 1.0f, phase ? 1.0f : 0.0f },
    };
    const GLint rectangles[4][4] = {
        { 0, halfHeight, halfWidth, static_cast<int>(height) - halfHeight },
        { halfWidth, halfHeight, static_cast<int>(width) - halfWidth, static_cast<int>(height) - halfHeight },
        { 0, 0, halfWidth, halfHeight },
        { halfWidth, 0, static_cast<int>(width) - halfWidth, halfHeight },
    };

    glEnable(GL_SCISSOR_TEST);
    for (unsigned i = 0; i < 4; ++i) {
        glScissor(rectangles[i][0], rectangles[i][1], rectangles[i][2], rectangles[i][3]);
        glClearColor(colors[i][0], colors[i][1], colors[i][2], 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
    }
    glDisable(GL_SCISSOR_TEST);
    return glGetError() == GL_NO_ERROR;
}

} // namespace

int main(int argc, char** argv)
{
    const char* backendName = argc > 1 ? argv[1] : WPE_GPU_TEST_DEFAULT;
    unsigned seconds = 20;
    if (argc > 2) {
        char* end = nullptr;
        errno = 0;
        const unsigned long parsed = std::strtoul(argv[2], &end, 10);
        if (errno || !end || *end || parsed < 1 || parsed > 120) {
            std::fprintf(stderr, "Usage: %s [hi-mali|v3d-nxpl|v3d-nexus] [seconds (1-120)]\n", argv[0]);
            return 2;
        }
        seconds = static_cast<unsigned>(parsed);
    }
    if (argc > 3) {
        std::fprintf(stderr, "Usage: %s [hi-mali|v3d-nxpl|v3d-nexus] [seconds (1-120)]\n", argv[0]);
        return 2;
    }

    const char* library = nullptr;
    if (!std::strcmp(backendName, "hi-mali"))
        library = "libWPEBackend-hi-mali-1.0.so.1";
    else if (!std::strcmp(backendName, "v3d-nxpl"))
        library = "libWPEBackend-v3d-nxpl-1.0.so.1";
    else if (!std::strcmp(backendName, "v3d-nexus"))
        library = "libWPEBackend-v3d-nexus-1.0.so.1";
    else {
        std::fprintf(stderr, "Unknown backend: %s\n", backendName);
        return 2;
    }

    if (!wpe_loader_init(library)) {
        std::fprintf(stderr, "Could not load WPE backend %s\n", library);
        return 1;
    }
    std::fprintf(stderr, "Loaded backend: %s\n", library);

    int rendererFds[2] = { -1, -1 };
    if (socketpair(AF_UNIX, SOCK_SEQPACKET | SOCK_CLOEXEC, 0, rendererFds) < 0) {
        std::perror("renderer socketpair");
        return 1;
    }
    auto* renderer = wpe_renderer_backend_egl_create(rendererFds[0]);
    rendererFds[0] = -1; // Owned by the backend after create succeeds or fails.
    close(rendererFds[1]);
    if (!renderer) {
        std::fprintf(stderr, "WPE EGL backend initialization failed\n");
        return 1;
    }
    std::fprintf(stderr, "Initialized WPE EGL renderer backend\n");

    int targetFds[2] = { -1, -1 };
    if (socketpair(AF_UNIX, SOCK_SEQPACKET | SOCK_CLOEXEC, 0, targetFds) < 0) {
        std::perror("target socketpair");
        wpe_renderer_backend_egl_destroy(renderer);
        return 1;
    }
    auto* target = wpe_renderer_backend_egl_target_create(targetFds[0]);
    targetFds[0] = -1;
    if (!target) {
        std::fprintf(stderr, "WPE EGL target creation failed\n");
        close(targetFds[1]);
        wpe_renderer_backend_egl_destroy(renderer);
        return 1;
    }
    std::fprintf(stderr, "Created WPE EGL render target\n");

    FrameAcknowledger acknowledger { targetFds[1] };
    std::thread ackThread(acknowledgeFrames, std::ref(acknowledger));
    std::atomic<unsigned> completedFrames { 0 };
    const wpe_renderer_backend_egl_target_client client = { frameComplete, nullptr, nullptr, nullptr, nullptr };
    wpe_renderer_backend_egl_target_set_client(target, &client, &completedFrames);

    constexpr unsigned width = 1920;
    constexpr unsigned height = 1080;
    wpe_renderer_backend_egl_target_initialize(target, renderer, width, height);
    const EGLNativeWindowType nativeWindow = wpe_renderer_backend_egl_target_get_native_window(target);
    std::fprintf(stderr, "Initialized target; native window=%p\n", reinterpret_cast<void*>(nativeWindow));
    if (!nativeWindow) {
        std::fprintf(stderr, "WPE backend did not create an EGL native window\n");
        wpe_renderer_backend_egl_target_destroy(target);
        close(targetFds[1]);
        ackThread.join();
        wpe_renderer_backend_egl_destroy(renderer);
        return 1;
    }

    EGLDisplay display = eglGetDisplay(wpe_renderer_backend_egl_get_native_display(renderer));
    std::fprintf(stderr, "eglGetDisplay returned %p\n", reinterpret_cast<void*>(display));
    EGLint major = 0, minor = 0;
    if (display == EGL_NO_DISPLAY || !eglInitialize(display, &major, &minor)) {
        std::fprintf(stderr, "eglInitialize failed: 0x%04x\n", eglGetError());
        wpe_renderer_backend_egl_target_destroy(target);
        close(targetFds[1]);
        ackThread.join();
        wpe_renderer_backend_egl_destroy(renderer);
        return 1;
    }
    std::fprintf(stderr, "Initialized EGL %d.%d\n", major, minor);

    const EGLint configAttributes[] = {
        EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT,
        EGL_RED_SIZE, 8,
        EGL_GREEN_SIZE, 8,
        EGL_BLUE_SIZE, 8,
        EGL_NONE,
    };
    EGLConfig config = nullptr;
    EGLint configCount = 0;
    if (!eglChooseConfig(display, configAttributes, &config, 1, &configCount) || !configCount || !eglBindAPI(EGL_OPENGL_ES_API)) {
        std::fprintf(stderr, "No usable GLES2 EGL window config: 0x%04x\n", eglGetError());
        eglTerminate(display);
        wpe_renderer_backend_egl_target_destroy(target);
        close(targetFds[1]);
        ackThread.join();
        wpe_renderer_backend_egl_destroy(renderer);
        return 1;
    }
    std::fprintf(stderr, "Selected EGL config\n");

    const EGLint contextAttributes[] = { EGL_CONTEXT_CLIENT_VERSION, 2, EGL_NONE };
    EGLContext context = eglCreateContext(display, config, EGL_NO_CONTEXT, contextAttributes);
    EGLSurface surface = context == EGL_NO_CONTEXT ? EGL_NO_SURFACE : eglCreateWindowSurface(display, config, nativeWindow, nullptr);
    if (context == EGL_NO_CONTEXT || surface == EGL_NO_SURFACE || !eglMakeCurrent(display, surface, surface, context)) {
        std::fprintf(stderr, "EGL context/surface setup failed: 0x%04x\n", eglGetError());
        if (surface != EGL_NO_SURFACE) eglDestroySurface(display, surface);
        if (context != EGL_NO_CONTEXT) eglDestroyContext(display, context);
        eglTerminate(display);
        wpe_renderer_backend_egl_target_destroy(target);
        close(targetFds[1]);
        ackThread.join();
        wpe_renderer_backend_egl_destroy(renderer);
        return 1;
    }
    std::fprintf(stderr, "Created GLES2 context and window surface\n");

    std::printf("WPE backend %s: showing four color panels on the TV for %u seconds\n", backendName, seconds);
    std::fflush(stdout);
    eglSwapInterval(display, 1);
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(seconds);
    unsigned phase = 0;
    auto nextPhase = std::chrono::steady_clock::now();
    bool renderOK = true;
    while (std::chrono::steady_clock::now() < deadline) {
        const auto now = std::chrono::steady_clock::now();
        if (now >= nextPhase) {
            phase ^= 1;
            nextPhase = now + std::chrono::seconds(1);
        }
        wpe_renderer_backend_egl_target_frame_will_render(target);
        renderOK = drawTestPattern(width, height, phase);
        if (!renderOK || !eglSwapBuffers(display, surface)) {
            std::fprintf(stderr, "GLES draw/EGL swap failed: GL=0x%04x EGL=0x%04x\n", glGetError(), eglGetError());
            renderOK = false;
            break;
        }
        wpe_renderer_backend_egl_target_frame_rendered(target);
        std::this_thread::sleep_for(std::chrono::milliseconds(250));
    }

    eglMakeCurrent(display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    eglDestroySurface(display, surface);
    eglDestroyContext(display, context);
    eglTerminate(display);
    wpe_renderer_backend_egl_target_deinitialize(target);
    wpe_renderer_backend_egl_target_destroy(target);
    close(targetFds[1]);
    ackThread.join();
    wpe_renderer_backend_egl_destroy(renderer);

    const unsigned frames = completedFrames.load();
    const unsigned acknowledgements = acknowledger.frames.load();
    const bool success = renderOK && frames && frames == acknowledgements && !acknowledger.failed;
    std::printf("%s: frames=%u, acknowledgements=%u\n", success ? "PASS" : "FAIL", frames, acknowledgements);
    return success ? 0 : 1;
}
