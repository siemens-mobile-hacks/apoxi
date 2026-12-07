#include <Auxiliary/WStrUtil.hpp>
#include <my_stuff.h>
#include "PfeEntryReader.h"

PfeEntryReader::PfeEntryReader() : file(MS_FILE_MODE) {
}

bool PfeEntryReader::ReadFile(uint16_t id) {
	if (file.Open(id, MS_OPEN_READ) != MsOk)
		return false;
	bool read = file.GetInfo(info) == MsOk;
	file.Close();
	if (!read)
		return false;
	WStrnCpy(name, info.name, MS_NAME_CHARS);
	name[MS_NAME_CHARS] = 0;
	return true;
}

bool PfeEntryReader::ReadFolder(uint16_t folder) {
	return file.GetFolderName(folder, name, nullptr) == MsOk && name[0];
}
