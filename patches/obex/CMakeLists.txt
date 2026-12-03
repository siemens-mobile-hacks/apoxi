cmake_minimum_required(VERSION 3.20)
set(CMAKE_TOOLCHAIN_FILE "${CMAKE_CURRENT_LIST_DIR}/../../cmake/toolchain.cmake")
project(apoxi_patch_obex LANGUAGES C CXX ASM)
include(ApoxiPatch)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(OBEX_FIRMWARES 705PVA57 705PVA58)
set(OBEX_SOURCES
	src/conndisc.cpp
	src/folder_listing.cpp
	src/fs_handlers.cpp
	src/fs_path.cpp
	src/pfe_database.cpp
	src/PfeCategory.cpp
	src/PfeDirectoryIterator.cpp
	src/PfeEntryReader.cpp
	src/PfeFile.cpp
	src/PfeNode.cpp
	src/PfeStorageDevice.cpp)

foreach(firmware IN LISTS OBEX_FIRMWARES)
	apoxi_patch(obex_${firmware}
		VENDOR Panasonic
		FIRMWARE ${firmware}
		SOURCES ${OBEX_SOURCES} targets/${firmware}/hooks.S
		SYMBOLS targets/${firmware}/firmware.ld)
	target_include_directories(obex_${firmware} PRIVATE include src)
	target_compile_options(obex_${firmware} PRIVATE
		$<$<COMPILE_LANGUAGE:CXX>:-Wall -Wextra -Wno-unused-parameter -Wno-invalid-offsetof>)
endforeach()
