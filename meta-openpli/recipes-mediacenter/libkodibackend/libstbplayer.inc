SUMMARY = "Set-top box hardware player backend API"
HOMEPAGE = "https://github.com/oe-alliance/stb-kodi-libstbplayer"
LICENSE = "GPL-2.0-or-later"
LIC_FILES_CHKSUM = "file://LICENSE;md5=45071750435f2d50d503492ef8e003db"

PV = "0.1.0+git${SRCPV}"
SRC_URI = "git://github.com/oe-alliance/stb-kodi-libstbplayer.git;protocol=https;branch=main"
SRCREV = "${AUTOREV}"
inherit cmake

DEPENDS = "linux-libc-headers"
PACKAGE_ARCH = "${MACHINE_ARCH}"

KODI_HWCODEC_HISI_LINUX_DVB ?= "OFF"
STBP_DVB_AUDIO_VARIANT ?= "normal"

EXTRA_OECMAKE = " \
    -DCMAKE_INSTALL_LIBDIR=${libdir} \
    -DSTBP_DVB_AUDIO_VARIANT=${STBP_DVB_AUDIO_VARIANT} \
"
