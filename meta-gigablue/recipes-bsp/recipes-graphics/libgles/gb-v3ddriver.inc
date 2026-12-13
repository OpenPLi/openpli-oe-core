DESCRIPTION = "V3DDRIVER for ${MACHINE_DRIVER}"
SECTION = "base"
PRIORITY = "required"
LICENSE = "CLOSED"
PACKAGE_ARCH = "${MACHINE_ARCH}"

PROVIDES = "virtual/libgles2 virtual/egl"
DEPENDS = "gb-v3ddriver-headers patchelf-native"

PV = "${SRCDATE}"
PR = "r3"

SRC_URI = "http://downloads.openpli.org/archive/gigablue/${MACHINE_DRIVER}-v3ddriver-${SRCDATE}.zip"

S = "${UNPACKDIR}"

do_configure() {
}

do_compile() {
}

do_install:append() {
	install -d ${D}${libdir}
	install -m 0755 ${S}/v3ddriver/libnxpl.so ${D}${libdir}/
	install -m 0755 ${S}/v3ddriver/libv3ddriver.so ${D}${libdir}/
	install -m 0755 ${S}/v3ddriver/libnexus.so ${D}${libdir}/
	install -m 0755 ${S}/v3ddriver/libnxclient.so ${D}${libdir}/
	patchelf --set-soname libv3ddriver.so ${D}${libdir}/libv3ddriver.so
	ln -s libv3ddriver.so ${D}${libdir}/libEGL.so
	ln -s libv3ddriver.so ${D}${libdir}/libGLESv2.so
	ln -s libEGL.so ${D}${libdir}/libEGL.so.1
	ln -s libGLESv2.so ${D}${libdir}/libGLESv2.so.2
}

FILES:${PN} = "/usr/lib/*"
FILES:${PN}-dev = "/usr/include/*"

RPROVIDES:${PN} = "virtual-libgles2 libgles2 virtual-egl libnexus.so libnxclient.so libnxpl.so libv3ddriver.so libGLESv2.so.2 libGLESv2.so libEGL.so.1 libEGL.so"

INSANE_SKIP = "32bit-time"
INSANE_SKIP:${PN} += "already-stripped dev-so ldflags"
