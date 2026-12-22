SUMMARY = "dumpait"
PRIORITY = "required"
LICENSE = "BSD-3-Clause & LGPL-2.0-or-later"
LIC_FILES_CHKSUM = "file://LICENSE;md5=84dcc94da3adb52b53ae4fa38fe49e5d"
COMPATIBLE_MACHINE = "^(galaxy|revo)4k$"

inherit autotools-brokensep pkgconfig gitpkgv

SRCREV = "${AUTOREV}"
PV = "git"
PKGV = "git${GITPKGV}"
PR = "r0"

DEPENDS = "libdvbsi++"

SRC_URI = "git://github.com/oe-alliance/dumpait-legacy.git;protocol=https;branch=master"

DESTDIR = "enigma2/python/Plugins/Extensions/HbbTV"

do_install() {
    install -d ${D}${libdir}/${DESTDIR}
    install -m 0755 ${S}/src/dumpait ${D}${libdir}/${DESTDIR}
}

FILES:${PN} = "${libdir}/${DESTDIR}/dumpait"
FILES:${PN}-dbg = "${libdir}/${DESTDIR}/.debug"
FILES:${PN}-src = "/usr/src"
