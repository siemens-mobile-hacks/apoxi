#include <patch.inc>

PATCH_FREE 0xA0EEF000, 0x1000

PATCH_DATA ffs_no_typed_reservations, 0xA06F2D30, 0x114
	.space 0x114

PATCH ffs_free_space_any_type, 0xA0536F18, 8
	.arm
	mov r0, #0
	nop
	.thumb

PATCH ffs_reserved_space, 0xA0536CBC, 12
	ARM_VENEER veneer_ffs_reserved_space, storage_ffs_reserved_space_by_type

PATCH_DATA ffs_device_free_volume_size, 0xA0D3BE30, 4
	.word storage_ffs_get_free_volume_size
PATCH_DATA ffs_device_used_volume_size, 0xA0D3BE38, 4
	.word storage_ffs_get_used_volume_size
