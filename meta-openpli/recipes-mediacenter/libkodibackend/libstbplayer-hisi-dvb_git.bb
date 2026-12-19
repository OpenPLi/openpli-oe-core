require recipes-mediacenter/libkodibackend/libstbplayer.inc

PROVIDES += "virtual/kodibackend"
COMPATIBLE_MACHINE = "hisi-dvb"

STBP_HISI_MV310 ?= "OFF"
STBP_HISI_LINUX_DVB ?= "ON"

EXTRA_OECMAKE:append = " \
    -DSTBP_BUILD_HISI_DVB_BACKEND=ON \
    -DSTBP_HISI_MV310=${STBP_HISI_MV310} \
    -DSTBP_HISI_LINUX_DVB=${STBP_HISI_LINUX_DVB} \
"

FILES:${PN} += "${libdir}/stbplayer/libstbplayer-backend-hisi-dvb.so"
