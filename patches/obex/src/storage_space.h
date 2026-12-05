#pragma once
#include <stdint.h>

class WString;

struct FsStorageSpace {
	uint32_t free;
	uint32_t used;
};

bool FsGetStorageSpace(const WString &device_id, FsStorageSpace &space);
