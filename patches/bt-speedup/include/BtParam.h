#pragma once
#include <Kernel/Types.hpp>

struct BtParam {
	UINT16 id;
	UINT8 pad_2[2];
	INT32 value;
};

static_assert(sizeof(BtParam) == 8, "BtParam size");
