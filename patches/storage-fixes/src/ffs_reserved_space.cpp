#include <ffs.h>

extern "C" UINT32 storage_ffs_reserved_space_by_type(ffs_filetype_type type) {
	return FFS_get_used_space_by_type(type) + FFS_get_free_space_by_type(type);
}
