FILESEXTRAPATHS:prepend := "${THISDIR}/${PN}:"

PV = "1.28.9"

SRC_URI[sha256sum] = "e518cd97483706a252e95e60312a22d23dec6f5e7673af6f5bde719c3a9ca7f4"

SRC_URI:append = " file://001-gstrtpmp4gpay-set-dafault-value-for-MPEG4-without-co.patch"

PACKAGECONFIG = "${GSTREAMER_ORC} amrnb amrwb bz2 cairo flac gdk-pixbuf gudev jpeg lame libpng \
                 mpg123 soup3 speex taglib v4l2 vpx wavpack \
"
