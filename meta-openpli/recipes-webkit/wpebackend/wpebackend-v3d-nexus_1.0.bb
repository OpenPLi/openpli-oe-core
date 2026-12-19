SUMMARY = "Broadcom V3D Nexus backend for WPE WebKit"
DESCRIPTION = "Independent libwpe EGL backend using the Broadcom Nexus native window API."
LICENSE = "MIT"
PR = "r1"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

SRC_URI = "file://CMakeLists.txt file://wpebackend-v3d-nexus.cpp"
S = "${UNPACKDIR}"
FILESEXTRAPATHS:prepend := "${THISDIR}/files/wpebackend-v3d-nexus:"

DEPENDS = "libwpe glib-2.0 virtual/egl virtual/libgles2"
VUPLUS_CLIENT_LIBRARY = "${@'nxclient' if d.getVar('MACHINE') == 'vuduo4klite' else 'dvb_client'}"
VUPLUS_CLIENT_RUNTIME = "${@'libnxclient.so libnexus.so' if d.getVar('MACHINE') == 'vuduo4klite' else 'libdvb_base.so libdvb_client.so'}"
# The selected machine provider supplies EGL/GLES and V3D libraries. Vu+
# driver releases use different client library names, selected above.
RDEPENDS:${PN} = "libEGL.so libGLESv2.so libdvb_base.so libdvb_client.so libnxpl.so libv3ddriver.so"
PROVIDES += "virtual/wpebackend"
RPROVIDES:${PN} += "virtual-wpebackend"

inherit cmake pkgconfig

EXTRA_OECMAKE += "-DVUPLUS_CLIENT_LIBRARY=${VUPLUS_CLIENT_LIBRARY}"

FILES:${PN} += "${libdir}/libWPEBackend-v3d-nexus-1.0.so ${libdir}/libWPEBackend-v3d-nexus-1.0.so.*"
INSANE_SKIP:${PN} += "dev-so"

# These names are GPU-family tokens in MACHINEOVERRIDES, not model names.
COMPATIBLE_MACHINE = "^(v3d-nexus)$"
PACKAGE_ARCH = "${MACHINE_ARCH}"
