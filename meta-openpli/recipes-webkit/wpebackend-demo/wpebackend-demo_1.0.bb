SUMMARY = "Local WebKit rendering demo for receiver WPE backends"
LICENSE = "MIT"
PR = "r1"
PR:append = ".0"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

SRC_URI = "file://CMakeLists.txt file://main.cpp file://gpu-test.cpp file://demo.html"
S = "${UNPACKDIR}"

DEPENDS = "wpewebkit libwpe glib-2.0 virtual/wpebackend virtual/egl virtual/libgles2"
WPE_DEMO_BACKEND = "wpebackend-${GPU_BACKEND}"

# The selected machine provider supplies the development files at build time.
# Runtime file dependencies use the EGL/GLES SONAME aliases shared by the GPU
# driver packages, so this recipe does not need a per-machine driver name.
RDEPENDS:${PN} = "virtual-wpebackend libEGL.so libGLESv2.so libEGL.so.1 libGLESv2.so.2"

inherit cmake pkgconfig

EXTRA_OECMAKE = "-DWPE_DEMO_BACKEND=${WPE_DEMO_BACKEND}"
FILES:${PN} += "${datadir}/wpebackend-demo"

# These names are GPU-family tokens in MACHINEOVERRIDES, not model names.
COMPATIBLE_MACHINE = "^(hi-mali|v3d-nxpl|v3d-nexus)$"
PACKAGE_ARCH = "${MACHINE_ARCH}"
