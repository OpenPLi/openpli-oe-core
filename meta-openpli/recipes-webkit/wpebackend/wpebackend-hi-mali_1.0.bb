SUMMARY = "HiSilicon Mali backend for WPE WebKit"
DESCRIPTION = "Independent libwpe EGL backend for HiSilicon Mali receivers."
LICENSE = "MIT"
PR = "r1"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

SRC_URI = "file://CMakeLists.txt file://wpebackend-hi-mali.cpp"
S = "${UNPACKDIR}"
FILESEXTRAPATHS:prepend := "${THISDIR}/files/wpebackend-hi-mali:"

DEPENDS = "libwpe glib-2.0 "
PROVIDES += "virtual/wpebackend"
RPROVIDES:${PN} += "virtual-wpebackend"
RPROVIDES:${PN} += "wpebackend-hi-mali"

inherit cmake pkgconfig

EXTRA_OECMAKE += "-DCMAKE_BUILD_TYPE=Release"
FILES:${PN} += "${libdir}/libWPEBackend-hi-mali-1.0.so ${libdir}/libWPEBackend-hi-mali-1.0.so.*"
FILES:${PN}-dev = "${includedir} ${libdir}/pkgconfig"
INSANE_SKIP:${PN} += "dev-so"

# These names are GPU-family tokens in MACHINEOVERRIDES, not model names.
COMPATIBLE_MACHINE = "^(hi-mali)$"
PACKAGE_ARCH = "${MACHINE_ARCH}"
