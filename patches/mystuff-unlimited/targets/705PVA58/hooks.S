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

PATCH_DATA ms_view_jpg_size_limit, 0xA12A8F54, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_jpeg_size_limit, 0xA12A8F68, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_jfif_size_limit, 0xA12A8F7C, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_jpe_size_limit, 0xA12A8F90, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_gif_size_limit, 0xA12A8FA4, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_png_size_limit, 0xA12A8FB8, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_bmp_size_limit, 0xA12A8FCC, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_wbmp_size_limit, 0xA12A8FE0, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_mid_size_limit, 0xA12A901C, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_midi_size_limit, 0xA12A9030, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_amr_size_limit, 0xA12A9044, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_mmf_size_limit, 0xA12A9058, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_mxmf_size_limit, 0xA12A906C, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_jar_size_limit, 0xA12A90A8, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_jad_size_limit, 0xA12A90BC, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_rms_size_limit, 0xA12A90D0, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_ico_size_limit, 0xA12A90E4, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_jav_size_limit, 0xA12A90F8, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_cfg_size_limit, 0xA12A910C, 4
	.word MS_MAX_FILE_SIZE
PATCH_DATA ms_view_pus_size_limit, 0xA12A9120, 4
	.word MS_MAX_FILE_SIZE

PATCH image_load_size_limit, 0xA0FDFE58, 2
	movs r1, #MS_MAX_FILE_SIZE >> MS_MAX_FILE_SIZE_SHIFT
PATCH image_load_size_limit_shift, 0xA0FDFE5E, 2
	lsls r1, r1, #MS_MAX_FILE_SIZE_SHIFT

PATCH image_load_card_size_limit, 0xA0FDFEC8, 4
	movs r1, #MS_MAX_FILE_SIZE >> MS_MAX_FILE_SIZE_SHIFT
	lsls r1, r1, #MS_MAX_FILE_SIZE_SHIFT

PATCH image_view_load_size_limit, 0xA0FDFF5A, 2
	movs r1, #MS_MAX_FILE_SIZE >> MS_MAX_FILE_SIZE_SHIFT
PATCH image_view_load_size_limit_shift, 0xA0FDFF60, 2
	lsls r1, r1, #MS_MAX_FILE_SIZE_SHIFT

PATCH image_view_load_card_size_limit, 0xA0FDFFE4, 4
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

PATCH image_view_load_any_width, 0xA0FDFFA2, 2
	nop
PATCH image_view_load_any_height, 0xA0FDFFAE, 2
	b 0xa0fdffb2

PATCH image_view_load_card_any_width, 0xA0FE002C, 2
	nop
PATCH image_view_load_card_any_height, 0xA0FE0038, 2
	b 0xa0fe003c

PATCH image_view_any_size, 0xA11A0EA6, 2
	b 0xa11a0ec2

PATCH jpeg_get_small_main_heap, 0xA10F8566, 2
	movs r1, #0

PATCH jpeg_get_large_main_heap, 0xA10F85A8, 2
	movs r1, #0

PATCH thumbnail_any_width, 0xA04371E6, 2
	nop
PATCH thumbnail_any_height, 0xA04371F2, 2
	b 0xa0437224

PATCH thumbnail_exif_any_size, 0xA0436F2A, 2
	b 0xa0436f60

PATCH register_storage_device, 0xA101DDF4, 16
	lsls r4, r0, #24
	lsrs r4, r4, #24
	ldr r3, 1f
	blx r3
	movs r0, r4
	pop {r4, pc}
	.p2align 2
1:	.word pfe_register_storage_device
