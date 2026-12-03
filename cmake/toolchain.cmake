include_guard(GLOBAL)

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

set(APOXI_TOOLCHAIN_PREFIX arm-none-eabi CACHE STRING "GNU Arm toolchain prefix")
set(CMAKE_C_COMPILER   ${APOXI_TOOLCHAIN_PREFIX}-gcc)
set(CMAKE_CXX_COMPILER ${APOXI_TOOLCHAIN_PREFIX}-g++)
set(CMAKE_ASM_COMPILER ${APOXI_TOOLCHAIN_PREFIX}-gcc)

get_filename_component(APOXI_ROOT_DIR "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
set(APOXI_INCLUDE_DIR "${APOXI_ROOT_DIR}/include" CACHE PATH "APOXI headers (APOXI 2.10.0)")

set(_apoxi_common
	-march=armv5te -mthumb -mthumb-interwork -msoft-float -mlittle-endian
	-mlong-calls
	-Os -ffreestanding -ffunction-sections -fdata-sections -fno-common -fno-builtin -fno-strict-aliasing
	-fshort-wchar -fshort-enums
	-Werror=undef -D_LIBC_LIMITS_H_
	-nostdlib -nostdinc
)
string(JOIN " " CMAKE_C_FLAGS_INIT   ${_apoxi_common})
string(JOIN " " CMAKE_ASM_FLAGS_INIT ${_apoxi_common})
string(JOIN " " CMAKE_CXX_FLAGS_INIT ${_apoxi_common}
	-nostdinc++ -fno-exceptions -fno-rtti -fno-threadsafe-statics -fno-use-cxa-atexit -fcheck-new
)
execute_process(COMMAND ${CMAKE_C_COMPILER} -print-file-name=include
	OUTPUT_VARIABLE _apoxi_gcc_include OUTPUT_STRIP_TRAILING_WHITESPACE)
set(APOXI_GCC_INCLUDE "${_apoxi_gcc_include}" CACHE PATH "GCC built-in headers")
set(APOXI_LIBC_INCLUDE "${APOXI_ROOT_DIR}/libc" CACHE PATH "declarations of the firmware libc")

set(CMAKE_EXE_LINKER_FLAGS_INIT "-nostdlib -nostartfiles -Wl,--gc-sections -Wl,--no-warn-rwx-segments")

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}")
