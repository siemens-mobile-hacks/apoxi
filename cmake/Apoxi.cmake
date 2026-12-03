include_guard(GLOBAL)

find_package(Python3 REQUIRED COMPONENTS Interpreter)

set(APOXI_FULLFLASH_DIR "${APOXI_ROOT_DIR}/../apoxi-fullflashes" CACHE PATH "fullflashes as <vendor>/<firmware>.bin")

if (NOT TARGET apoxi_layout_check)
	add_custom_target(apoxi_layout_check
		COMMAND ${CMAKE_COMMAND} -E env TMPDIR=$ENV{TMPDIR}
			${Python3_EXECUTABLE} "${APOXI_ROOT_DIR}/tools/layout_snapshot.py" check
		COMMENT "APOXI layout snapshots"
		VERBATIM)
endif()

function(apoxi_firmware_dir out firmware)
	set(dir "${APOXI_ROOT_DIR}/targets/${firmware}")
	if (NOT EXISTS "${dir}/apoxi.ld")
		message(FATAL_ERROR "Unknown firmware '${firmware}' (${dir}/apoxi.ld)")
	endif()
	set(${out} "${dir}" PARENT_SCOPE)
endfunction()

function(apoxi_fullflash out vendor firmware)
	set(path "${APOXI_FULLFLASH_DIR}/${vendor}/${firmware}.bin")
	if (NOT EXISTS "${path}")
		message(FATAL_ERROR "fullflash of ${firmware} not found: ${path} (set APOXI_FULLFLASH_DIR)")
	endif()
	set(${out} "${path}" PARENT_SCOPE)
endfunction()

function(apoxi_target target vendor firmware)
	apoxi_firmware_dir(fw_dir "${firmware}")
	string(TOUPPER "${vendor}_${firmware}" firmware_define)
	target_compile_definitions(${target} PRIVATE ${firmware_define})
	add_dependencies(${target} apoxi_layout_check)
	target_include_directories(${target} PRIVATE "${fw_dir}/include" "${APOXI_ROOT_DIR}/stub" "${APOXI_INCLUDE_DIR}")
	target_include_directories(${target} SYSTEM PRIVATE "${APOXI_GCC_INCLUDE}" "${APOXI_LIBC_INCLUDE}")
	target_compile_options(${target} PRIVATE
		"$<$<COMPILE_LANGUAGE:C,CXX>:SHELL:-include ${fw_dir}/include/apoxi_config.h>"
		"$<$<COMPILE_LANGUAGE:C,CXX>:SHELL:-include ${APOXI_INCLUDE_DIR}/ApoxiFeatures.hpp>"
		"$<$<COMPILE_LANGUAGE:C,CXX>:SHELL:-include ${APOXI_ROOT_DIR}/stub/apoxi_gcc.h>")
	target_link_options(${target} PRIVATE "-Wl,-T,${fw_dir}/apoxi.ld")
	set_property(TARGET ${target} APPEND PROPERTY LINK_DEPENDS "${fw_dir}/apoxi.ld")
	target_link_libraries(${target} PRIVATE gcc)
endfunction()
