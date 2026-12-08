#pragma once
#include <Kernel/Types.hpp>

struct MsFileHeader {
	UINT8 pad_0[0x10];
	UINT32 data_size;
	UINT8 pad_14[0x68 - 0x14];
};

static_assert(__builtin_offsetof(MsFileHeader, data_size) == 0x10, "MsFileHeader layout");
static_assert(sizeof(MsFileHeader) == 0x68, "MsFileHeader size");
