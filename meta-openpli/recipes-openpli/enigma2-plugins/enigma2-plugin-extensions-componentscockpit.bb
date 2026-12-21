SUMMARY = "ComponentsCockpit"
MAINTAINER = "pr2"
SECTION = "base"
PRIORITY = "optional"
LICENSE = "GPL-3.0-only"

require conf/license/license-gplv2.inc

inherit allarch pkgconfig gittag python3-compileall gettext

PV = "1.0.1+git"
PKGV = "1.0.1+git${GITPKGVTAG}"

SRC_URI = "git://github.com/pr2git/ComponentsCockpit.git;protocol=https;branch=openpli"

do_install:append() {
	install -d ${D}${pluginpath}
	install -d ${D}${pluginpath}/skin/images
	install -d ${D}${libdir}/enigma2/python/Components
	cp -r ${S}/src/* ${D}${pluginpath}/
	cp -r ${S}/Components/* ${D}${libdir}//enigma2/python/Components
	cp -r ${S}/skin/* ${D}${pluginpath}/skin/images/
	python3 -m compileall -o2 -b ${D} -d /
	if command -v msgfmt > /dev/null 2>&1 ; then
		find ${S}/po/ -maxdepth 1 -type f -name '*.po' | while read po ; do
			## remove everything before and including the "/"
			filename=${po##*/}
			## remove everything after and including the "."
			cc=${filename%%.*}
			folder=${D}${pluginpath}/locale/${cc}/LC_MESSAGES
			mkdir -p ${folder}
			msgfmt -o ${folder}/${pluginname}.mo ${po}
		done
	fi
}

pluginname = "ComponentsCockpit"
pluginpath = "/usr/lib/enigma2/python/Plugins/Extensions/${pluginname}"

FILES:${PN} = "/usr/*"
