SUMMARY = "Broadcom V3D NXPL backend for WPE WebKit"
DESCRIPTION = "Independent libwpe EGL backend using the Broadcom NXPL native window API."
LICENSE = "MIT"
PR = "r2"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

SRC_URI = "file://CMakeLists.txt file://wpebackend-v3d-nxpl.cpp"
S = "${UNPACKDIR}"
FILESEXTRAPATHS:prepend := "${THISDIR}/files/wpebackend-v3d-nxpl:"

DEPENDS = "libwpe glib-2.0 virtual/egl virtual/libgles2"
# The selected machine provider supplies the development files at build time.
# Runtime file dependencies use the EGL/GLES SONAME aliases shared by the GPU
# driver packages, so this recipe does not need a per-machine driver name.
RDEPENDS:${PN} = "libEGL.so libGLESv2.so libv3ddriver.so libnxpl.so libnexus.so"
PROVIDES += "virtual/wpebackend"
RPROVIDES:${PN} += "virtual-wpebackend"

inherit cmake pkgconfig

FILES:${PN} += "${libdir}/libWPEBackend-v3d-nxpl-1.0.so ${libdir}/libWPEBackend-v3d-nxpl-1.0.so.*"
INSANE_SKIP:${PN} += "dev-so"

# These names are GPU-family tokens in MACHINEOVERRIDES, not model names.
COMPATIBLE_MACHINE = "^(v3d-nxpl)$"
PACKAGE_ARCH = "${MACHINE_ARCH}"
