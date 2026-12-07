cmake_minimum_required(VERSION 3.20)
set(CMAKE_TOOLCHAIN_FILE "${CMAKE_CURRENT_LIST_DIR}/../../cmake/toolchain.cmake")
project(apoxi_patch_mystuff-unlimited LANGUAGES C CXX ASM)
include(ApoxiPatch)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(MYSTUFF_FIRMWARES 705PVA57 705PVA58 VS7VQ21A)
set(MYSTUFF_SOURCES
	src/pfe_database.cpp
	src/pfe_file_info.cpp
	src/PfeCategory.cpp
	src/PfeDirectoryIterator.cpp
	src/PfeEntryReader.cpp
	src/PfeFile.cpp
	src/PfeNode.cpp
	src/PfeStorageDevice.cpp
	src/pfe_thumbnail.cpp)
set(MYSTUFF_SOURCES_VS7VQ21A
	src/PfeThumbnailThreadlet.cpp)

foreach(firmware IN LISTS MYSTUFF_FIRMWARES)
	apoxi_patch(mystuff-unlimited_${firmware}
		VENDOR Panasonic
		FIRMWARE ${firmware}
		SOURCES ${MYSTUFF_SOURCES} ${MYSTUFF_SOURCES_${firmware}} targets/${firmware}/hooks.S
		SYMBOLS targets/${firmware}/firmware.ld)
	target_include_directories(mystuff-unlimited_${firmware} PRIVATE include src)
	target_compile_options(mystuff-unlimited_${firmware} PRIVATE
		$<$<COMPILE_LANGUAGE:CXX>:-Wall -Wextra -Wno-unused-parameter -Wno-invalid-offsetof>)
endforeach()
