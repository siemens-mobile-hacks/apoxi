#include "PfeCategory.h"
#include "obex.h"

const PfeCategory PFE_CATEGORIES[] = {
	{L"Pictures", FOLDER_PICTURES, 2},
	{L"Sounds", FOLDER_SOUNDS, 3},
	{L"Videos", FOLDER_VIDEOS, 6},
	{L"Games", FOLDER_GAMES, 0x25},
	{L"Templates", FOLDER_TEMPLATES, 0x26},
};

const uint32_t PFE_CATEGORY_COUNT = sizeof(PFE_CATEGORIES) / sizeof(PFE_CATEGORIES[0]);
