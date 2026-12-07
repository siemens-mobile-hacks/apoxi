#pragma once
#include <Auxiliary/WString.hpp>

struct LcObexGetInfo {
	UINT8 code;
	UINT8 mode;
	WString name;
	UINT16 id;
};
