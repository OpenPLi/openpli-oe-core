SUMMARY = "libgles for ${SOC_FAMILY}"
SECTION = "base"
PRIORITY = "required"
LICENSE = "CLOSED"
PACKAGE_ARCH = "${MACHINE_ARCH}"

DEPENDS = "mesa"
PR = "r1-${SRCDATE}"

PROVIDES = "virtual/libgles1 virtual/libgles2 virtual/egl"
RPROVIDES:${PN} = "virtual-libgles1 virtual-libgles2 libgles2 virtual-egl libEGL.so.1 libEGL.so libGLESv2.so.2 libGLESv2.so libmali.so"

SRC_URI = "http://downloads.openpli.org/archive/qviart/hisi3798mv200-opengl-${SRCDATE}.tar.gz"

S = "${UNPACKDIR}/usr"

do_configure() {
}

do_compile() {
}

do_install() {
    install -d ${D}${libdir}
    install -m 0755 ${S}/lib/libmali.so ${D}${libdir}/libMali.so
    ln -s libMali.so ${D}${libdir}/libGLESv2.so.2.0
    ln -s libMali.so ${D}${libdir}/libmali.so
    ln -s libGLESv2.so.2.0 ${D}${libdir}/libGLESv2.so.2
    ln -s libGLESv2.so.2 ${D}${libdir}/libGLESv2.so
    ln -s libMali.so ${D}${libdir}/libGLESv1_CM.so.1.1
    ln -s libGLESv1_CM.so.1.1 ${D}${libdir}/libGLESv1_CM.so.1
    ln -s libGLESv1_CM.so.1 ${D}${libdir}/libGLESv1_CM.so
    ln -s libMali.so ${D}${libdir}/libEGL.so.1.4
    ln -s libEGL.so.1.4 ${D}${libdir}/libEGL.so.1
    ln -s libEGL.so.1 ${D}${libdir}/libEGL.so
    install -d ${D}/${includedir}
    install -m 0644 ${S}/include/hi_dbe.h ${D}${includedir}/
}

FILES:${PN} = "/usr/lib/*"
FILES:${PN}-dev = "/usr/include/*"

INSANE_SKIP += "already-stripped dev-so ldflags 32bit-time"

# The vendor driver replaces Mesa's generic runtime package names for
# EGL/GLES; WPE WebKit depends on the libgles2 alias.
RREPLACES:${PN} = "libegl libegl1 libgles1 libglesv1-cm1 libgles2 libglesv2-2 libgbm"
RPROVIDES:${PN} += "libegl libegl1 libgles1 libglesv1-cm1 libgles2 libglesv2-2 libgbm"
RCONFLICTS:${PN} = "libegl libegl1 libgles1 libglesv1-cm1 libgles2 libglesv2-2 libgbm"
