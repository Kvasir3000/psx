cmake_minimum_required(VERSION 3.21) 

project(psx VERSION 1.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

file(GLOB VULKAN_HEADERS
	"inc/vulkan/*.h"
	"inc/vulkan/*.hpp"
	"inc/vk_video/*.*"
)

file(GLOB SDL3_HEADERS
	"inc/SDL3/*.*"
)

file(GLOB IMGUI_HEADERS
	"inc/imgui/*.h"
)

file(GLOB IMGUI_CPP
	"inc/imgui/*.cpp"
)

set(CPU_SOURCES
	src/cpu/cpu.cpp
	src/cpu/instruction.cpp
	src/cpu/alu.cpp 
	src/cpu/gte.cpp
	src/cpu/cop0.cpp

	inc/cpu/instruction.h
	inc/cpu/opcodes.h
	inc/cpu/gte.h
	inc/cpu/cop.h
	inc/cpu/decoder.h
	inc/cpu/cpu.h
	inc/cpu/operands.h
	inc/cpu/cop0.h
)

set(TEST_SOURCES
   tests/test.cpp
   tests/testbuilder.cpp

   tests/test.h
   tests/testsuits.h
   tests/testbuilder.h
   tests/registermap.h
)

set(DISASSEMBLY_SOURCES
   disassembly/disassembly.cpp
   disassembly/disassembly.h
)

set(DEBUGGER_SOURCES
   src/debugger/debugger.cpp
   src/debugger/gui_debugger.cpp

   inc/debugger/debugger.h
   inc/debugger/gui_debugger.h
)
set(CONSTANTS_SOURCES
   inc/constants/debugger_constants.h
   inc/constants/cpu_constants.h
   inc/constants/gte_constants.h
   inc/constants/memory_map_constants.h
)

set(SOURCES
   ${CPU_SOURCES}
   ${DEBUGGER_SOURCES}
   ${DISASSEMBLY_SOURCES}
   ${TEST_SOURCES}
   ${CONSTANTS_SOURCES}
   src/main.cpp
   src/psx.cpp 
   src/context.cpp
   src/bus.cpp 
   inc/bus.h
   inc/context.h
   inc/psx.h
   ${VULKAN_HEADERS}
   ${SDL3_HEADERS}
   ${IMGUI_HEADERS}
   ${IMGUI_CPP}
)

add_executable(psx ${SOURCES})

set(SDL3
	"${CMAKE_CURRENT_SOURCE_DIR}/lib/SDL3.lib"
)

set(VULKAN
	"${CMAKE_CURRENT_SOURCE_DIR}/lib/vulkan-1.lib"
)

target_link_libraries(psx ${SDL3} ${VULKAN})

include_directories(inc)
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${SOURCES})
