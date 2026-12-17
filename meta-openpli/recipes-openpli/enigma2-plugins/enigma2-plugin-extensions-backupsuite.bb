SUMMARY = "Backup Suite for Enigma2"
DESCRIPTION = "Plugin to create full backups of the Enigma2 image on your set-top box."
HOMEPAGE = "https://github.com/Belfagor2005/BackupSuite"
SECTION = "base"
MAINTAINER = "Pedro Newbie <pedro.newbie@gmail.com>"

LICENSE = "GPL-3.0-only"
LIC_FILES_CHKSUM = "file://LICENSE;md5=db95b6e40dc7d26d8308b6b7375637b6"

SRC_URI = "git://github.com/Belfagor2005/BackupSuite.git;protocol=https;branch=main"

S = "${WORKDIR}/git"

PACKAGE_ARCH = "all"

PV = "git"
PKGV = "${GITPKGVTAG}"

inherit gittag gettext python3-compileall

RDEPENDS:${PN} = " \
    bzip2 \
    mtd-utils \
    mtd-utils-ubifs \
    tar \
    ${@bb.utils.contains("MACHINE", "dm8000", "dreambox-buildimage mtd-utils-jffs2", "ofgwrite", d)} \
"

RRECOMMENDS:${PN} = "zip"

do_configure[noexec] = "1"
do_compile[noexec] = "1"

do_install() {
    install -d ${D}${libdir}/enigma2/python/Plugins/Extensions
    cp -a --no-preserve=ownership \
        ${S}/usr/lib/enigma2/python/Plugins/Extensions/BackupSuite \
        ${D}${libdir}/enigma2/python/Plugins/Extensions/

    # Skripte ausfuehrbar machen (im Repo sind sie 0644)
    find ${D}${libdir}/enigma2/python/Plugins/Extensions/BackupSuite \
        -name '*.sh' -exec chmod 0755 {} +
}

FILES:${PN} = "${libdir}/enigma2/python/Plugins/Extensions/BackupSuite"
