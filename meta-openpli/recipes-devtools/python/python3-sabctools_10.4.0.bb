SUMMARY = "C implementations of functions for use within SABnzbd"
SECTION = "devel/python"
LICENSE = "GPL-2.0-only"
LIC_FILES_CHKSUM = "file://LICENSE.md;md5=892f569a555ba9c07a568a7c0c4fa63a"

DEPENDS = "python3-scikit-build-core-native ninja-native python3-cmake-native"

SRC_URI[md5sum] = "21ae834ea5d6cfa115198b505876644c"
SRC_URI[sha256sum] = "cf3a5dc1bf6d0b55eff2b5e59f234bb30854203af3ba5f87d975633958aec6ac"

inherit pypi python_hatchling

SRC_URI:append = " file://0001-detect-target-arch-from-compiler.patch"

include python3-package-split.inc

INSANE_SKIP:${PN} += "already-stripped"
