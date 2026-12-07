#pragma once
#include <Kernel/Types.hpp>

struct BLKBUFF {
	UINT8 *data;
};

static_assert(__builtin_offsetof(BLKBUFF, data) == 0, "BLKBUFF layout");
