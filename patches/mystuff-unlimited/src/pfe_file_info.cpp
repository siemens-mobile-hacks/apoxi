#include <my_stuff.h>
#include "pfe_file_info.h"

bool PfeReadFileInfo(MsFile &file, UINT16 id, INT mode, MsFileInfo &info) {
	return file.Open(id, mode) == MsOk && file.GetInfo(info) == MsOk;
}

bool PfeIsSameFile(const MsFileInfo &file, const MsFileInfo &other) {
	return file.type == other.type && file.size == other.size && file.date.year == other.date.year &&
		file.date.month == other.date.month && file.date.day == other.date.day && file.date.hour == other.date.hour &&
		file.date.minute == other.date.minute && file.date.second == other.date.second;
}
