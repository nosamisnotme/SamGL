# CMakeList.txt : CMake project for SamGL, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.10)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
  set(CMAKE_WIN32_EXECUTABLE TRUE)
endif()

project ("SamGL_CUBE")

# Add source to this project's executable.
add_executable (SamGL_CUBE "SamGL.cpp" "SamGL.h" "DemoCube.cpp" "Helper.h" "Window.h" "Window.cpp" "Framebuffer.h" "Framebuffer.cpp" "MathHelper.h" "Object.h" "Cube.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET SamGL_CUBE PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
