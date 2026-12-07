#pragma once
#include <Kernel/Types.hpp>

enum ffs_filetype_type {
	FFS_GENERIC_FILETYPE = 0,
	FFS_MY_STUFF_FILETYPE = 0x19,
};

extern "C" {
extern const UINT16 ffs_sector_data_size;
UINT32 FFS_get_used_space_by_type(ffs_filetype_type type);
UINT32 FFS_get_free_space_by_type(ffs_filetype_type type);
}
