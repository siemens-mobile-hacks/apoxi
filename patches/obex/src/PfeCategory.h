#pragma once
#include <stdint.h>

struct PfeCategory {
	const wchar_t *name;
	uint16_t folder;
	uint16_t type;
};

extern const PfeCategory PFE_CATEGORIES[];
extern const uint32_t PFE_CATEGORY_COUNT;

bool PfeIsCategoryFolder(uint16_t folder);
