FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI:append = " file://0002-libpas-support-32bit-pair.patch file://0003-sequence-locked-use-lock-free-word-size.patch"

PACKAGE_ARCH = "${MACHINE_ARCH}"
PACKAGECONFIG:remove = "gbm wpe-platform-drm mediasource mediastream video webaudio"

# Highway/libjxl and WebKit's JIT are unsupported on MIPS; WebKit uses its
# C-loop interpreter there.
PACKAGECONFIG:remove:mipsarch = "jpegxl jit"

# This target uses the vendor EGL/GLES backend; it has no GBM/DRM platform.
# Disable these explicitly as well as removing the corresponding PACKAGECONFIG
# options, so WebKit does not compile its GBM graphics-buffer code.
EXTRA_OECMAKE:append = " -DUSE_GBM=OFF -DENABLE_WPE_PLATFORM_DRM=OFF -DUSE_GSTREAMER=OFF"

# Generic WPE DMA-BUF handling uses DRM_FORMAT_* definitions even without the
# DRM display backend, so keep libdrm available to the build.
DEPENDS:append = " libdrm virtual/wpebackend"

PACKAGECONFIG:append = " encryptedmedia"
PACKAGECONFIG[gst_gl] = "-DUSE_GSTREAMER_GL=ON,-DUSE_GSTREAMER_GL=OFF,gstreamer1.0-plugins-base"

# These hardware backends provide EGL/GLES through their vendor drivers while
# OpenPLi keeps the generic distro opengl feature disabled.
REQUIRED_DISTRO_FEATURES = ""

# Some EGL platform header otherwise includes Xlib
CFLAGS:append:v3d-nexus = " -DBROADCOM_PLATFORM"
CXXFLAGS:append:v3d-nexus = " -DBROADCOM_PLATFORM"

