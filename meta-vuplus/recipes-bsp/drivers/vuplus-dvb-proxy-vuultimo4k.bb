require vuplus-dvb-proxy.inc

KV = "3.14.28"

SRCDATE = "20250706"
SRCDATE_PR = "r1"

VENDOR_DRIVER_FIX_PROFILE = "ultimo4k"
require recipes-bsp/vendor-driver-fixes/vendor-driver-fixes.inc

pkg_postinst:${PN}:append () {
	if [ ! -f $D/lib/modules/${KERNEL_VERSION}/extra/dvb-bcm.ko ]; then
		ln -s /lib/modules/${KERNEL_VERSION}/extra/dvb-bcm7444.ko $D/lib/modules/${KERNEL_VERSION}/extra/dvb-bcm.ko
	fi
}

SRC_URI[md5sum] = "80a777b9dd55773028ffd24780445dfe"
SRC_URI[sha256sum] = "80ced172df7a61488267bff6fa545ca33659ccf01084871b18b0fb23819ed995"
