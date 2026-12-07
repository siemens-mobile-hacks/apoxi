#pragma once
#include <Kernel/Types.hpp>

struct BtPlatformPool {
	UINT8 *next;
	UINT8 *end;
};

static_assert(sizeof(BtPlatformPool) == 8, "BtPlatformPool size");

extern "C" BtPlatformPool bt_platform_pool;
