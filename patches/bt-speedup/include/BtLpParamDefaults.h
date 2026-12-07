#pragma once
#include <Kernel/Types.hpp>

struct BtLpParamDefaults {
	UINT16 pad_0[2];
	UINT16 values[7];
};

static_assert(__builtin_offsetof(BtLpParamDefaults, values) == 4, "BtLpParamDefaults layout");

extern "C" const BtLpParamDefaults bt_lp_param_defaults;
