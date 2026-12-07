#include <patch.inc>

PATCH_FREE 0xA1989000, 0x2000

PATCH_DATA ffs_no_typed_reservations, 0xA096CFD8, 0x12C
	.space 0x12C

PATCH ffs_free_space_any_type, 0xA07321A0, 8
	.arm
	mov r0, #0
	nop
	.thumb

PATCH ffs_reserved_space, 0xA0731F38, 12
	ARM_VENEER veneer_ffs_reserved_space, storage_ffs_reserved_space_by_type

PATCH_DATA fat_media_name, 0xA171D3B4, 8
	.word storage_fat_set_media_name
	.word storage_fat_get_media_name

PATCH fat_request_volume_label, 0xA05DC144, 8
	.arm
	b fat_volume_label_bridge
	b fat_volume_label_bridge
	.thumb

PATCH_DATA fat_total_volume_size, 0xA171D3C4, 8
	.word storage_fat_get_total_volume_size
	.word storage_get_used_volume_size

PATCH_DATA pmcsd_used_volume_size, 0xA0D91384, 4
	.word storage_get_used_volume_size

	.text
	.arm
fat_volume_label_bridge:
	mov r0, r4
	ldr r3, =storage_fat_handle_volume_label
	blx r3
	b 0xa05dc50c
	.ltorg
	.thumb

PATCH_DATA ffs_device_free_volume_size, 0xA17267B4, 4
	.word storage_ffs_get_free_volume_size
PATCH_DATA ffs_device_used_volume_size, 0xA17267BC, 4
	.word storage_ffs_get_used_volume_size
PATCH_DATA ffs_device_cluster_size, 0xA17267C4, 4
	.word storage_ffs_get_cluster_size
