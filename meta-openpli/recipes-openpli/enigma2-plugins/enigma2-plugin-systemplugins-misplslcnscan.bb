SUMMARY = "Automatically build and update an MIS PLS bouquet from the DVB stream."
DESCRIPTION = "Automatically build and update a MIS PLS bouquet from the DVB stream."
MAINTAINER = "Huevos"
LICENSE = "Proprietary"
LIC_FILES_CHKSUM = "file://LICENSE;md5=84dcc94da3adb52b53ae4fa38fe49e5d"

inherit allarch gitpkgv python3-compileall

DEPENDS += "gettext-native"
RDEPENDS:${PN} = "dvbreader"

PV = "1.0+git"
PKGV = "1.0+git${GITPKGV}"

SRC_URI = "git://github.com/oe-alliance/MisPlsLcnScan.git;protocol=https;branch=master"

pluginpath = "${libdir}/enigma2/python/Plugins/SystemPlugins/MisPlsLcnScan"

do_compile() {
	for po in ${S}/MisPlsLcnScan/po/*.po; do
		msgfmt -o ${B}/$(basename $po .po).mo $po
	done
}

do_install() {
	src=${S}/MisPlsLcnScan
	install -d ${D}${pluginpath}
	install -m 0644 $src/src/*.py $src/src/LICENSE $src/src/LICENSE.GPLv2 $src/src/README.txt ${D}${pluginpath}/
	for po in $src/po/*.po; do
		lang=$(basename $po .po)
		install -D -m 0644 ${B}/$lang.mo ${D}${pluginpath}/locale/$lang/LC_MESSAGES/MisPlsLcnScan.mo
	done
}


FILES:${PN} = "${pluginpath}/"
