#
# OpenGL 32-bit wrapper used by Paranoia for GL extension hooks.
# It is a drop-in replacement for the system opengl32.dll and forwards
# the original exports to the real system library.
#

cmake_minimum_required(VERSION 3.9)
project(OPENGL32_WRAPPER)

add_library(opengl32_wrapper SHARED
	opengl32.cpp
	OtherOGL.cpp
	opengl32.def
)

target_link_libraries(opengl32_wrapper user32 gdi32 advapi32 winmm)

if(MSVC AND CMAKE_SIZEOF_VOID_P EQUAL 4)
	# The wrapper stomps OpenGL's __stdcall ABI and uses x86 naked thunks.
	target_compile_options(opengl32_wrapper PRIVATE /Gz)
endif()

set_target_properties(opengl32_wrapper PROPERTIES
	OUTPUT_NAME opengl32
	PREFIX ""
	POSITION_INDEPENDENT_CODE 1
)
