cmake_minimum_required(VERSION 3.20)
project(AviationLibrary LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS off)
set(CMAKE_C_STANDARD 11)
set(CMAKE_BUILD_TYPE Debug)

# generate compile commands for clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS on)


add_library(avialib
  src/aircraft.cpp
  src/engine.cpp
  src/dynamics.cpp
)
target_include_directories(avialib PUBLIC include)

add_subdirectory(visualizer)

