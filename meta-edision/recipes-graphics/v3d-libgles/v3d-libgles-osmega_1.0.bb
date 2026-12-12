DESCRIPTION = "GLES/EGL files for ${MACHINE}"
SECTION = "base"
PRIORITY = "required"
LICENSE = "CLOSED"
PACKAGE_ARCH = "${MACHINE_ARCH}"

DEPENDS = "mesa"

PROVIDES = "virtual/libgles2 virtual/egl"
RPROVIDES:${PN} = "virtual-libgles2 libgles2 virtual-egl libEGL.so.1 libEGL.so libGLESv2.so.2 libGLESv2.so libv3dplatform.so libv3ddriver.so"

COMPATIBLE_MACHINE = "osmega"
PR = "r2"

SRC_URI = "http://downloads.openpli.org/archive/edision/${BPN}-${PV}.tar.xz"

FILES_SOLIBSDEV = ""
FILES:${PN} += "${libdir}/lib*${SOLIBSDEV}"
INSANE_SKIP:${PN} = "ldflags dev-so"
INHIBIT_PACKAGE_STRIP = "1"
INHIBIT_SYSROOT_STRIP = "1"
INHIBIT_PACKAGE_DEBUG_SPLIT  = "1"

do_install() {
	install -m 0755 -d ${D}${libdir}
	oe_soinstall ${S}/lib/libv3dplatform.so.${PV} ${D}${libdir}
	oe_soinstall ${S}/lib/libv3ddriver.so.${PV} ${D}${libdir}
	ln -s libv3ddriver.so.${PV} ${D}${libdir}/libEGL.so
	ln -s libv3ddriver.so.${PV} ${D}${libdir}/libGLESv2.so
	ln -s libv3ddriver.so.${PV} ${D}${libdir}/libEGL.so.1
	ln -s libv3ddriver.so.${PV} ${D}${libdir}/libGLESv2.so.2
	install -m 0755 -d ${D}/${includedir}
	install -m 0644 ${S}/include/v3dplatform.h ${D}${includedir}
}

SRC_URI[md5sum] = "37f2f6cbfcfb94f290e2fef29ccbd0d8"
SRC_URI[sha256sum] = "b0bfdece79a386d86d45dd93b42b97ef67ee6989746c1d219b8acb67757551ca"

# The vendor driver replaces Mesa's generic runtime package names for
# EGL/GLES; WPE WebKit depends on the libgles2 alias.
RREPLACES:${PN} = "libegl libegl1 libgles1 libglesv1-cm1 libgles2 libglesv2-2 libgbm"
RPROVIDES:${PN} += "libegl libegl1 libgles1 libglesv1-cm1 libgles2 libglesv2-2 libgbm"
RCONFLICTS:${PN} = "libegl libegl1 libgles1 libglesv1-cm1 libgles2 libglesv2-2 libgbm"
