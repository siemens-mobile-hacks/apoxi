#pragma once

#define __return_address() __builtin_return_address(0)

typedef int ThemeId;

#if defined(__cplusplus)
#include <stdint.h>
#include <Kernel/Types.h>

static_assert(__is_same(uint8_t, UINT8) && __is_same(int8_t, INT8), "stdint must match the APOXI types");
static_assert(__is_same(uint16_t, UINT16) && __is_same(int16_t, INT16), "stdint must match the APOXI types");
static_assert(__is_same(uint32_t, UINT32) && __is_same(int32_t, INT32), "stdint must match the APOXI types");
#endif
