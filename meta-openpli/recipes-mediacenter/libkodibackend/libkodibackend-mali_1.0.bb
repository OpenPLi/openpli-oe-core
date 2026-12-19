SUMMARY = "Kodi native window backend for HiSilicon Mali GPUs"
LICENSE = "GPL-2.0-or-later"
PACKAGE_ARCH = "${MACHINE_ARCH}"
DEPENDS = "virtual/egl virtual/libgles2"
RDEPENDS:${PN} = "libEGL.so libGLESv2.so"

LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/GPL-2.0-or-later;md5=fed54355545ffd980b814dab4a3b312c"
SRC_URI = "file://KodiBackend.h file://mali.c"
S = "${UNPACKDIR}"
FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

PR = "r2"

do_compile() {
    ${CC} ${CPPFLAGS} ${CFLAGS} ${LDFLAGS} -fPIC -shared \
        -Wl,-soname,libKodiBackend.so mali.c -o libKodiBackend.so
}

do_install() {
    install -D -m 0755 libKodiBackend.so ${D}${libdir}/kodi/system/egl/libKodiBackend.so
    install -D -m 0644 KodiBackend.h ${D}${includedir}/kodi/KodiBackend.h
}

FILES:${PN} = "${libdir}/kodi/system/egl/libKodiBackend.so"
INSANE_SKIP:${PN} += "dev-so"
