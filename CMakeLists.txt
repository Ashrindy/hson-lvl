cmake_minimum_required(VERSION 3.20)

project("hson-lvl")

set(HSON_LVL_TOOLS ${CMAKE_SOURCE_DIR}/tools)

add_subdirectory("src")
add_subdirectory("external")
