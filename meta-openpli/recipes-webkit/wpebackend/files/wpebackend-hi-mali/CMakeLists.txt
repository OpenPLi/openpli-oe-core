cmake_minimum_required(VERSION 3.16)
project(wpebackend_hi_mali LANGUAGES CXX)

find_package(PkgConfig REQUIRED)
pkg_check_modules(WPE REQUIRED IMPORTED_TARGET wpe-1.0)
pkg_check_modules(GLIB REQUIRED IMPORTED_TARGET glib-2.0)

add_library(WPEBackend-hi-mali-1.0 SHARED wpebackend-hi-mali.cpp)
target_compile_features(WPEBackend-hi-mali-1.0 PRIVATE cxx_std_14)
target_compile_options(WPEBackend-hi-mali-1.0 PRIVATE -Wall -Wextra -Werror=return-type)
target_link_libraries(WPEBackend-hi-mali-1.0 PRIVATE PkgConfig::WPE PkgConfig::GLIB)
set_target_properties(WPEBackend-hi-mali-1.0 PROPERTIES
    PREFIX "lib"
    VERSION 1.0.0
    SOVERSION 1
    CXX_VISIBILITY_PRESET hidden)

install(TARGETS WPEBackend-hi-mali-1.0 LIBRARY DESTINATION lib)
