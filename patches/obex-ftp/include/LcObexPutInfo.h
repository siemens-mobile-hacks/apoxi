#pragma once
#include <Auxiliary/WString.hpp>

class DataSink;

struct LcObexPutInfo {
	UINT8 code;
	UINT8 mode;
	UINT8 flag;
	UINT8 fs_mode;
	union {
		UINT32 length;
		DataSink *fs_sink;
	};
	WString name;
	UINT16 id;
};

static_assert(sizeof(LcObexPutInfo) == 0x10, "LcObexPutInfo size");
