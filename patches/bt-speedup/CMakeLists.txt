cmake_minimum_required(VERSION 3.20)
set(CMAKE_TOOLCHAIN_FILE "${CMAKE_CURRENT_LIST_DIR}/../../cmake/toolchain.cmake")
project(apoxi_patch_bt-speedup LANGUAGES C CXX ASM)
include(ApoxiPatch)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(BT_FIRMWARES 705PVA57 705PVA58 VS7VQ21A)
set(BT_SOURCES_705PVA57 src/bt_bd_data.cpp)
set(BT_SOURCES_705PVA58 src/bt_bd_data.cpp)
set(BT_SOURCES_VS7VQ21A src/bt_params.cpp)

foreach(firmware IN LISTS BT_FIRMWARES)
	apoxi_patch(bt-speedup_${firmware}
		VENDOR Panasonic
		FIRMWARE ${firmware}
		SOURCES ${BT_SOURCES_${firmware}} targets/${firmware}/hooks.S
		SYMBOLS targets/${firmware}/firmware.ld)
	target_include_directories(bt-speedup_${firmware} PRIVATE include)
	target_compile_options(bt-speedup_${firmware} PRIVATE
		$<$<COMPILE_LANGUAGE:CXX>:-Wall -Wextra -Wno-unused-parameter -Wno-invalid-offsetof>)
endforeach()
