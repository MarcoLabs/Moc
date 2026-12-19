cmake_minimum_required(VERSION 3.16)
project(app LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(GLOB_RECURSE MOC_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/moc/src/*.cpp)
file(GLOB_RECURSE MOC_HEADERS CONFIGURE_DEPENDS
	${CMAKE_SOURCE_DIR}/moc/include/*.h
	${CMAKE_SOURCE_DIR}/moc/include/*.hpp
	${CMAKE_SOURCE_DIR}/moc/src/*.h
	${CMAKE_SOURCE_DIR}/moc/src/*.hpp
)

set(MOC_INCLUDE_DIRS)
foreach(header ${MOC_HEADERS})
	get_filename_component(header_dir ${header} DIRECTORY)
	list(APPEND MOC_INCLUDE_DIRS ${header_dir})
endforeach()
list(REMOVE_DUPLICATES MOC_INCLUDE_DIRS)

add_executable(mocc ${MOC_SOURCES})
target_include_directories(mocc PRIVATE ${MOC_INCLUDE_DIRS})

set(GEN_DIR ${CMAKE_BINARY_DIR}/gen)

function(moc_generate out_var base_dir out_dir)
	set(generated)
	foreach(input ${ARGN})
		file(RELATIVE_PATH rel ${base_dir} ${input})
		set(output ${out_dir}/${rel})
		get_filename_component(output_dir ${output} DIRECTORY)
		add_custom_command(
			OUTPUT ${output}
			COMMAND ${CMAKE_COMMAND} -E make_directory ${output_dir}
			COMMAND mocc ${input} ${output}
			DEPENDS mocc ${input}
			VERBATIM
		)
		list(APPEND generated ${output})
	endforeach()
	set(${out_var} ${generated} PARENT_SCOPE)
endfunction()

file(GLOB_RECURSE APP_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.cpp)
file(GLOB_RECURSE APP_HEADERS CONFIGURE_DEPENDS
	${CMAKE_SOURCE_DIR}/include/*.h
	${CMAKE_SOURCE_DIR}/include/*.hpp
)

moc_generate(GEN_SOURCES ${CMAKE_SOURCE_DIR}/src ${GEN_DIR}/src ${APP_SOURCES})
moc_generate(GEN_HEADERS ${CMAKE_SOURCE_DIR}/include ${GEN_DIR}/include ${APP_HEADERS})

add_executable(app ${GEN_SOURCES} ${GEN_HEADERS})
target_include_directories(app PRIVATE ${GEN_DIR}/include)