cmake_minimum_required(VERSION 3.20)

include(FetchContent)

FetchContent_Declare(
    pybind11
    GIT_REPOSITORY https://github.com/pybind/pybind11.git
    GIT_TAG v2.13.6
)

FetchContent_MakeAvailable(pybind11)

pybind11_add_module(
    route_optimizer_cpp
    bindings/bindings.cpp
)

target_include_directories(
    route_optimizer_cpp
    PRIVATE
    ${CMAKE_SOURCE_DIR}/cpp-core/include
)

target_link_libraries(
    route_optimizer_cpp
    PRIVATE
    route_optimizer_core
)