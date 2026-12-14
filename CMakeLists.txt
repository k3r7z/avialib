cmake_minimum_required(VERSION 3.20)
project(AviationLibrary LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_C_STANDARD 11)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(glm REQUIRED)

add_library(avialib STATIC
  src/aircraft.cpp
  src/engine.cpp
  src/dynamics.cpp
)

target_include_directories(avialib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(avialib PUBLIC glm::glm)

target_compile_options(avialib PRIVATE -Wall -Wextra)
