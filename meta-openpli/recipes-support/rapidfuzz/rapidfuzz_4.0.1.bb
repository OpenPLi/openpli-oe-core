DESCRIPTION = "RapidFuzz provides libraries for fuzzy string matching in various programming languages."
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${S}/LICENSE;md5=dcd1023081943827dd63f01dc3fda218"

DEPENDS = "python3-cython-native python3-hatch-fancy-pypi-readme-native"

inherit pypi scikit-build-core

SRC_URI[sha256sum] = "e8605966c19d216f498e28e8f52ff9f9446dfb2df75666869bf5a8140d50216a"

SRC_URI += "file://0001-Do-not-strip.patch"

include python3-package-split.inc

FILES:${PN} += " \
    ${PYTHON_SITEPACKAGES_DIR}/rapidfuzz \
    ${PYTHON_SITEPACKAGES_DIR}/rapidfuzz-${PV}.dist-info \
"
