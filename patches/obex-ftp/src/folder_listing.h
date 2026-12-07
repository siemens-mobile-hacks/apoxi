#pragma once
#include <stdint.h>

class Path;

bool FsListDevices();
bool FsListDirectory(const Path &dir);
bool FsIsCategoryFolder(uint16_t folder);
bool FsListCategories();
