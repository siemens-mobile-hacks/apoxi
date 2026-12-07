#pragma once
#include <Kernel/Types.hpp>

struct FatRequest {
	UINT8 pad_0[0x40];
	UINT8 code;
	UINT8 pad_41[1];
	INT16 drive;
	void *buffer;
	UINT8 pad_48[0x54];
	UINT32 result;
};

static_assert(__builtin_offsetof(FatRequest, code) == 0x40, "FatRequest layout");
static_assert(__builtin_offsetof(FatRequest, drive) == 0x42, "FatRequest layout");
static_assert(__builtin_offsetof(FatRequest, buffer) == 0x44, "FatRequest layout");
static_assert(__builtin_offsetof(FatRequest, result) == 0x9c, "FatRequest layout");
static_assert(sizeof(FatRequest) == 0xa0, "FatRequest layout");
