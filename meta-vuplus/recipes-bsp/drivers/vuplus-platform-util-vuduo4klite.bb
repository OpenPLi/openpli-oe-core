SUMMARY = "Platform Util drivers for ${MACHINE}"
SECTION = "base"
PRIORITY = "required"
LICENSE = "CLOSED"
PACKAGE_ARCH := "${MACHINE_ARCH}"

COMPATIBLE_MACHINE = "^(vuduo4klite)$"

KV = "4.1.20"

PV = "${KV}+${SRCDATE}"
PR = "r0"

PROVIDES += "vuplus-platform-util"
RPROVIDES:${PN} += "vuplus-platform-util"

# added new BT RCU (2026) ir codes 1-4 for deep standby wakeup
SRCDATE = "20261026"
SRC_URI[md5sum] = "b7e5d2421ef06ddcf15203e41f529d30"
SRC_URI[sha256sum] = "24f34ab13d4c21a87e6191861d13a39264d4fd079e1ab1369d6bb004ec3aaf77"

# not available at code.vuplus.com
#SRC_URI = "https://code.vuplus.de/download/release/platform-util/platform-util-${MACHINE}-${SRCDATE}${PR}.zip"
# not available at code.vuplus.com
SRC_URI = "https://code.vuplus.de/download/release/platform-util/platform-util-${MACHINE}-with-keypatch-${SRCDATE}${PR}.zip"

INHIBIT_PACKAGE_STRIP = "1"

S = "${WORKDIR}/platform"

do_install() {
    install -d ${D}/home/root/platform
    install -m 0755 ${S}/* ${D}/home/root/platform
    install -d ${D}/etc/init.d
    install -m 0755 ${S}/${INITSCRIPT_NAME}.sysvinit ${D}/etc/init.d/${INITSCRIPT_NAME}
}

do_package_qa() {
}
do_populate_sysroot() {
}

FILES:${PN} = "/home/root/platform /etc/init.d"

RDEPENDS:${PN} += "update-rc.d (>= 0.8p)"

inherit update-rc.d

INITSCRIPT_PARAMS = "start 65 S . stop 90 0 ."
INITSCRIPT_NAME = "vuplus-platform-util"

INSANE_SKIP:${PN} += "already-stripped"
