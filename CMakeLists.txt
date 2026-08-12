# Setup project
cmake_minimum_required(VERSION 3.16 FATAL_ERROR)

# Glob all of our source files
# Except main.cpp, which gets special treatment in add_executable
file(GLOB C_SOURCE_FILES ${CMAKE_CURRENT_SOURCE_DIR}/src/**/*.c)
file(GLOB CPP_SOURCE_FILES ${CMAKE_CURRENT_SOURCE_DIR}/src/**/*.cpp)

set(ALL_SOURCE_FILES
  ${C_SOURCE_FILES}
  ${CPP_SOURCE_FILES}
)

set(ALL_INCLUDE_DIRS
  ${OPENGL_INCLUDE_DIR}
  ${OPENGL_EGL_INCLUDE_DIRS}
  include
  include/imgui
  include/loguru
)

set(ALL_COMPILE_DEFS
  WINDOW_NAME="${PROJECT_NAME}"
  LOGURU_WITH_STREAMS
)

# Project Setup
set(CMAKE_CXX_STANDARD 17)
project(gl_example VERSION 0.0.1 LANGUAGES CXX C)
add_executable(hw2 src/main.cpp)

# glm compile def
target_compile_definitions(hw2 PUBLIC GLM_ENABLE_EXPERIMENTAL)

# Add and link glfw3
find_package(glfw3 REQUIRED)
target_link_libraries(hw2 glfw)

# Add and link OpenGL
# Note that on macOS, we need to silence depracation warnings
find_package(OpenGL REQUIRED)
target_link_libraries(hw2 OpenGL::GL dl pthread)
target_compile_definitions(hw2 PUBLIC GL_SILENCE_DEPRECATION)

# Setup Build
target_sources(hw2 PRIVATE ${ALL_SOURCE_FILES})
target_include_directories(hw2 PRIVATE ${ALL_INCLUDE_DIRS})
target_compile_definitions(hw2 PUBLIC ${ALL_COMPILE_DEFS})
