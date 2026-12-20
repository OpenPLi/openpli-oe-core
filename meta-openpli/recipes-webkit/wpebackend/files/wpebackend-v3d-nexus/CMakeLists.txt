cmake_minimum_required(VERSION 3.16)
project(wpebackend_v3d_nexus LANGUAGES CXX)

find_package(PkgConfig REQUIRED)
pkg_check_modules(WPE REQUIRED IMPORTED_TARGET wpe-1.0)
pkg_check_modules(GLIB REQUIRED IMPORTED_TARGET glib-2.0)
set(VUPLUS_CLIENT_LIBRARY "dvb_client" CACHE STRING "Vu+ client API library")

add_library(WPEBackend-v3d-nexus-1.0 SHARED wpebackend-v3d-nexus.cpp)
target_compile_features(WPEBackend-v3d-nexus-1.0 PRIVATE cxx_std_14)
target_compile_definitions(WPEBackend-v3d-nexus-1.0 PRIVATE BROADCOM_PLATFORM)
target_compile_options(WPEBackend-v3d-nexus-1.0 PRIVATE -Wall -Wextra -Werror=return-type)
# Keep the V3D and client libraries in DT_NEEDED so the dynamically loaded
# NXPL backend can resolve the native-window and client API symbols at runtime.
target_link_options(WPEBackend-v3d-nexus-1.0 PRIVATE "LINKER:--no-as-needed")
target_link_libraries(WPEBackend-v3d-nexus-1.0
    PRIVATE PkgConfig::WPE PkgConfig::GLIB
        -Wl,--no-as-needed
        v3ddriver
        nxpl
        ${VUPLUS_CLIENT_LIBRARY}
        -Wl,--as-needed
)
set_target_properties(WPEBackend-v3d-nexus-1.0 PROPERTIES
    PREFIX "lib"
    VERSION 1.0.0
    SOVERSION 1
    CXX_VISIBILITY_PRESET hidden)

install(TARGETS WPEBackend-v3d-nexus-1.0 LIBRARY DESTINATION lib)
