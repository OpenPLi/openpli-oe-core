DESCRIPTION = "Enigma2 plugin to launch and play media from Kodi"
AUTHOR = "Maroš Ondrášek <mx3ldev@gmail.com>"
LICENSE = "GPL-2.0-only"
LIC_FILES_CHKSUM = "file://COPYING;md5=b234ee4d69f5fce4486a80fdaf4a4263"

inherit autotools gitpkgv python3-compileall

PACKAGE_ARCH = "${MACHINE_ARCH}"

RRECOMMENDS:${PN} = "enigma2-plugin-extensions-subssupport"

RDEPENDS:${PN} = "virtual-kodi kodi-addons-meta nspr nss python3-six python3-twisted-web"

SRC_URI = "git://github.com/OpenPLi/kodiext.git;protocol=https;branch=main \
	file://advancedsettings.xml \
	file://advancedsettings-empty.xml \
	file://advancedsettings-bcm-dvb.xml \
"

KODI_ADVANCEDSETTINGS ?= "advancedsettings-empty.xml"
KODI_ADVANCEDSETTINGS:v3d-nxpl = "advancedsettings-bcm-dvb.xml"

PV = "20+git"
PKGV = "20+git${GITPKGV}"

FILES:${PN} = " \
    ${libdir}/enigma2/python/Plugins/Extensions/Kodi \
    ${bindir}/kodiext \
    ${datadir}/kodi/system \
    "

do_install:append() {
	install -d ${D}${datadir}/kodi/system
	install -m 0644 ${UNPACKDIR}/${KODI_ADVANCEDSETTINGS} ${D}${datadir}/kodi/system/advancedsettings.xml
}
