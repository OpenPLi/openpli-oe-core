REQUIRED_DISTRO_FEATURES = " "

PACKAGECONFIG:remove = "x11"

# Use the vendor EGL platform types, which do not require X11 headers.
CFLAGS:append:v3d-nexus = " -DBROADCOM_PLATFORM"
