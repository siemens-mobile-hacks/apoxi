#pragma once
#include <Kernel/Types.hpp>

struct TwuMessage {
	UINT8 pad_0[2];
	UINT16 type;
	UINT8 *command;
};

static_assert(__builtin_offsetof(TwuMessage, type) == 2, "TwuMessage layout");
static_assert(__builtin_offsetof(TwuMessage, command) == 4, "TwuMessage layout");
