#include <patch.inc>
#include <obex.h>

PATCH_FREE 0xA0EE7000, 0x8000

	.equ OBEX_RESP_OK, 0x20
	.equ MS_MAX_FILE_SIZE, 0xFF0000
	.equ MS_MAX_STORED_SIZE, 0xFFFFFF

	.equ NAME_FORMAT_STR, 0xA08CEBD0
	.equ NAME_FORMAT_ADD, 0xA08CE8DC
	.equ NAME_FORMAT_OFFSET, NAME_FORMAT_STR - ((NAME_FORMAT_ADD + 4) & ~3)

PATCH connect_accept_all, 0xA09BC93C, 2
	movs r0, #OBEX_RESP_OK

PATCH bt_auto_accept, 0xA08D061E, 4
	adds r0, #0x7c
	ldr r2, [r0]

PATCH lco_no_idle_check, 0xA08CDBC6, 2
	b 0xa08cdbce

PATCH lco_keep_btgoep, 0xA08CD9F6, 4
	nop
	nop

PATCH obex_bad_result, 0xA0A0ED02, 2
	movs r5, #1

PATCH conndisc_bound, 0xA0B1E7DC, 6
	movs r0, r4
	blx veneer_conndisc_bound

PATCH lco_accept_connect, 0xA08CCEBA, 2
	nop

PATCH_DATA ffs_no_typed_reservations, 0xA06F2D30, 0x114
	.space 0x114

PATCH ffs_free_space_any_type, 0xA0536F18, 8
	.arm
	mov r0, #0
	nop
	.thumb

PATCH ffs_reserved_space, 0xA0536CBC, 12
	ARM_VENEER veneer_ffs_reserved_space, ffs_reserved_space_by_type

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

PATCH root_on_connect, 0xA08CDC1E, 2
	movs r1, #FOLDER_ROOT
PATCH lco_connect_no_pim, 0xA08CDC2A, 2
	nop

PATCH no_window_connect, 0xA08CDCA0, 2
	nop

PATCH root_on_setpath, 0xA09BD156, 2
	movs r0, #FOLDER_ROOT

PATCH proc_name_format, 0xA08CE8DC, 2
	add r1, pc, #NAME_FORMAT_OFFSET
PATCH_DATA name_format_str, 0xA08CEBD0, 6
	.asciz "%.2d "

PATCH folder_listing, 0xA08CE9F6, 0x18
	movs r1, r7
	movs r0, r6
	blx veneer_folder_listing
	cmp r0, #FOLDER_LISTING_WITH_FILES
	beq 0xa08cea0e
	bhi 0xa08cea7a
	b 0xa08cea5e

PATCH get_object_call, 0xA08CEB6E, 4
	blx veneer_get_object

PATCH change_to_id_call, 0xA09BD488, 4
	blx veneer_change_to_id

PATCH no_exclusive_reenter, 0xA08CDE1A, 2
	b 0xa08cde48
PATCH veneers, 0xA08CDE1C, 0x2c
	ARM_VENEER veneer_conndisc_bound, obex_conndisc_bound
	ARM_VENEER veneer_folder_listing, fs_folder_listing
	ARM_VENEER veneer_get_object, fs_get_object
	ARM_VENEER veneer_change_to_id, fs_change_to_id
	ARM_VENEER veneer_release_request_mutex, release_request_mutex_bridge

PATCH release_request_mutex_call, 0xA09EEB36, 4
	blx veneer_release_request_mutex

	.text
	.thumb_func
release_request_mutex_bridge:
	movs r1, r5
	movs r2, r6
	ldr r3, =fs_release_request_mutex
	bx r3
	.ltorg

PATCH_DATA vt_on_connect, 0xA0D278D8, 4
	.word fs_on_connect
PATCH_DATA vt_on_put_headers, 0xA0D278E8, 4
	.word fs_on_put_headers
PATCH_DATA vt_on_get_headers, 0xA0D278EC, 4
	.word fs_on_get_headers
PATCH_DATA vt_on_set_path, 0xA0D278F0, 4
	.word fs_on_set_path
PATCH_DATA vt_on_delete, 0xA0D278F8, 4
	.word fs_on_delete
PATCH_DATA vt_on_data_available, 0xA0D278FC, 4
	.word fs_on_data_available
PATCH_DATA vt_on_put_complete, 0xA0D27908, 4
	.word fs_on_put_complete
PATCH_DATA vt_on_bind, 0xA0D27890, 4
	.word fs_on_bind
PATCH_DATA vt_on_close, 0xA0D27898, 4
	.word fs_on_close

PATCH_DATA vt_app_put_data, 0xA0D50A08, 4
	.word fs_app_put_data
PATCH_DATA vt_app_put_del, 0xA0D50A0C, 4
	.word fs_app_put_del
PATCH_DATA vt_app_put_data_comp, 0xA0D50A10, 4
	.word fs_app_put_data_comp
PATCH_DATA vt_app_put_comp, 0xA0D50A14, 4
	.word fs_app_put_comp

PATCH bt_veneers, 0xA0175928, 0x46
	VENEER veneer_bt_set_params, fs_bt_set_params
	VENEER veneer_goep_buffer, goep_buffer_bridge
	VENEER veneer_obex_handle_buffer, fs_bt_obex_handle_buffer
PATCH goep_buffer_alloc, 0xA0037A56, 4
	bl veneer_goep_buffer
PATCH obex_handle_buffer, 0xA017B72C, 16
	ldr r0, [r6, #0xc]
	str r0, [r4, #4]
	movs r0, r4
	movs r1, r6
	bl veneer_obex_handle_buffer
	mov r3, sp
	movs r1, #0x24

	.text
	.thumb_func
goep_buffer_bridge:
	movs r1, r4
	ldr r3, =fs_bt_goep_buffer
	bx r3
	.ltorg
PATCH_DATA goep_server_max_packet, 0xA017A9E0, 4
	.word OBEX_MAX_PACKET

PATCH obex_body_room, 0xA0B73590, 2
	subs r0, #OBEX_BODY_RESERVE

PATCH obex_in_buffer_size, 0xA0B73858, 2
	lsls r1, r1, #OBEX_MAX_PACKET_SHIFT
PATCH obex_in_room_check, 0xA0B7393E, 2
	lsls r1, r1, #OBEX_MAX_PACKET_SHIFT
PATCH obex_in_request, 0xA0B73A90, 2
	lsls r2, r2, #OBEX_MAX_PACKET_SHIFT
PATCH obex_put_room_check, 0xA0B541DE, 2
	lsls r1, r1, #OBEX_MAX_PACKET_SHIFT
PATCH obex_put_request, 0xA0B5420A, 2
	lsls r2, r2, #OBEX_MAX_PACKET_SHIFT

	.equ BT_UART_DIVISOR_921600, 0x0d
	.equ BT_UART_RTS_TRIGGER_921600, 6

PATCH uart_divisor_default, 0xA002B6B6, 2
	movs r0, #BT_UART_DIVISOR_921600
PATCH uart_baud_default, 0xA002B6EE, 2
	str r2, [r5, #8]
PATCH uart_baud_fallback, 0xA002B702, 2
	str r2, [r5, #8]
PATCH_DATA uart_rts_trigger_921600, 0xA070DC80, 4
	.word BT_UART_RTS_TRIGGER_921600

PATCH obex_server_credit_threshold, 0xA017B6F4, 2
	movs r2, #RFCOMM_CREDIT_THRESHOLD
PATCH obex_server_credit_grant, 0xA017B6F6, 2
	movs r1, #RFCOMM_CREDIT_GRANT
PATCH obex_server_max_frame, 0xA017B700, 2
	movs r2, #RFCOMM_MAX_FRAME / 4
PATCH obex_server_max_frame_scale, 0xA017B706, 2
	lsls r2, r2, #2

PATCH bt_platform_static_alloc, 0xA003EC20, 8
	.p2align 2
	ldr r1, 1f
	bx r1
1:	.word fs_bt_platform_static_alloc
