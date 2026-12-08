#pragma once
#include <Kernel/Types.hpp>

const UINT8 MS_DRM_NONE = 0;
#if MS_HAS_SINK_CONTENT_INFO
const UINT16 MS_CONTENT_BY_NAME = 1000;
#endif

enum MsCategory {
	MsCategoryPictures = 2,
	MsCategorySounds = 3,
	MsCategoryTextTemplates = 4,
	MsCategoryJava = 5,
	MsCategoryVideos = 6,
#if MS_HAS_GAMES_CATEGORY
	MsCategoryGames = 0x25,
	MsCategoryTemplates = 0x26,
#endif
};

enum MsResult {
	MsOk = 0,
	MsWritten = 2,
	MsTruncated = 9,
};

INT MsGetSubfolders(INT client, UINT16 *ids, UINT32 bytes, UINT32 &count, INT category_type);
INT MsGetFiles(INT client, UINT16 *ids, UINT32 bytes, UINT32 &count, INT folder);
#if MS_HAS_FREE_SPACE_BY_CATEGORY
INT MsGetFreeSpace(INT client, UINT32 &free_bytes, INT category_type, UINT32 *free_permille);
#else
INT MsGetFreeSpace(INT client, UINT32 &free_bytes);
#endif

extern UINT32 ms_capacity;
