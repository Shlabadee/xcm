cmake_minimum_required(VERSION 3.20)

project(XCM1
    VERSION 1.0.0
    LANGUAGES C
)

# Because Clangd is stupid.
# We need this to keep Clangd from showing a bunch of incorrect errors
# when including headers. Run CMake to fix the errors.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

# |-------|-------|-------|-------|
#             Sources
# |-------|-------|-------|-------|

set(XCM1_SOURCES
    src/rand/rand.c
)

set(XCM1_PUBLIC_HEADERS
    include/XCM_rand.h
)

# |-------|-------|-------|-------|
#          Shared library
# |-------|-------|-------|-------|

add_library(XCM1 SHARED
    ${XCM1_SOURCES}
    ${XCM1_PUBLIC_HEADERS}
)

set_target_properties(XCM1 PROPERTIES
    OUTPUT_NAME XCM1
    VERSION ${PROJECT_VERSION}
    SOVERSION 1
)

target_include_directories(XCM1
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_compile_features(XCM1 PUBLIC c_std_99)

# |-------|-------|-------|-------|
#          Static library
# |-------|-------|-------|-------|

add_library(XCM1-static STATIC
    ${XCM1_SOURCES}
    ${XCM1_PUBLIC_HEADERS}
)

set_target_properties(XCM1-static PROPERTIES
    OUTPUT_NAME XCM1
)

target_include_directories(XCM1-static
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_compile_features(XCM1-static PUBLIC c_std_99)

# |-------|-------|-------|-------|
#           Installation
# |-------|-------|-------|-------|

install(TARGETS XCM1 XCM1-static
    EXPORT XCM1Targets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(FILES ${XCM1_PUBLIC_HEADERS}
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/XCM1
)

# |-------|-------|-------|-------|
#          Package config
# |-------|-------|-------|-------|

configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/XCM1Config.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/XCM1Config.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/xcm1
)

install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/XCM1Config.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/xcm1
)

install(EXPORT XCM1Targets
    FILE XCM1Targets.cmake
    NAMESPACE XCM1::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/xcm1
)
