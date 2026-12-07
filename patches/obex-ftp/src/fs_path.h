#pragma once
#include <Afs/Rfs/Path.hpp>

Path FsToPath(const WString &full);
WString FsChildPath(const WString &dir, const WString &name);
