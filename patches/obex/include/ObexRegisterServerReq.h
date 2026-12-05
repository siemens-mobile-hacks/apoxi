#pragma once
#include <Kernel/Types.hpp>

struct ObexRegisterServerReq {
	UINT8 pad_0[4];
	UINT8 *header_buffer;
	UINT16 header_buffer_size;
};

static_assert(__builtin_offsetof(ObexRegisterServerReq, header_buffer) == 0x4, "ObexRegisterServerReq layout");
static_assert(__builtin_offsetof(ObexRegisterServerReq, header_buffer_size) == 0x8, "ObexRegisterServerReq layout");
