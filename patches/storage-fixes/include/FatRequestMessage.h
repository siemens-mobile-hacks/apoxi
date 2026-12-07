#pragma once
#include <Kernel/Types.hpp>

struct FatRequestMessage {
	UINT32 request;
	UINT32 pad_4[3];
};

static_assert(sizeof(FatRequestMessage) == 0x10, "FatRequestMessage size");
