find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(IMGUI REQUIRED IMPORTED_TARGET imgui)

add_executable(visualizer main.cpp)
target_link_libraries(visualizer PRIVATE
  avialib
  PkgConfig::IMGUI
  glfw
  OpenGL::GL
)
