#pragma once
#include <MsDateTime.h>

#if defined(PANASONIC_VS7VQ21A)
const INT MS_NAME_CHARS = 0x1a;
#else
const INT MS_NAME_CHARS = 0x28;
#endif

struct MsFileInfo {
	UINT16 id;
	UINT16 folder;
	UINT16 type;
	UINT8 pad_6[2];
	UINT32 size;
	MsDateTime date;
	UINT8 pad_14[4];
	WCHAR name[MS_NAME_CHARS];
#if defined(PANASONIC_VS7VQ21A)
	UINT8 pad_4c[0x6c - 0x4c];
#else
	UINT16 format;
	UINT8 drm;
	UINT8 pad_6b[0x8c - 0x6b];
#endif
};

static_assert(__builtin_offsetof(MsFileInfo, size) == 0x8, "MsFileInfo layout");
static_assert(__builtin_offsetof(MsFileInfo, name) == 0x18, "MsFileInfo layout");
#if defined(PANASONIC_VS7VQ21A)
static_assert(sizeof(MsFileInfo) == 0x6c, "MsFileInfo size");
#else
static_assert(sizeof(MsFileInfo) == 0x8c, "MsFileInfo size");
#endif
