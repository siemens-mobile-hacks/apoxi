#include <patch.inc>
#include <obex.h>

PATCH_FREE 0xA1981000, 0x8000

	.equ OBEX_RESP_OK, 0x20
	.equ GOEP_MAX_PACKET, 0x800
	.equ GOEP_LINK_POLICY_NO_SNIFF, 0x1c87

	.equ NAME_FORMAT_STR, 0xA0FB77C8
	.equ NAME_FORMAT_ADD, 0xA0FB7618
	.equ NAME_FORMAT_OFFSET, NAME_FORMAT_STR - ((NAME_FORMAT_ADD + 4) & ~3)

PATCH connect_accept_all, 0xA11816F6, 2
	movs r0, #OBEX_RESP_OK

PATCH bt_auto_accept, 0xA0FCD1FA, 2
	ldr r2, [r0]

PATCH bt_no_idle_obex, 0xA0FCCFE8, 4
	b 0xa0fcd04a
	nop
PATCH bt_no_idle_unknown, 0xA0FCD192, 2
	b 0xa0fcd1e8
PATCH bt_no_keylock, 0xA0FCCFA2, 2
	nop
PATCH bt_no_flag_68fc, 0xA0FCCFA8, 2
	b 0xa0fccfb2

PATCH lco_no_idle_check, 0xA0FB2F32, 2
	b 0xa0fb2f3a

PATCH lco_keep_btgoep, 0xA0FB5E62, 4
	nop
	nop

PATCH obex_bad_result, 0xA106EFEE, 2
	movs r6, #1

PATCH conndisc_bound, 0xA0F436EE, 6
	movs r0, r4
	bl veneer_conndisc_bound

PATCH lco_accept_connect, 0xA0FB559A, 2
	nop

PATCH lco_connect_pcmode, 0xA0FB6026, 12
	movs r0, #LCOBEXAPP_STATE_OFFSET
	ldrb r0, [r0, r4]
	cmp r0, #LCOBEXAPP_STATE_PC
	beq 0xa0fb60be
	nop
	nop
PATCH lco_connect_no_pim1, 0xA0FB603A, 2
	nop
PATCH lco_connect_no_pim2, 0xA0FB6058, 2
	nop
PATCH lco_connect_no_pim3, 0xA0FB605A, 2
	nop

PATCH_DATA goep_max_packet, 0xA0121758, 4
	.word GOEP_MAX_PACKET

PATCH_DATA goep_no_sniff, 0xA01229E8, 4
	.word GOEP_LINK_POLICY_NO_SNIFF

PATCH no_window_connect, 0xA0FB6078, 2
	nop
PATCH no_window_transfer, 0xA0FB6248, 2
	nop
PATCH no_exclusive_reenter, 0xA0FB6212, 2
	b 0xa0fb6288

PATCH get_copyright, 0xA0FB72E8, 2
	b 0xa0fb72f0
PATCH get_drm_raw, 0xA0FB74B0, 2
	bne 0xa0fb7470

PATCH root_on_connect, 0xA0FB604A, 2
	movs r1, #FOLDER_ROOT
PATCH root_on_setpath, 0xA1181F18, 2
	movs r0, #FOLDER_ROOT

PATCH proc_name_format, 0xA0FB7618, 2
	add r1, pc, #NAME_FORMAT_OFFSET
PATCH_DATA name_format_str, 0xA0FB77C8, 6
	.asciz "%.2d "

PATCH folder_listing, 0xA0FB7730, 0x24
	subs r0, #FOLDER_ROOT
	cmp r0, #FOLDER_VIDEOS - FOLDER_ROOT
	bls 1f
	subs r0, #FOLDER_GAMES - FOLDER_ROOT
	cmp r0, #FOLDER_FS - FOLDER_GAMES
	bhi 0xa0fb7754
1:	movs r1, r7
	movs r0, r6
	bl veneer_folder_listing
	cmp r0, #FOLDER_LISTING_WITH_FILES
	beq 0xa0fb7754
	bhi 0xa0fb7846
	b 0xa0fb782a

PATCH get_object_call, 0xA0FB793C, 4
	bl veneer_get_object

PATCH cave_connect, 0xA0FB6086, 2
	b 0xa0fb60be
PATCH veneers, 0xA0FB6088, 0x36
	VENEER veneer_folder_listing, fs_folder_listing
	VENEER veneer_get_object, fs_get_object

PATCH cave_transfer, 0xA0FB6250, 2
	b 0xa0fb6288
PATCH veneers2, 0xA0FB6254, 0x34
	VENEER veneer_conndisc_bound, obex_conndisc_bound

PATCH_DATA vt_on_connect, 0xA170F100, 4
	.word fs_on_connect
PATCH_DATA vt_on_put_headers, 0xA170F110, 4
	.word fs_on_put_headers
PATCH_DATA vt_on_get_headers, 0xA170F114, 4
	.word fs_on_get_headers
PATCH_DATA vt_on_set_path, 0xA170F118, 4
	.word fs_on_set_path
PATCH_DATA vt_on_delete, 0xA170F120, 4
	.word fs_on_delete
PATCH_DATA vt_on_data_available, 0xA170F124, 4
	.word fs_on_data_available
PATCH_DATA vt_on_data_requested, 0xA170F12C, 4
	.word fs_on_data_requested
PATCH_DATA vt_on_put_complete, 0xA170F130, 4
	.word fs_on_put_complete

PATCH_DATA vt_app_put_data, 0xA173FC58, 4
	.word fs_app_put_data
PATCH_DATA vt_app_put_del, 0xA173FC5C, 4
	.word fs_app_put_del
PATCH_DATA vt_app_put_data_comp, 0xA173FC60, 4
	.word fs_app_put_data_comp
PATCH_DATA vt_app_put_comp, 0xA173FC64, 4
	.word fs_app_put_comp
