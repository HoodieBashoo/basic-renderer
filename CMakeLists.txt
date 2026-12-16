cmake_minimum_required(VERSION 3.25)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib/")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib/")


project(BasicRenderer)
add_executable(basic-renderer "src/main.cpp" "src/math.cpp" "src/shader.cpp" "include/mesh.hpp" "src/mesh.cpp" "src/window.cpp" "src/input.cpp")
target_include_directories(
	basic-renderer PUBLIC 
	"${CMAKE_CURRENT_SOURCE_DIR}/include/" 
	"${CMAKE_CURRENT_SOURCE_DIR}/external/GLEW/include/" 
	"${CMAKE_CURRENT_SOURCE_DIR}/external/GLM/" 
)

find_package(OpenGL REQUIRED)
add_subdirectory(
	"${CMAKE_CURRENT_SOURCE_DIR}/external/GLFW/" 
)
target_link_libraries(
	basic-renderer PRIVATE 
	OpenGL::GL 
	"${CMAKE_CURRENT_SOURCE_DIR}/external/GLEW/glew32s.lib" 
	glfw 
)
