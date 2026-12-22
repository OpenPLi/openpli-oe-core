SUMMARY = "Automatically build and update a terrestrial bouquet from the DVB stream."
DESCRIPTION = "Automatically build and update a terrestrial bouquet from the DVB stream."
MAINTAINER = "Huevos"
LICENSE = "Proprietary"
LIC_FILES_CHKSUM = "file://LICENSE;md5=84dcc94da3adb52b53ae4fa38fe49e5d"

inherit allarch gitpkgv python3-compileall

PV = "1.0+git"
PKGV = "1.0+git${GITPKGV}"

DEPENDS += "gettext-native"
RDEPENDS:${PN} = "dvbreader"

SRC_URI = "git://github.com/oe-alliance/TerrestrialScan.git;protocol=https;branch=master"

pluginpath = "${libdir}/enigma2/python/Plugins/SystemPlugins/TerrestrialScan"

do_compile() {
	for po in ${S}/TerrestrialScan/po/*.po; do
		msgfmt -o ${B}/$(basename $po .po).mo $po
	done
}

do_install() {
	src=${S}/TerrestrialScan
	install -d ${D}${pluginpath}
	install -m 0644 $src/src/*.py $src/src/LICENSE $src/src/LICENSE.GPLv2 $src/src/README.txt ${D}${pluginpath}/
	for po in $src/po/*.po; do
		lang=$(basename $po .po)
		install -D -m 0644 ${B}/$lang.mo ${D}${pluginpath}/locale/$lang/LC_MESSAGES/TerrestrialScan.mo
	done
}

FILES:${PN} = "${pluginpath}/"
