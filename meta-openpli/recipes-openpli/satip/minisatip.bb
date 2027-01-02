SUMMARY = "Minisatip SAT>IP server"
MAINTAINER = "catalinii"
LICENSE = "GPL-2.0-only"
LIC_FILES_CHKSUM = "file://COPYING;md5=570a9b3749dd0463a1778803b12a6dce"

HOMEPAGE = "https://minisatip.org/"
DEPENDS = "libdvbcsa openssl nlohmann-json"
RDEPENDS:${PN} = "libdvbcsa openssl"

SRC_URI = " \
    git://github.com/catalinii/minisatip.git;protocol=https;branch=master; \
    file://0001-use-find_package-for-nlohmann_json.patch \
    file://drop-stacktrace.patch \
    file://minisatip.sh \
    "

PV = "git"
PKGV = "${GITPKGVTAG}"


S = "${UNPACKDIR}/git"
BUILD = "${UNPACKDIR}/git"

inherit cmake update-rc.d pkgconfig gittag

INITSCRIPT_NAME = "minisatip"

INITSCRIPT_PARAMS = "defaults 80"

EXTRA_OECMAKE = "-DNETCVCLIENT=OFF \
"

do_configure:prepend () {
}

do_install () {
    install -d -m 0755 ${D}/${bindir}
    install -d -m 0755 ${D}/${datadir}/${PN}
    install -d -m 0755 ${D}/etc/init.d
    install -m 0755 ${B}/minisatip ${D}/${bindir}/
    install -m 0755 ${WORKDIR}/minisatip.sh ${D}/etc/init.d/minisatip
    cp -r --preserve=timestamps ${S}/html ${D}/${datadir}/${PN}
}
