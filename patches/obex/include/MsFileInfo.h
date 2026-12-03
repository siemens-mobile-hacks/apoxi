#pragma once
#include <MsDateTime.h>

const INT MS_NAME_CHARS = 0x28;

struct MsFileInfo {
	UINT16 id;
	UINT16 folder;
	UINT16 type;
	UINT8 pad_6[2];
	UINT32 size;
	MsDateTime date;
	UINT8 pad_14[4];
	WCHAR name[MS_NAME_CHARS];
	UINT8 pad_68[0x8c - 0x68];
};

static_assert(__builtin_offsetof(MsFileInfo, size) == 0x8, "MsFileInfo layout");
static_assert(__builtin_offsetof(MsFileInfo, name) == 0x18, "MsFileInfo layout");
static_assert(sizeof(MsFileInfo) == 0x8c, "MsFileInfo size");
