SUMMARY = "OscamManager - manage OSCam from the TV"
MAINTAINER = "Lululla"
SECTION = "extra"
PRIORITY = "optional"
LICENSE = "GPL-3.0-or-later"
LIC_FILES_CHKSUM = "file://LICENSE;md5=1ebbd3e34237af26da5dc08a4e440464"

inherit allarch gitpkgv

SRCREV = "${AUTOREV}"
PV = "1.2+git${SRCPV}"
PKGV = "1.2+git${GITPKGV}"
VER = "1.2"
PR = "r0"

SRC_URI = "git://github.com/OwnerPlugins/OscamManager.git;protocol=https;branch=main"


FILES:${PN} = "/usr/*"

do_install() {
    cp -af --no-preserve=ownership ${S}/usr ${D}/
}
