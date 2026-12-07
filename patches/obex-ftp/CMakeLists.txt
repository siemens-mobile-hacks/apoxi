cmake_minimum_required(VERSION 3.20)
set(CMAKE_TOOLCHAIN_FILE "${CMAKE_CURRENT_LIST_DIR}/../../cmake/toolchain.cmake")
project(apoxi_patch_obex-ftp LANGUAGES C CXX ASM)
include(ApoxiPatch)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(OBEX_FIRMWARES 705PVA57 705PVA58 VS7VQ21A)
set(OBEX_SOURCES
	src/bind_retry.cpp
	src/capability.cpp
	src/conndisc.cpp
	src/folder_listing.cpp
	src/FsFileBinData.cpp
	src/FsFileSink.cpp
	src/FsTextData.cpp
	src/fs_handlers.cpp
	src/fs_path.cpp
	src/goep_buffers.cpp
	src/storage_space.cpp)

foreach(firmware IN LISTS OBEX_FIRMWARES)
	apoxi_patch(obex-ftp_${firmware}
		VENDOR Panasonic
		FIRMWARE ${firmware}
		SOURCES ${OBEX_SOURCES} targets/${firmware}/hooks.S
		SYMBOLS targets/${firmware}/firmware.ld)
	target_include_directories(obex-ftp_${firmware} PRIVATE include src)
	target_compile_options(obex-ftp_${firmware} PRIVATE
		$<$<COMPILE_LANGUAGE:CXX>:-Wall -Wextra -Wno-unused-parameter -Wno-invalid-offsetof>)
endforeach()
