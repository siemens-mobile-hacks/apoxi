cmake_minimum_required(VERSION 3.20)
set(CMAKE_TOOLCHAIN_FILE "${CMAKE_CURRENT_LIST_DIR}/../../cmake/toolchain.cmake")
project(apoxi_patch_storage-fixes LANGUAGES C CXX ASM)
include(ApoxiPatch)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(STORAGE_FIRMWARES 705PVA57 705PVA58 VS7VQ21A)
set(STORAGE_SOURCES
	src/ffs_reserved_space.cpp
	src/ffs_storage_device.cpp)
set(STORAGE_SOURCES_705PVA57
	src/fat_media_name.cpp
	src/fat_volume_label.cpp
	src/storage_volume_size.cpp)
set(STORAGE_SOURCES_705PVA58 ${STORAGE_SOURCES_705PVA57})

foreach(firmware IN LISTS STORAGE_FIRMWARES)
	apoxi_patch(storage-fixes_${firmware}
		VENDOR Panasonic
		FIRMWARE ${firmware}
		SOURCES ${STORAGE_SOURCES} ${STORAGE_SOURCES_${firmware}} targets/${firmware}/hooks.S
		SYMBOLS targets/${firmware}/firmware.ld)
	target_include_directories(storage-fixes_${firmware} PRIVATE include)
	target_compile_options(storage-fixes_${firmware} PRIVATE
		$<$<COMPILE_LANGUAGE:CXX>:-Wall -Wextra -Wno-unused-parameter -Wno-invalid-offsetof>)
endforeach()
