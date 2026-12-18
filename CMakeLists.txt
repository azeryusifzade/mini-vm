cmake_minimum_required(VERSION 3.20)

project(
    MiniVM
    VERSION 1.0.0
    DESCRIPTION "Simple bytecode interpreter VM"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/src/*.cc"
    "${PROJECT_SOURCE_DIR}/src/*.cpp"
    "${PROJECT_SOURCE_DIR}/src/*.cxx"
)

add_executable(mvm
    ${SOURCES}
        src/debug.cpp
        include/debug.hpp
)

target_include_directories(mvm PRIVATE
    "${PROJECT_SOURCE_DIR}/include"
)

target_compile_options(mvm PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -O3
)