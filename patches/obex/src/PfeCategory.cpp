#include "PfeCategory.h"
#include "obex.h"

const PfeCategory PFE_CATEGORIES[] = {
	{L"Pictures", FOLDER_PICTURES, 2},
	{L"Sounds", FOLDER_SOUNDS, 3},
	{L"Videos", FOLDER_VIDEOS, 6},
#if !defined(PANASONIC_VS7VQ21A)
	{L"Games", FOLDER_GAMES, 0x25},
	{L"Templates", FOLDER_TEMPLATES, 0x26},
#endif
};

const uint32_t PFE_CATEGORY_COUNT = sizeof(PFE_CATEGORIES) / sizeof(PFE_CATEGORIES[0]);

bool PfeIsCategoryFolder(uint16_t folder) {
	for (uint32_t i = 0; i < PFE_CATEGORY_COUNT; i++) {
		if (PFE_CATEGORIES[i].folder == folder)
			return true;
	}
	return false;
}
