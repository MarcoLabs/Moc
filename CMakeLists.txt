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

if(NOT CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
	return()
endif()

target_compile_features(mocc PRIVATE cxx_std_23)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
	set(CMAKE_CXX_STANDARD 23)
	set(CMAKE_CXX_STANDARD_REQUIRED ON)
	set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

endif()
