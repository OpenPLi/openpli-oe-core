cmake_minimum_required(VERSION 3.16)
project(wpebackend_v3d_nxpl LANGUAGES CXX)

find_package(PkgConfig REQUIRED)
pkg_check_modules(WPE REQUIRED IMPORTED_TARGET wpe-1.0)
pkg_check_modules(GLIB REQUIRED IMPORTED_TARGET glib-2.0)

add_library(WPEBackend-v3d-nxpl-1.0 SHARED wpebackend-v3d-nxpl.cpp)
target_compile_features(WPEBackend-v3d-nxpl-1.0 PRIVATE cxx_std_14)
target_compile_definitions(WPEBackend-v3d-nxpl-1.0 PRIVATE BROADCOM_PLATFORM)
target_compile_options(WPEBackend-v3d-nxpl-1.0 PRIVATE -Wall -Wextra -Werror=return-type)
# NXPL has an unresolved BEGL_PlatformAboutToShutdown reference that is
# provided by the Broadcom EGL driver. Keep that driver in DT_NEEDED and load
# it before NXPL so dlopen() can resolve the symbol.
target_link_options(WPEBackend-v3d-nxpl-1.0 PRIVATE "LINKER:--no-as-needed")
target_link_libraries(WPEBackend-v3d-nxpl-1.0 PRIVATE PkgConfig::WPE PkgConfig::GLIB v3ddriver nxpl nexus)
set_target_properties(WPEBackend-v3d-nxpl-1.0 PROPERTIES
    PREFIX "lib"
    VERSION 1.0.0
    SOVERSION 1
    CXX_VISIBILITY_PRESET hidden)

install(TARGETS WPEBackend-v3d-nxpl-1.0 LIBRARY DESTINATION lib)
