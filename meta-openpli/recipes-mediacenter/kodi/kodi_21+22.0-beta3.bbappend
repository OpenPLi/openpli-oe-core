# Add the shared Linux EGL backend and STB remote input support.
FILESEXTRAPATHS:prepend := "${THISDIR}/files:"
PR:append = ".1"
SRC_URI:append = " \
    file://0001-stb-runtime-linux-egl.patch \
    file://0002-stb-linux-remote-input.patch \
    file://0003-stb-kodi-power-exits-to-enigma2.patch \
    file://0004-native-texturepacker-cross-build.patch \
    file://0005-native-stbplayer-hw-codec.patch \
    "

SRC_URI:append:hi-mali = " \
    file://0006-preload-hisilicon-runtime.patch \
    file://0007-stb-estuary-splash.patch \
    file://0008-mali-gles-video-clip-depth.patch \
    "

SRC_URI:append:v3d-nexus = " file://0009-vuplus-alsa-pcm-autostart.patch"
CXXFLAGS:append:v3d-nexus = " -DKODI_VUPLUS_ALSA_PCM"

KODI_BACKEND_PACKAGE = "${@{'hi-mali': 'libkodibackend-mali', 'v3d-nxpl': 'libkodibackend-v3d-nxpl', 'v3d-nexus': 'libkodibackend-v3d-nexus'}.get(d.getVar('GPU_BACKEND'), '')}"

DEPENDS:append = " ${KODI_BACKEND_PACKAGE}"
RDEPENDS:${PN}:append = " ${KODI_BACKEND_PACKAGE} libGLESv2.so alsa-state"

# Build Kodi's optional STB hardware-video adapter for machines selecting a
# libstbplayer provider. Each machine selects one provider and matching runtime.
DEPENDS:append:bcm-dvb = " virtual/kodibackend"
DEPENDS:append:hisi-dvb = " virtual/kodibackend"

RDEPENDS:${PN}:append:bcm-dvb = " libstbplayer-bcm-dvb"
RDEPENDS:${PN}:append:hisi-dvb = " libstbplayer-hisi-dvb"

EXTRA_OECMAKE:append:bcm-dvb = " -DSTBP_KODI_BACKEND=bcm-dvb"
EXTRA_OECMAKE:append:hisi-dvb = " -DSTBP_KODI_BACKEND=hisi-dvb"

REQUIRED_DISTRO_FEATURES = " "

# Kodi's windowing backend is `stb`; the patched CMake platform is `stb-universal`.
WINDOWSYSTEM ?= "stb-universal"

# The upstream recipe's sanity check only accepts gbm/wayland/x11. Keep its
# gbm token as a no-dependency compatibility marker; select STB in CMake below.
PACKAGECONFIG[gbm] = ",,"
PACKAGECONFIG[stb] = ",,virtual/egl libinput libxkbcommon udev"
PACKAGECONFIG:remove = "wayland x11 gl"
PACKAGECONFIG:append = " stb gles"
KODI_CORE_PLATFORM_NAME = "stb"

KODI_EGL_BACKEND = "${@{'hi-mali': 'mali', 'v3d-nxpl': 'v3d', 'v3d-nexus': 'v3d'}.get(d.getVar('GPU_BACKEND'), '')}"
EXTRA_OECMAKE:append = " -DWITH_PLATFORM=${WINDOWSYSTEM} -DKODI_EGL_BACKEND=${KODI_EGL_BACKEND} -DINTERNAL_TEXTUREPACKER_INSTALLABLE=OFF"
