FILESEXTRAPATHS:prepend := "${THISDIR}/${PN}:"

PV = "1.28.9"

SRC_URI[sha256sum] = "6dbf744f583131a34845cc641e803843766a9ba80ce00378a9043fd6d8d5fb38"

SRC_URI:append = " file://001-revert-use-new-gst-adapter-get-buffer.patch"
