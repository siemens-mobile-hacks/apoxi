#include <Afs/Rfs/Pathname.hpp>
#include "fs_path.h"

Path FsToPath(const WString &full) {
	Pathname pathname(full);
	WString device = pathname.GetHead();
	return Path(Pathname(pathname.ToWString().Substring(device.GetLength() + 1)), device);
}

WString FsChildPath(const WString &dir, const WString &name) {
	Pathname path(dir);
	path.Add(name);
	return path.ToWString();
}
