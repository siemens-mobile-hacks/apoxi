#pragma once
#include <Kernel/Types.hpp>

struct GoepConfig {
	UINT16 resend_delay;
	UINT8 pad_2[2];
	UINT16 max_packet;
	UINT8 pad_6[0xc - 0x6];
};

static_assert(__builtin_offsetof(GoepConfig, max_packet) == 4, "GoepConfig layout");
static_assert(sizeof(GoepConfig) == 0xc, "GoepConfig size");

extern "C" GoepConfig goep_config;
