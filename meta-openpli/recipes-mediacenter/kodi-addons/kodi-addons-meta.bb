SUMMARY = "KODI-Addons-meta"
inherit packagegroup

require conf/license/license-gplv2.inc


ALLOW_EMPTY:${PN} = "1"

RDEPENDS:${PN} = " \
    kodi-addon-imagedecoder-heif \
    kodi-addon-imagedecoder-mpo \
    kodi-addon-imagedecoder-raw \
    kodi-addon-inputstream-adaptive \
    kodi-addon-inputstream-ffmpegdirect \
    kodi-addon-inputstream-rtmp \
    kodi-addon-pvr-dvblink \
    kodi-addon-pvr-dvbviewer \
    kodi-addon-pvr-hdhomerun \
    kodi-addon-pvr-hts \
    kodi-addon-pvr-iptvsimple \
    kodi-addon-pvr-mythtv \
    kodi-addon-vfs-libarchive \
    kodi-addon-vfs-rar \
    kodi-addon-vfs-sftp \
    "

# fixme

#    kodi-addon-pvr-demo
#    kodi-addon-pvr-njoy
#    kodi-addon-pvr-vbox
#    kodi-addon-pvr-vdr.vnsi
#    kodi-addon-pvr-wmc
#    kodi-addon-pvr-vuplus
#    kodi-addon-pvr-nextpvr
#    kodi-addon-pvr-stalker
#    kodi-addon-pvr-filmon
#    kodi-addon-pvr-pctv
