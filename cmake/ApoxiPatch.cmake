include_guard(GLOBAL)

find_program(ELF2VKP elf2vkp REQUIRED)
include(Apoxi)

function(_apoxi_patch_linker_script out)
	set(places "")
	set(free "")
	foreach(src IN LISTS ARGN)
		get_filename_component(src "${src}" ABSOLUTE)
		if (NOT src MATCHES "\\.S$")
			continue()
		endif()
		set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${src}")
		file(STRINGS "${src}" free_lines REGEX "^[ \t]*PATCH_FREE[ \t]")
		foreach(line IN LISTS free_lines)
			if (NOT line MATCHES "^[ \t]*PATCH_FREE[ \t]+(0[xX][0-9A-Fa-f]+)[ \t]*,[ \t]*(0[xX][0-9A-Fa-f]+)[ \t]*$")
				message(FATAL_ERROR "${src}: bad PATCH_FREE line: ${line}")
			endif()
			if (free)
				message(FATAL_ERROR "${src}: more than one PATCH_FREE line")
			endif()
			set(free "ORIGIN = ${CMAKE_MATCH_1}, LENGTH = ${CMAKE_MATCH_2}")
		endforeach()
		file(STRINGS "${src}" lines REGEX "^[ \t]*PATCH(_DATA)?[ \t]")
		foreach(line IN LISTS lines)
			if (NOT line MATCHES "^[ \t]*PATCH(_DATA)?[ \t]+([A-Za-z0-9_]+)[ \t]*,[ \t]*(0[xX][0-9A-Fa-f]+)[ \t]*,[ \t]*([0-9A-Fa-fxX]+)")
				message(FATAL_ERROR "${src}: bad PATCH line: ${line}")
			endif()
			set(name "${CMAKE_MATCH_2}")
			string(APPEND places
				"\t.patch.${name} ${CMAKE_MATCH_3} : { KEEP(*(.patch.${name})) }\n"
				"\tASSERT(SIZEOF(.patch.${name}) <= ${CMAKE_MATCH_4}, \"patch ${name} is too large\")\n")
		endforeach()
	endforeach()

	if (NOT free)
		message(FATAL_ERROR "no PATCH_FREE line in the assembler sources")
	endif()
	file(WRITE "${out}" "MEMORY {
	FREE_ROM (rx) : ${free}
}

SECTIONS {
${places}
	.text : {
		*(.text .text.*)
		*(.rodata .rodata.*)
		*(.glue_7 .glue_7t .vfp11_veneer .v4_bx)
	} > FREE_ROM

	.data : { *(.data .data.*) } > FREE_ROM
	.bss  : { *(.bss .bss.* COMMON) } > FREE_ROM
	ASSERT(SIZEOF(.data) == 0 && SIZEOF(.bss) == 0, \"patch has writable static data\")

	/DISCARD/ : { *(.ARM.exidx*) *(.ARM.extab*) *(.comment) *(.note*) *(.ARM.attributes) *(.init_array*) *(.fini_array*) }
}
")
endfunction()

function(apoxi_patch target)
	cmake_parse_arguments(P "" "VENDOR;FIRMWARE" "SOURCES;SYMBOLS" ${ARGN})
	apoxi_fullflash(fullflash "${P_VENDOR}" "${P_FIRMWARE}")

	set(symbols "")
	foreach(ld IN LISTS P_SYMBOLS)
		get_filename_component(ld "${ld}" ABSOLUTE)
		list(APPEND symbols "${ld}")
	endforeach()
	set(linker_script "${CMAKE_CURRENT_BINARY_DIR}/${target}.ld")
	_apoxi_patch_linker_script("${linker_script}" ${P_SOURCES})

	add_executable(${target} ${P_SOURCES})
	set_target_properties(${target} PROPERTIES SUFFIX ".elf" LINK_DEPENDS "${linker_script};${symbols}")
	apoxi_target(${target} "${P_VENDOR}" "${P_FIRMWARE}")
	target_include_directories(${target} PRIVATE "${APOXI_ROOT_DIR}/patches/include")
	target_compile_options(${target} PRIVATE
		"$<$<COMPILE_LANGUAGE:C,CXX,ASM>:SHELL:-include ${APOXI_ROOT_DIR}/patches/include/firmware_features.h>")
	foreach(ld IN LISTS symbols)
		target_link_options(${target} PRIVATE "-Wl,-T,${ld}")
	endforeach()
	target_link_options(${target} PRIVATE "-Wl,-T,${linker_script}" "-Wl,-Map,${target}.map")

	add_custom_command(TARGET ${target} POST_BUILD
		COMMAND ${ELF2VKP} --section-names --chunk-size 1024 -f "${fullflash}"
			-i "$<TARGET_FILE:${target}>" -o "${target}.vkp"
		COMMENT "elf2vkp ${target}.vkp")
endfunction()
