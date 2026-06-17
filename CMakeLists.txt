cmake_minimum_required(VERSION 3.20)

project(nsx_opus LANGUAGES C)

include(GNUInstallDirs)

file(GLOB nsx_opus_vendor_sources CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_LIST_DIR}/vendor/opus1.4/src/src/*.c
    ${CMAKE_CURRENT_LIST_DIR}/vendor/opus1.4/src/celt/*.c
    ${CMAKE_CURRENT_LIST_DIR}/vendor/opus1.4/src/silk/*.c
    ${CMAKE_CURRENT_LIST_DIR}/vendor/opus1.4/src/silk/float/*.c
)
list(FILTER nsx_opus_vendor_sources EXCLUDE REGEX "/ns_opus_port\\.c$")

add_library(nsx_opus STATIC
    ${nsx_opus_vendor_sources}
    ${CMAKE_CURRENT_LIST_DIR}/src/nsx_opus.c
)
set_target_properties(nsx_opus PROPERTIES EXPORT_NAME opus)
add_library(nsx::opus ALIAS nsx_opus)

target_include_directories(nsx_opus
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/includes-api>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/nsx/modules/nsx-opus/includes-api>
    PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/vendor/opus1.4
        ${CMAKE_CURRENT_LIST_DIR}/vendor/opus1.4/src
        ${CMAKE_CURRENT_LIST_DIR}/vendor/opus1.4/src/include
        ${CMAKE_CURRENT_LIST_DIR}/vendor/opus1.4/src/src
        ${CMAKE_CURRENT_LIST_DIR}/vendor/opus1.4/src/celt
        ${CMAKE_CURRENT_LIST_DIR}/vendor/opus1.4/src/silk
        ${CMAKE_CURRENT_LIST_DIR}/vendor/opus1.4/src/silk/float
)

target_compile_definitions(nsx_opus PRIVATE
    OPUS_BUILD=1
    USE_ALLOCA=1
    HAVE_ALLOCA_H=1
)

target_compile_features(nsx_opus PUBLIC c_std_11)

install(DIRECTORY
    ${CMAKE_CURRENT_LIST_DIR}/includes-api/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/nsx/modules/nsx-opus/includes-api
)

install(TARGETS nsx_opus EXPORT nsxTargets)
