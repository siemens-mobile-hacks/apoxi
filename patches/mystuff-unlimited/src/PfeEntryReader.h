#pragma once
#include <stdint.h>
#include <MsFile.h>

struct PfeEntryReader {
	MsFile file;
	MsFileInfo info;
	wchar_t name[MS_NAME_CHARS + 1];

	PfeEntryReader();
	bool ReadFile(uint16_t id);
	bool ReadFolder(uint16_t folder);
};
