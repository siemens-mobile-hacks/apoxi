#include <Afs/Rfs/StorageDevice.hpp>
#include <fat_fs.h>

namespace {

const UINT32 VOLUME_SIZE_ERROR = 0xffffffff;

}

extern "C" {

UINT32 storage_fat_get_total_volume_size(const StorageDevice *) {
	return fat_get_total_space(FAT_MMC_DRIVE);
}

UINT32 storage_get_used_volume_size(const StorageDevice *device) {
	UINT32 total = device->GetTotalVolumeSize();
	UINT32 free = device->GetFreeVolumeSize();
	if (total == VOLUME_SIZE_ERROR || free == VOLUME_SIZE_ERROR)
		return VOLUME_SIZE_ERROR;
	return total > free ? total - free : 0;
}

}
