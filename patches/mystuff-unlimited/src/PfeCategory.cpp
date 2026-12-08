#include <my_stuff.h>
#include "PfeCategory.h"

namespace {

const uint16_t FOLDER_TEXT_TEMPLATES = 4;
const uint16_t FOLDER_JAVA = 5;
const uint16_t FOLDER_PICTURES = 9;
const uint16_t FOLDER_SOUNDS = 10;
const uint16_t FOLDER_VIDEOS = 11;
#if MS_HAS_GAMES_CATEGORY
const uint16_t FOLDER_GAMES = 0x27;
const uint16_t FOLDER_TEMPLATES = 0x28;
#endif

}

const PfeCategory PFE_CATEGORIES[] = {
	{L"Pictures", FOLDER_PICTURES, MsCategoryPictures},
	{L"Sounds", FOLDER_SOUNDS, MsCategorySounds},
	{L"Videos", FOLDER_VIDEOS, MsCategoryVideos},
#if MS_HAS_GAMES_CATEGORY
	{L"Games", FOLDER_GAMES, MsCategoryGames},
	{L"Templates", FOLDER_TEMPLATES, MsCategoryTemplates},
#endif
	{L"Text Templates", FOLDER_TEXT_TEMPLATES, MsCategoryTextTemplates},
	{L"Java", FOLDER_JAVA, MsCategoryJava},
	{L"Memory Card", MS_CARD_CATEGORY, MS_CARD_CATEGORY},
};

const uint32_t PFE_CATEGORY_COUNT = sizeof(PFE_CATEGORIES) / sizeof(PFE_CATEGORIES[0]);

bool PfeIsCategoryFolder(uint16_t folder) {
	for (uint32_t i = 0; i < PFE_CATEGORY_COUNT; i++) {
		if (PFE_CATEGORIES[i].folder == folder)
			return true;
	}
	return false;
}
