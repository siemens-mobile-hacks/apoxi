#pragma once
#include <Kernel/Types.hpp>

#if defined(PANASONIC_VS7VQ21A)
const INT MS_CLIENT_LCOBEX = 0x11;
#else
const INT MS_CLIENT_LCOBEX = 0x14;
#endif

const UINT8 MS_DRM_NONE = 0;
#if !defined(PANASONIC_VS7VQ21A)
const UINT16 MS_CONTENT_BY_NAME = 1000;
#endif

enum MsCategory {
	MsCategoryPictures = 2,
	MsCategorySounds = 3,
	MsCategoryVideos = 6,
#if !defined(PANASONIC_VS7VQ21A)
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
#if defined(PANASONIC_VS7VQ21A)
INT MsGetFreeSpace(INT client, UINT32 &free_bytes, INT category_type, UINT32 *free_permille);
#else
INT MsGetFreeSpace(INT client, UINT32 &free_bytes);
#endif

extern UINT32 ms_capacity;
