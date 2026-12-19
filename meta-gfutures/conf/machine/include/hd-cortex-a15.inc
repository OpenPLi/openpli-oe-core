
KODI_HWCODEC_BACKEND = "bcm-dvb"
MACHINEOVERRIDES =. "${KODI_HWCODEC_BACKEND}:"
PREFERRED_PROVIDER_virtual/kodibackend = "libstbplayer-bcm-dvb"

GPU_BACKEND = "v3d-nxpl"
MACHINEOVERRIDES =. "${GPU_BACKEND}:"
PREFERRED_PROVIDER_virtual/wpebackend = "wpebackend-${GPU_BACKEND}"

MACHINEOVERRIDES =. "kernel-4.10:"
PREFERRED_VERSION_linux-hd = "4.10.12"

IMAGE_CLASSES += " hd-emmc_image_multiboot"
IMAGE_FSTYPES += " hdemmc tar"
IMAGE_ROOTFS_SIZE ?= "294912"

PREFERRED_PROVIDER_virtual/blindscan-dvbs ?= "hd-dvb-modules-${MACHINE}"
PREFERRED_PROVIDER_virtual/blindscan-dvbc ?= "hd-dvb-modules-${MACHINE}"
PREFERRED_PROVIDER_virtual/kodi ?= "kodi-runtime"

TARGET_ARCH = "arm"
DEFAULTTUNE = "cortexa15hf-neon-vfpv4"

require conf/machine/include/arm/armv7a/tune-cortexa15.inc
require conf/machine/include/hd.inc
