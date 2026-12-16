#include <wpe/webkit.h>
#include <wpe/wpe.h>
#include <glib-unix.h>

#include <csignal>
#include <cstring>

namespace {

struct ViewSize {
    guint width;
    guint height;
};

ViewSize nexusViewSize()
{
    ViewSize size { 1280, 720 };
    gchar* mode = nullptr;
    if (!g_file_get_contents("/proc/stb/video/videomode", &mode, nullptr, nullptr))
        return size;

    if (g_str_has_prefix(mode, "2160p"))
        size = { 3840, 2160 };
    else if (g_str_has_prefix(mode, "1080"))
        size = { 1920, 1080 };
    else if (g_str_has_prefix(mode, "576") || g_str_has_prefix(mode, "pal"))
        size = { 720, 576 };
    else if (g_str_has_prefix(mode, "480") || g_str_has_prefix(mode, "ntsc"))
        size = { 720, 480 };
    g_free(mode);
    return size;
}

struct Demo {
    GMainLoop* loop;
    unsigned ticks = 0;
    unsigned frames = 0;
    bool loaded = false;
    bool failed = false;
};

void onLoadChanged(WebKitWebView*, WebKitLoadEvent event, gpointer data)
{
    if (event == WEBKIT_LOAD_FINISHED)
        static_cast<Demo*>(data)->loaded = true;
}

gboolean onLoadFailed(WebKitWebView*, WebKitLoadEvent, const gchar*, GError* error, gpointer data)
{
    auto& demo = *static_cast<Demo*>(data);
    g_printerr("Page load failed: %s\n", error->message);
    demo.failed = true;
    g_main_loop_quit(demo.loop);
    return TRUE;
}

void onWebProcessTerminated(WebKitWebView*, WebKitWebProcessTerminationReason reason, gpointer data)
{
    auto& demo = *static_cast<Demo*>(data);
    g_printerr("Web process terminated: %d\n", static_cast<int>(reason));
    demo.failed = true;
    g_main_loop_quit(demo.loop);
}

void onTitleChanged(WebKitWebView* view, GParamSpec*, gpointer data)
{
    const char* title = webkit_web_view_get_title(view);
    if (title && g_str_has_prefix(title, "WPE backend tick "))
        ++static_cast<Demo*>(data)->ticks;
}

void onFrameDisplayed(WebKitWebView*, gpointer data)
{
    auto& demo = *static_cast<Demo*>(data);
    if (demo.loaded && demo.ticks)
        ++demo.frames;
}

gboolean stop(gpointer data)
{
    g_main_loop_quit(static_cast<Demo*>(data)->loop);
    return G_SOURCE_CONTINUE;
}

} // namespace

int main(int argc, char** argv)
{
    const char* backend = argc > 1 ? argv[1] : WPE_DEMO_DEFAULT;
    const char* library = nullptr;
    if (std::strcmp(backend, "hi-mali") == 0)
        library = "libWPEBackend-hi-mali-1.0.so.1";
    else if (std::strcmp(backend, "v3d-nxpl") == 0)
        library = "libWPEBackend-v3d-nxpl-1.0.so.1";
    else if (std::strcmp(backend, "v3d-nexus") == 0)
        library = "libWPEBackend-v3d-nexus-1.0.so.1";

    guint64 seconds = 20;
    if (!library || argc > 4 ||
        (argc > 2 && !g_ascii_string_to_unsigned(argv[2], 10, 2, 120, &seconds, nullptr))) {
        g_printerr("Usage: %s [hi-mali|v3d-nxpl|v3d-nexus] [seconds (2–120)] [local HTML file]\n", argv[0]);
        return 2;
    }
    const char* page = argc > 3 ? argv[3] : WPE_DEMO_PAGE;
    gchar* absolutePage = g_canonicalize_filename(page, nullptr);
    gchar* uri = g_filename_to_uri(absolutePage, nullptr, nullptr);
    g_free(absolutePage);
    if (!uri)
        return 2;

    g_print("WPE WebKit %u.%u.%u, backend %s\n", webkit_get_major_version(),
        webkit_get_minor_version(), webkit_get_micro_version(), library);
    if (!wpe_loader_init(library)) {
        g_printerr("Could not load WPE backend %s\n", library);
        g_free(uri);
        return 1;
    }
    auto* backendView = wpe_view_backend_create();
    if (!backendView) {
        g_printerr("Could not create the WPE view backend\n");
        g_free(uri);
        return 1;
    }
    auto* view = webkit_web_view_new(webkit_web_view_backend_new(backendView, nullptr, nullptr));
    if (!view) {
        g_printerr("Could not create the WebKit view\n");
        g_free(uri);
        return 1;
    }
    WebKitColor background {};
    if (webkit_color_parse(&background, "#10283f"))
        webkit_web_view_set_background_color(view, &background);

    const bool isNexus = std::strcmp(backend, "v3d-nexus") == 0;
    const bool disableSkiaComposition = isNexus || std::strcmp(backend, "hi-mali") == 0;
    if (disableSkiaComposition) {
        // The Hi-Mali and Solo4K EGL drivers cannot initialize Skia's GPU compositor.
        auto* features = webkit_settings_get_all_features();
        auto* settings = webkit_web_view_get_settings(view);
        if (auto* feature = webkit_feature_list_find(features, "UseSkiaForComposition"))
            webkit_settings_set_feature_enabled(settings, feature, FALSE);
        // The TextureMapper path can leave stale pixels when a backend does not preserve
        // the contents outside the damaged region across buffer swaps.
        if (auto* feature = webkit_feature_list_find(features, "UseDamagingInformationForCompositing"))
            webkit_settings_set_feature_enabled(settings, feature, FALSE);
        webkit_feature_list_unref(features);
    }
    Demo demo { g_main_loop_new(nullptr, FALSE) };
    g_signal_connect(view, "load-changed", G_CALLBACK(onLoadChanged), &demo);
    g_signal_connect(view, "load-failed", G_CALLBACK(onLoadFailed), &demo);
    g_signal_connect(view, "notify::title", G_CALLBACK(onTitleChanged), &demo);
    g_signal_connect(view, "web-process-terminated", G_CALLBACK(onWebProcessTerminated), &demo);
    const guint callback = webkit_web_view_add_frame_displayed_callback(view, onFrameDisplayed, &demo, nullptr);
    const ViewSize size = isNexus ? nexusViewSize() : ViewSize { 1920, 1080 };
    g_print("WPE viewport: %ux%u\n", size.width, size.height);
    wpe_view_backend_dispatch_set_size(backendView, size.width, size.height);
    wpe_view_backend_add_activity_state(backendView,
        wpe_view_activity_state_visible | wpe_view_activity_state_focused |
        wpe_view_activity_state_in_window);
    const guint timer = g_timeout_add(static_cast<guint>(seconds * 1000), stop, &demo);
    const guint interrupted = g_unix_signal_add(SIGINT, stop, &demo);
    const guint terminated = g_unix_signal_add(SIGTERM, stop, &demo);
    webkit_web_view_load_uri(view, uri);
    g_free(uri);
    g_main_loop_run(demo.loop);
    g_source_remove(timer);
    g_source_remove(interrupted);
    g_source_remove(terminated);
    webkit_web_view_remove_frame_displayed_callback(view, callback);
    g_object_unref(view);
    g_main_loop_unref(demo.loop);

    const bool success = !demo.failed && demo.loaded && demo.ticks >= 2 && demo.frames >= 2;
    g_print("%s: loaded=%s, JavaScript updates=%u, displayed frames=%u\n",
        success ? "PASS" : "FAIL", demo.loaded ? "yes" : "no", demo.ticks, demo.frames);
    return success ? 0 : 1;
}
