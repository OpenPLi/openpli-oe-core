SUMMARY = "Kodi runtime packages for the selected graphics and hardware video backends"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

inherit packagegroup

PR = "r1"
ALLOW_EMPTY:${PN} = "1"

PACKAGE_ARCH = "${MACHINE_ARCH}"

PROVIDES += "virtual/kodi"
RPROVIDES:${PN} += "virtual-kodi"

KODI_BACKEND_PACKAGE = "${@{'hi-mali': 'libkodibackend-mali', 'v3d-nxpl': 'libkodibackend-v3d-nxpl', 'v3d-nexus': 'libkodibackend-v3d-nexus'}.get(d.getVar('GPU_BACKEND'), '')}"

RDEPENDS:${PN} = "kodi ${KODI_BACKEND_PACKAGE}"

