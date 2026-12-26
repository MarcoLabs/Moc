cmake_minimum_required(VERSION 3.20)
project(mocc LANGUAGES CXX)

set(MOCC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/moc")

file(GLOB_RECURSE MOC_SOURCES CONFIGURE_DEPENDS "${MOCC_DIR}/src/*.cpp")
file(GLOB_RECURSE MOC_HEADERS CONFIGURE_DEPENDS
	"${MOCC_DIR}/include/*.h"
	"${MOCC_DIR}/include/*.hpp"
	"${MOCC_DIR}/src/*.h"
	"${MOCC_DIR}/src/*.hpp"
)

set(MOC_INCLUDE_DIRS)
foreach(header ${MOC_HEADERS})
	get_filename_component(header_dir ${header} DIRECTORY)
	list(APPEND MOC_INCLUDE_DIRS ${header_dir})
endforeach()
list(REMOVE_DUPLICATES MOC_INCLUDE_DIRS)

add_executable(mocc ${MOC_SOURCES})
target_include_directories(mocc PRIVATE ${MOC_INCLUDE_DIRS})
target_compile_features(mocc PRIVATE cxx_std_23)

if(NOT CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
	return()
endif()

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(EXAMPLE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/example")
set(EXAMPLE_INPUT "${EXAMPLE_DIR}/main.cpp")
set(GEN_DIR "${CMAKE_CURRENT_BINARY_DIR}/gen")
set(EXAMPLE_OUTPUT "${GEN_DIR}/main.gen.cpp")

add_custom_command(
	OUTPUT "${EXAMPLE_OUTPUT}"
	COMMAND ${CMAKE_COMMAND} -E make_directory "${GEN_DIR}"
	COMMAND mocc "${EXAMPLE_INPUT}" "${EXAMPLE_OUTPUT}"
	DEPENDS mocc "${EXAMPLE_INPUT}"
	COMMENT "mocc: example/main.cpp -> gen/main.gen.cpp"
	VERBATIM
)

add_executable(example "${EXAMPLE_OUTPUT}")
target_include_directories(example PRIVATE "${EXAMPLE_DIR}")