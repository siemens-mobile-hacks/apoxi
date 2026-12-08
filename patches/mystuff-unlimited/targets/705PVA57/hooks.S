#include <patch.inc>

PATCH_FREE 0xA198C000, 0x4000

	.equ MS_MAX_FILE_SIZE_SHIFT, 20
	.if (MS_MAX_FILE_SIZE >> MS_MAX_FILE_SIZE_SHIFT) << MS_MAX_FILE_SIZE_SHIFT != MS_MAX_FILE_SIZE
	.error "MS_MAX_FILE_SIZE must be an 8-bit value shifted by MS_MAX_FILE_SIZE_SHIFT"
	.endif

PATCH ms_type_picture_size_limit, 0xA04337BC, 4
	movs r0, #MS_MAX_FILE_SIZE >> MS_MAX_FILE_SIZE_SHIFT
	lsls r0, r0, #MS_MAX_FILE_SIZE_SHIFT

PATCH ms_type_sound_size_limit, 0xA04337E4, 4
	movs r0, #MS_MAX_FILE_SIZE >> MS_MAX_FILE_SIZE_SHIFT
	lsls r0, r0, #MS_MAX_FILE_SIZE_SHIFT

PATCH ms_type_java_size_limit, 0xA0433814, 4
	movs r0, #MS_MAX_FILE_SIZE >> MS_MAX_FILE_SIZE_SHIFT
	lsls r0, r0, #MS_MAX_FILE_SIZE_SHIFT

PATCH_DATA ms_view_jpg_size_limit, 0xA12A8F74, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_jpeg_size_limit, 0xA12A8F88, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_jfif_size_limit, 0xA12A8F9C, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_jpe_size_limit, 0xA12A8FB0, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_gif_size_limit, 0xA12A8FC4, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_png_size_limit, 0xA12A8FD8, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_bmp_size_limit, 0xA12A8FEC, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_wbmp_size_limit, 0xA12A9000, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_mid_size_limit, 0xA12A903C, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_midi_size_limit, 0xA12A9050, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_amr_size_limit, 0xA12A9064, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_mmf_size_limit, 0xA12A9078, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_mxmf_size_limit, 0xA12A908C, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_jar_size_limit, 0xA12A90C8, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_jad_size_limit, 0xA12A90DC, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_rms_size_limit, 0xA12A90F0, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_ico_size_limit, 0xA12A9104, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_jav_size_limit, 0xA12A9118, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_cfg_size_limit, 0xA12A912C, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_pus_size_limit, 0xA12A9140, 4
	.word MS_MAX_FILE_SIZE

PATCH image_load_size_limit, 0xA0FDFE8C, 2
	movs r1, #MS_MAX_FILE_SIZE >> MS_MAX_FILE_SIZE_SHIFT
PATCH image_load_size_limit_shift, 0xA0FDFE92, 2
	lsls r1, r1, #MS_MAX_FILE_SIZE_SHIFT

PATCH image_load_card_size_limit, 0xA0FDFEFC, 4
	movs r1, #MS_MAX_FILE_SIZE >> MS_MAX_FILE_SIZE_SHIFT
	lsls r1, r1, #MS_MAX_FILE_SIZE_SHIFT

PATCH image_view_load_size_limit, 0xA0FDFF8E, 2
	movs r1, #MS_MAX_FILE_SIZE >> MS_MAX_FILE_SIZE_SHIFT
PATCH image_view_load_size_limit_shift, 0xA0FDFF94, 2
	lsls r1, r1, #MS_MAX_FILE_SIZE_SHIFT

PATCH image_view_load_card_size_limit, 0xA0FE0018, 4
	movs r1, #MS_MAX_FILE_SIZE >> MS_MAX_FILE_SIZE_SHIFT
	lsls r1, r1, #MS_MAX_FILE_SIZE_SHIFT

PATCH ms_register_without_thumbnail, 0xA043785C, 2
	beq 0xa043786e

PATCH thumbnail_in_background, 0xA03B6048, 16
	movs r1, r2
	ldr r0, [sp, #36]
	ldr r2, 1f
	blx r2
	b 0xa03b606c
	.p2align 2
1:	.word pfe_schedule_thumbnail

PATCH ms_commit_without_thumbnail, 0xA03B62B0, 2
	nop

PATCH image_view_load_any_width, 0xA0FDFFD6, 2
	nop
PATCH image_view_load_any_height, 0xA0FDFFE2, 2
	b 0xa0fdffe6

PATCH image_view_load_card_any_width, 0xA0FE0060, 2
	nop
PATCH image_view_load_card_any_height, 0xA0FE006C, 2
	b 0xa0fe0070

PATCH image_view_any_size, 0xA11A0EDA, 2
	b 0xa11a0ef6

PATCH jpeg_get_small_main_heap, 0xA10F859A, 2
	movs r1, #0

PATCH jpeg_get_large_main_heap, 0xA10F85DC, 2
	movs r1, #0

PATCH thumbnail_any_width, 0xA04371E6, 2
	nop
PATCH thumbnail_any_height, 0xA04371F2, 2
	b 0xa0437224

PATCH thumbnail_exif_any_size, 0xA0436F2A, 2
	b 0xa0436f60

PATCH register_storage_device, 0xA101DE28, 16
	lsls r4, r0, #24
	lsrs r4, r4, #24
	ldr r3, 1f
	blx r3
	movs r0, r4
	pop {r4, pc}
	.p2align 2
1:	.word pfe_register_storage_device
