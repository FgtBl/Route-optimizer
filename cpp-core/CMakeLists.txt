cmake_minimum_required(VERSION 3.20)

project(
    GeneticRouteOptimizer
    VERSION 1.0
    LANGUAGES CXX
)

if(UNIX)
    set(CMAKE_POSITION_INDEPENDENT_CODE ON)
endif()

# ==========================================
# Windows + vcpkg
# ==========================================

if(WIN32)

    set(
        CMAKE_TOOLCHAIN_FILE
        "C:/vcpkg/scripts/buildsystems/vcpkg.cmake"
        CACHE STRING ""
    )

    set(
        VCPKG_TARGET_TRIPLET
        "x64-windows"
        CACHE STRING ""
    )

    set(
        CMAKE_PREFIX_PATH
        "C:/vcpkg/installed/x64-windows"
        CACHE PATH ""
    )

endif()

# ==========================================
# Settings
# ==========================================

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ==========================================
# OpenCL
# ==========================================

find_package(OpenCL REQUIRED)

# ==========================================
# Includes
# ==========================================

include_directories(
    include
)

# ==========================================
# Sources
# ==========================================

file(
    GLOB_RECURSE
    SOURCES
    src/*.cpp
)

# ==========================================
# Core library
# ==========================================

add_library(
    route_optimizer_core
    STATIC
    ${SOURCES}
)

target_link_libraries(
    route_optimizer_core
    PUBLIC
    OpenCL::OpenCL
)

# ==========================================
# Tests
# ==========================================

option(
    BUILD_TESTS
    "Build unit tests"
    ON
)

if(BUILD_TESTS)

    enable_testing()

    add_subdirectory(
        tests
    )

endif()

# ==========================================
# Main executable
# ==========================================

add_executable(
    route_optimizer
    src/main.cpp
)

target_link_libraries(
    route_optimizer
    PRIVATE
    route_optimizer_core
    OpenCL::OpenCL
)

# ==========================================
# Copy OpenCL kernel
# ==========================================

add_custom_command(
    TARGET route_optimizer
    POST_BUILD

    COMMAND
    ${CMAKE_COMMAND}
    -E make_directory
    $<TARGET_FILE_DIR:route_optimizer>/kernels

    COMMAND
    ${CMAKE_COMMAND}
    -E copy
    ${CMAKE_CURRENT_SOURCE_DIR}/kernels/fitness.cl
    $<TARGET_FILE_DIR:route_optimizer>/kernels/fitness.cl
)

# ==========================================
# OpenCL diagnostic utility
# ==========================================

add_executable(
    opencl_info
    src/opencl_info.cpp
)

target_link_libraries(
    opencl_info
    PRIVATE
    OpenCL::OpenCL
)