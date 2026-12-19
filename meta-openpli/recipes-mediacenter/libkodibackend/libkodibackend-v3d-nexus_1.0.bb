SUMMARY = "Kodi native window backend for Broadcom V3D with Nexus"
DESCRIPTION = "Kodi runtime adapter using the Nexus and NXPL native-window APIs."
LICENSE = "GPL-2.0-or-later"
PACKAGE_ARCH = "${MACHINE_ARCH}"
DEPENDS = "virtual/egl virtual/libgles2"
# Vu+ 4K driver releases use either libdvb_client or libnxclient for the
# client API. Select the matching library and runtime packages per machine.
VUPLUS_CLIENT_LIBRARY = "${@'nxclient' if d.getVar('MACHINE') == 'vuduo4klite' else 'dvb_client'}"
VUPLUS_CLIENT_RUNTIME = "${@'libnxclient.so libnexus.so' if d.getVar('MACHINE') == 'vuduo4klite' else 'libdvb_base.so libdvb_client.so'}"
RDEPENDS:${PN} = "libEGL.so libGLESv2.so libnxpl.so libv3ddriver.so ${VUPLUS_CLIENT_RUNTIME}"

LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/GPL-2.0-or-later;md5=fed54355545ffd980b814dab4a3b312c"
SRC_URI = "file://KodiBackend.h file://v3d-nexus.c"
S = "${UNPACKDIR}"
FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

PR = "r1"

do_compile() {
    ${CC} ${CPPFLAGS} ${CFLAGS} ${LDFLAGS} -fPIC -shared \
        -Wl,-soname,libKodiBackend.so -Wl,--no-as-needed \
        v3d-nexus.c -lv3ddriver -lnxpl -l${VUPLUS_CLIENT_LIBRARY} -Wl,--as-needed -o libKodiBackend.so
}

do_install() {
    install -D -m 0755 libKodiBackend.so \
        ${D}${libdir}/kodi/system/egl/libKodiBackend.so
    install -D -m 0644 KodiBackend.h ${D}${includedir}/kodi/KodiBackend.h
}

FILES:${PN} = "${libdir}/kodi/system/egl/libKodiBackend.so"
INSANE_SKIP:${PN} += "dev-so"
