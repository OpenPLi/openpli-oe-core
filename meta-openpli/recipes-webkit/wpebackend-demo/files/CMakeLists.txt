cmake_minimum_required(VERSION 3.16)
project(wpebackend_demo LANGUAGES CXX)

include(GNUInstallDirs)
find_package(PkgConfig REQUIRED)
pkg_check_modules(WPE_WEBKIT REQUIRED IMPORTED_TARGET wpe-webkit-2.0 gio-unix-2.0)
pkg_check_modules(LIBWPE REQUIRED IMPORTED_TARGET wpe-1.0)

set(WPE_DEMO_BACKEND wpebackend-hi-mali CACHE STRING "Default WPE backend recipe name")
if(WPE_DEMO_BACKEND STREQUAL "wpebackend-v3d-nxpl")
    set(WPE_DEMO_DEFAULT v3d-nxpl)
elseif(WPE_DEMO_BACKEND STREQUAL "wpebackend-v3d-nexus")
    set(WPE_DEMO_DEFAULT v3d-nexus)
else()
    set(WPE_DEMO_DEFAULT hi-mali)
endif()

add_executable(wpebackend-demo main.cpp)
target_compile_features(wpebackend-demo PRIVATE cxx_std_14)
target_compile_definitions(wpebackend-demo PRIVATE
    WPE_DEMO_DEFAULT="${WPE_DEMO_DEFAULT}"
    WPE_DEMO_PAGE="${CMAKE_INSTALL_FULL_DATADIR}/wpebackend-demo/demo.html")
target_link_libraries(wpebackend-demo PRIVATE PkgConfig::WPE_WEBKIT PkgConfig::LIBWPE)
install(TARGETS wpebackend-demo RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}")

add_executable(wpebackend-gpu-test gpu-test.cpp)
target_compile_features(wpebackend-gpu-test PRIVATE cxx_std_14)
target_compile_definitions(wpebackend-gpu-test PRIVATE WPE_GPU_TEST_DEFAULT="${WPE_DEMO_DEFAULT}")
target_link_libraries(wpebackend-gpu-test PRIVATE PkgConfig::LIBWPE EGL GLESv2)
install(TARGETS wpebackend-gpu-test RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}")

install(FILES demo.html DESTINATION "${CMAKE_INSTALL_DATADIR}/wpebackend-demo")
