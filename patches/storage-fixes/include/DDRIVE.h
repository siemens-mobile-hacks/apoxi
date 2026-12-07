#pragma once
#include <Kernel/Types.hpp>

struct DDRIVE {
	UINT8 pad_0[0x10];
	UINT32 rootblock;
	UINT8 pad_14[0x18];
	UINT32 firstclblock;
	UINT8 pad_30[0x2c];
	UINT32 maxfindex;
	INT16 fasize;
	UINT8 pad_62[0x26];
};

static_assert(__builtin_offsetof(DDRIVE, rootblock) == 0x10, "DDRIVE layout");
static_assert(__builtin_offsetof(DDRIVE, firstclblock) == 0x2c, "DDRIVE layout");
static_assert(__builtin_offsetof(DDRIVE, maxfindex) == 0x5c, "DDRIVE layout");
static_assert(__builtin_offsetof(DDRIVE, fasize) == 0x60, "DDRIVE layout");
static_assert(sizeof(DDRIVE) == 0x88, "DDRIVE layout");
