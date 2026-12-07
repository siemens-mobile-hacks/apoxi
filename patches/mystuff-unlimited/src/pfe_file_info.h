#pragma once
#include <MsFile.h>

bool PfeReadFileInfo(MsFile &file, UINT16 id, INT mode, MsFileInfo &info);
bool PfeIsSameFile(const MsFileInfo &file, const MsFileInfo &other);
