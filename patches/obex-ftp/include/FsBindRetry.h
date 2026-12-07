#pragma once
#include <Obex/ObexConfig.hpp>
#include <Obex/ObexTypes.hpp>

struct FsBindRetry {
	UINT8 state : 3;
	ObexTransportId transport : 4;
	BOOLEAN retried : 1;
};

static_assert(sizeof(FsBindRetry) == 1, "FsBindRetry size");
static_assert(APOXI_OBEX_MAX_NO_TRANSPORTS <= 16, "FsBindRetry::transport width");
