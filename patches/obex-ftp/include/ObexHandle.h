#pragma once
#include <Kernel/Types.hpp>

struct ObexHandle {
	UINT8 pad_0[8];
	UINT8 *buffer;
	UINT16 buffer_room;
	UINT8 pad_e[0x24 - 0xe];
	BOOLEAN is_client;
	UINT8 pad_25[0x50 - 0x25];
};

static_assert(__builtin_offsetof(ObexHandle, buffer) == 0x8, "ObexHandle layout");
static_assert(__builtin_offsetof(ObexHandle, buffer_room) == 0xc, "ObexHandle layout");
static_assert(__builtin_offsetof(ObexHandle, is_client) == 0x24, "ObexHandle layout");
static_assert(sizeof(ObexHandle) == 0x50, "ObexHandle size");

extern "C" ObexHandle obex_handles[];
