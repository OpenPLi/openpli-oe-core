SUMMARY = "libgles for ${SOC_FAMILY}"
SECTION = "base"
PRIORITY = "required"
LICENSE = "CLOSED"
PACKAGE_ARCH = "${MACHINE_ARCH}"

DEPENDS = "mesa"

PR = "${SRCDATE}"

PROVIDES = "virtual/libgles1 virtual/libgles2 virtual/egl"
RPROVIDES:${PN} = "virtual-libgles1 virtual-libgles2 libgles2 virtual-egl libEGL.so.1 libEGL.so libGLESv2.so.2 libGLESv2.so libmali.so"

SRC_URI = "http://downloads.openpli.org/archive/octagon/${SOC_FAMILY}-opengl-${SRCDATE}.tar.gz"

S = "${UNPACKDIR}/usr"

# The driver is a set of binary libraries to install
# there's nothing to configure or compile
do_configure[noexec] = "1"

# Generate a mali rules script
do_compile:append () {
	cat > 50-mali.rules << EOF
KERNEL=="mali0", MODE="0660", GROUP="video"
EOF
}

do_install() {
    install -d ${D}${libdir}
    install -d ${D}${sysconfdir}/udev/rules.d
    install -m 0755 ${S}/lib/libMali.so ${D}${libdir}
    ln -sf libMali.so ${D}${libdir}/libmali.so
    ln -sf libMali.so ${D}${libdir}/libGLESv2.so.2.0
    ln -sf libGLESv2.so.2.0 ${D}${libdir}/libGLESv2.so.2
    ln -sf libGLESv2.so.2 ${D}${libdir}/libGLESv2.so
    ln -sf libMali.so ${D}${libdir}/libGLESv1_CM.so.1.1
    ln -sf libGLESv1_CM.so.1.1 ${D}${libdir}/libGLESv1_CM.so.1
    ln -sf libGLESv1_CM.so.1 ${D}${libdir}/libGLESv1_CM.so
    ln -sf libMali.so ${D}${libdir}/libEGL.so.1.4
    ln -sf libEGL.so.1.4 ${D}${libdir}/libEGL.so.1
    ln -sf libEGL.so.1 ${D}${libdir}/libEGL.so
    install -m 0644 ${S}/50-mali.rules ${D}${sysconfdir}/udev/rules.d/50-mali.rules
    install -d ${D}${includedir}
    install -m 0644 ${S}/include/hi_dbe.h ${D}${includedir}/
}

do_package_qa() {
}

FILES:${PN} = "${libdir}/* /etc/udev/rules.d/50-mali.rules"
FILES:${PN}-dev = "${includedir}/*"

INSANE_SKIP:${PN} += "already-stripped dev-so ldflags"

# The vendor driver replaces Mesa's generic runtime package names for
# EGL/GLES; WPE WebKit depends on the libgles2 alias.
RREPLACES:${PN} = "libegl libegl1 libgles1 libglesv1-cm1 libgles2 libglesv2-2 libgbm"
RPROVIDES:${PN} += "libegl libegl1 libgles1 libglesv1-cm1 libgles2 libglesv2-2 libgbm"
RCONFLICTS:${PN} = "libegl libegl1 libgles1 libglesv1-cm1 libgles2 libglesv2-2 libgbm"
