#include <Afs/Rfs/RootFileSystem.hpp>
#include <Afs/Rfs/StorageDevice.hpp>
#include <Auxiliary/WString.hpp>
#include "storage_space.h"

namespace {

const uint32_t VOLUME_SIZE_ERROR = 0xffffffff;

}

bool FsGetFreeSpace(const WString &device_id, uint32_t &free_bytes) {
	StorageDevicePtr device = RootFileSystem::GetStorageDevice(device_id);
	if (!device.IsValid())
		return false;
	free_bytes = device->GetFreeVolumeSize();
	return free_bytes != VOLUME_SIZE_ERROR;
}
