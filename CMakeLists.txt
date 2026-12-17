cmake_minimum_required(VERSION 3.15)
project(PlaceFurnitureMod)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE CWSDK_SOURCES "CWSDK/*.cpp")
add_library(PlaceFurnitureMod SHARED main.cpp ${CWSDK_SOURCES})
target_include_directories(PlaceFurnitureMod PRIVATE .)
