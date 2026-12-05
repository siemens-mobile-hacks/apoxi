#include <Afs/Rfs/RootFileSystem.hpp>
#include <Afs/Rfs/StorageDevice.hpp>
#include <Auxiliary/WString.hpp>
#include "PfeStorageDevice.h"
#include "storage_space.h"
#if defined(PANASONIC_VS7VQ21A)
#include <ffs.h>
#endif

namespace {

#if defined(PANASONIC_VS7VQ21A)
const wchar_t FFS_DEVICE_ID[] = L"ffs";

void GetPoolSpace(ffs_filetype_type type, FsStorageSpace &space) {
	space.free = FFS_get_free_space_by_type(type);
	space.used = FFS_get_used_space_by_type(type);
}
#endif

}

bool FsGetStorageSpace(const WString &device_id, FsStorageSpace &space) {
#if defined(PANASONIC_VS7VQ21A)
	if (device_id == WString(FFS_DEVICE_ID)) {
		GetPoolSpace(FFS_GENERIC_FILETYPE, space);
		return true;
	}
	if (device_id == WString(PfeStorageDevice::DEVICE_ID)) {
		GetPoolSpace(FFS_MY_STUFF_FILETYPE, space);
		return true;
	}
#else
	if (device_id == WString(PfeStorageDevice::DEVICE_ID))
		return false;
#endif
	StorageDevicePtr device = RootFileSystem::GetStorageDevice(device_id);
	if (!device.IsValid())
		return false;
	space.free = device->GetFreeVolumeSize();
	space.used = device->GetUsedVolumeSize();
	return true;
}
