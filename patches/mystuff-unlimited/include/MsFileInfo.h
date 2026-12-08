#pragma once
#include <MsDateTime.h>

struct MsFileInfo {
	UINT16 id;
	UINT16 folder;
	UINT16 type;
	UINT8 pad_6[2];
	UINT32 size;
	MsDateTime date;
	UINT8 pad_14[4];
	WCHAR name[MS_NAME_CHARS];
	UINT16 format;
	UINT8 drm;
	UINT8 pad_after_drm[MS_FILE_INFO_SIZE - 0x18 - MS_NAME_CHARS * 2 - 3];
};

static_assert(__builtin_offsetof(MsFileInfo, size) == 0x8, "MsFileInfo layout");
static_assert(__builtin_offsetof(MsFileInfo, name) == 0x18, "MsFileInfo layout");
static_assert(__builtin_offsetof(MsFileInfo, drm) == 0x18 + MS_NAME_CHARS * 2 + 2, "MsFileInfo layout");
static_assert(sizeof(MsFileInfo) == MS_FILE_INFO_SIZE, "MsFileInfo size");
