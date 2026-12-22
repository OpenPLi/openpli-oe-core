DESCRIPTION = "Vuplus Specific plugins"

LICENSE = "GPL-2.0-only"
LIC_FILES_CHKSUM = "file://LICENSE;md5=c9e255efa454e0155c1fd758df7dcaf3"

DEPENDS = "python3-native"

PACKAGE_ARCH = "${MACHINE_ARCH}"

SRCREV = "b0fb2521cedeac8089de73c3b59fd15bda0e99e0"
inherit gitpkgv python3native
 
PV = "experimental-git"
PKGV = "experimental-git${GITPKGV}"
PR = "r6"
BRANCH = "vuplus_experimental"

SRC_URI = "git://code.vuplus.com/git/dvbapp.git;protocol=http;branch=${BRANCH} \
	file://0001-fix-compile-python3.patch \
	file://0002-fix-type-error-crash.patch \
	file://0003-fix-import.patch \
	"

do_install() {
	install -d  ${D}/usr/lib/enigma2/python/Plugins/SystemPlugins/ManualFancontrol
	install -d  ${D}/usr/lib/enigma2/python/Plugins/SystemPlugins/FPGAUpgrade
	install -d  ${D}/usr/lib/enigma2/python/Plugins/SystemPlugins/FirmwareUpgrade
	install -d  ${D}/usr/lib/enigma2/python/Plugins/SystemPlugins/RemoteControlCode
	install -d  ${D}/usr/lib/enigma2/python/Plugins/SystemPlugins/LEDBrightnessSetup

	install -m 0644 ${S}/lib/python/Plugins/SystemPlugins/ManualFancontrol/*.py \
	${D}/usr/lib/enigma2/python/Plugins/SystemPlugins/ManualFancontrol

	install -m 0644 ${S}/lib/python/Plugins/SystemPlugins/FPGAUpgrade/*.py \
	${S}/lib/python/Plugins/SystemPlugins/FPGAUpgrade/*.conf \
	${D}/usr/lib/enigma2/python/Plugins/SystemPlugins/FPGAUpgrade

	install -m 0644 ${S}/lib/python/Plugins/SystemPlugins/FirmwareUpgrade/*.py \
	${D}/usr/lib/enigma2/python/Plugins/SystemPlugins/FirmwareUpgrade

	install -m 0644 ${S}/lib/python/Plugins/SystemPlugins/RemoteControlCode/*.py \
	${D}/usr/lib/enigma2/python/Plugins/SystemPlugins/RemoteControlCode

	install -m 0644 ${S}/lib/python/Plugins/SystemPlugins/LEDBrightnessSetup/*.py \
	${D}/usr/lib/enigma2/python/Plugins/SystemPlugins/LEDBrightnessSetup
	
	python3 -O -m compileall ${D}/usr/lib/enigma2/python/Plugins/
}

FILES:enigma2-plugin-systemplugins-manualfancontrol = "/usr/lib/enigma2/python/Plugins/SystemPlugins/ManualFancontrol"
FILES:enigma2-plugin-systemplugins-fpgaupgrade = "/usr/lib/enigma2/python/Plugins/SystemPlugins/FPGAUpgrade"
FILES:enigma2-plugin-systemplugins-firmwareupgrade = "/usr/lib/enigma2/python/Plugins/SystemPlugins/FirmwareUpgrade"
FILES:enigma2-plugin-systemplugins-remotecontrolcode = "/usr/lib/enigma2/python/Plugins/SystemPlugins/RemoteControlCode"
FILES:enigma2-plugin-systemplugins-ledbrightnesssetup = "/usr/lib/enigma2/python/Plugins/SystemPlugins/LEDBrightnessSetup"

PACKAGES = "\
	enigma2-plugin-systemplugins-manualfancontrol \
	enigma2-plugin-systemplugins-fpgaupgrade \
	enigma2-plugin-systemplugins-firmwareupgrade \
	enigma2-plugin-systemplugins-remotecontrolcode \
	enigma2-plugin-systemplugins-ledbrightnesssetup \
	"

PROVIDES = "${PACKAGES}"
