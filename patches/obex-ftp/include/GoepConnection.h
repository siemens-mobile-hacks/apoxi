#pragma once
#include <Kernel/Types.hpp>

struct GoepConnection {
	UINT8 pad_0[0x2c];
	UINT8 *buffer;
	UINT8 pad_30[0x44 - 0x30];
};

static_assert(__builtin_offsetof(GoepConnection, buffer) == 0x2c, "GoepConnection layout");
static_assert(sizeof(GoepConnection) == 0x44, "GoepConnection size");

extern "C" GoepConnection *goep_connections;
