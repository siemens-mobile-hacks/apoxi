#include <Afs/Rfs/StorageDevice.hpp>
#include <ffs.h>

extern "C" {

UINT32 storage_ffs_get_free_volume_size(const StorageDevice *) {
	return FFS_get_free_space_by_type(FFS_GENERIC_FILETYPE);
}

UINT32 storage_ffs_get_used_volume_size(const StorageDevice *) {
	return FFS_get_used_space_by_type(FFS_GENERIC_FILETYPE);
}

#if !APOXI_NO_STORAGE_GEOMETRY
BOOLEAN storage_ffs_get_cluster_size(const StorageDevice *, UINT32 &size) {
	size = ffs_sector_data_size;
	return TRUE;
}
#endif

}
