#include <patch.inc>

PATCH_FREE 0xA0EF0800, 0x4000

	.if MS_MAX_FILE_SIZE & 0xFFFF
	.error "MS_MAX_FILE_SIZE must be a multiple of 0x10000"
	.endif
	.equ MS_MAX_STORED_SIZE, 0xFFFFFF

PATCH thumbnail_any_size, 0xA09B37CE, 2
	b 0xa09b37f0

PATCH thumbnail_veneer, 0xA09B37D0, 12
	VENEER veneer_schedule_thumbnail, pfe_schedule_thumbnail

PATCH thumbnail_in_background, 0xA09B7620, 4
	bl veneer_schedule_thumbnail

PATCH ms_register_without_thumbnail, 0xA09B7626, 2
	b 0xa09b7632

PATCH thumbnail_in_background_typed, 0xA09B773E, 4
	bl veneer_schedule_thumbnail

PATCH image_view_any_size, 0xA0A27AFA, 2
	b 0xa0a27b22

PATCH image_view_file_size_limit, 0xA0A65272, 4
	movs r1, #MS_MAX_FILE_SIZE >> 16
	lsls r1, r1, #16

PATCH jpeg_get_small_main_heap, 0xA0B5BA1C, 2
	movs r1, #0

PATCH jpeg_get_large_main_heap, 0xA0B5BA36, 2
	movs r1, #0

PATCH ms_type_java_size_limit, 0xA09B188A, 4
	movs r1, #MS_MAX_FILE_SIZE >> 16
	lsls r1, r1, #16

PATCH ms_type_size_limit, 0xA09B1894, 4
	movs r1, #MS_MAX_FILE_SIZE >> 16
	lsls r1, r1, #16

PATCH_DATA ms_type_video_size_limit, 0xA09B19D8, 4
	.word MS_MAX_STORED_SIZE

PATCH ms_create_java_size_limit, 0xA09B4436, 4
	movs r2, #MS_MAX_FILE_SIZE >> 16
	lsls r2, r2, #16

PATCH ms_create_size_limit, 0xA09B4456, 4
	movs r2, #MS_MAX_FILE_SIZE >> 16
	lsls r2, r2, #16

PATCH_DATA ms_create_video_size_limit, 0xA09B45E8, 4
	.word MS_MAX_STORED_SIZE

PATCH lco_put_large_limit, 0xA08CDEB8, 2
	nop

PATCH_DATA lco_put_size_limit, 0xA08CE1F0, 4
	.word MS_MAX_FILE_SIZE

PATCH lco_put_headers_large_limit, 0xA09BCA78, 2
	nop

PATCH_DATA lco_put_headers_size_limit, 0xA09BCB7C, 4
	.word MS_MAX_FILE_SIZE

PATCH lco_put_headers_other_size_limit, 0xA09BCD80, 4
	movs r1, #MS_MAX_FILE_SIZE >> 16
	lsls r1, r1, #16

PATCH register_storage_device, 0xA08F3CA4, 12
	ldr r3, 1f
	blx r3
	adds r0, r4, #0
	pop {r4, pc}
	.p2align 2
1:	.word pfe_register_storage_device
