#pragma once
#include <stdint.h>

class WString;

bool FsGetFreeSpace(const WString &device_id, uint32_t &free_bytes);
