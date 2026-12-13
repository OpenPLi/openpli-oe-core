SECTION = "base"
PACKAGE_ARCH = "${MACHINE_ARCH}"
LICENSE = "CLOSED"

PR = "${SRCDATE}.${SRCDATE_PR}"

PROVIDES = "virtual/libgles2 virtual/egl"
RPROVIDES:${PN} = "virtual-libgles2 libgles2 virtual-egl libnxpl.so libnexus.so libv3ddriver.so libGLESv2.so.2 libGLESv2.so libEGL.so.1 libEGL.so libnxclient.so"

SRC_URI = "http://downloads.openpli.org/archive/qviart/libgles-arm-${SRCDATE}.tar.gz"

S = "${UNPACKDIR}/libgles"

do_configure() {
}

do_compile() {
}

do_install() {
	install -d ${D}${libdir}
	install -m 0755 ${S}/libnxpl.so ${D}${libdir}/
	install -m 0755 ${S}/libnexus.so ${D}${libdir}/
	install -m 0755 ${S}/libv3ddriver.so ${D}${libdir}/
	install -m 0755 ${S}/libnxclient.so ${D}${libdir}/
	ln -s libv3ddriver.so ${D}${libdir}/libEGL.so
	ln -s libv3ddriver.so ${D}${libdir}/libGLESv2.so
	ln -s libEGL.so ${D}${libdir}/libEGL.so.1
	ln -s libGLESv2.so ${D}${libdir}/libGLESv2.so.2
	install -d ${D}/${includedir}
	for d in EGL GLES GLES2 GLES3 KHR; do
		install -d ${D}${includedir}/$d
		for f in ${S}/include/$d/*.h; do
			install -m 0644 $f ${D}${includedir}/$d/
		done
	done
}

FILES:${PN} = "/usr/lib/*"
FILES:${PN}-dev = "/usr/include/*"

INSANE_SKIP += "already-stripped dev-so 32bit-time ldflags"
