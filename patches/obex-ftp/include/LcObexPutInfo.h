#pragma once
#include <Auxiliary/WString.hpp>
#include <FsBindRetry.h>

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
	FsBindRetry bind_retry;
};

static_assert(__builtin_offsetof(LcObexPutInfo, bind_retry) == 0xe, "LcObexPutInfo layout");
static_assert(sizeof(LcObexPutInfo) == 0x10, "LcObexPutInfo size");
