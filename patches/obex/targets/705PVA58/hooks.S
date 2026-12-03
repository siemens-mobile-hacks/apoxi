#include <patch.inc>
#include <obex.h>

PATCH_FREE 0xA1981000, 0x8000

	.equ OBEX_RESP_OK, 0x20
	.equ GOEP_MAX_PACKET, 0x800
	.equ GOEP_LINK_POLICY_NO_SNIFF, 0x1c87

	.equ NAME_FORMAT_STR, 0xA0FB7794
	.equ NAME_FORMAT_ADD, 0xA0FB75E4
	.equ NAME_FORMAT_OFFSET, NAME_FORMAT_STR - ((NAME_FORMAT_ADD + 4) & ~3)

PATCH connect_accept_all, 0xA11816C2, 2
	movs r0, #OBEX_RESP_OK

PATCH bt_auto_accept, 0xA0FCD1C6, 2
	ldr r2, [r0]

PATCH bt_no_idle_obex, 0xA0FCCFB4, 4
	b 0xa0fcd016
	nop
PATCH bt_no_idle_unknown, 0xA0FCD15E, 2
	b 0xa0fcd1b4
PATCH bt_no_keylock, 0xA0FCCF6E, 2
	nop
PATCH bt_no_flag_68fc, 0xA0FCCF74, 2
	b 0xa0fccf7e

PATCH lco_no_idle_check, 0xA0FB2EFE, 2
	b 0xa0fb2f06

PATCH lco_keep_btgoep, 0xA0FB5E2E, 4
	nop
	nop

PATCH obex_bad_result, 0xA106EFBA, 2
	movs r6, #1

PATCH conndisc_bound, 0xA0F436BA, 6
	movs r0, r4
	bl veneer_conndisc_bound

PATCH lco_accept_connect, 0xA0FB5566, 2
	nop

PATCH lco_connect_pcmode, 0xA0FB5FF2, 12
	movs r0, #LCOBEXAPP_STATE_OFFSET
	ldrb r0, [r0, r4]
	cmp r0, #LCOBEXAPP_STATE_PC
	beq 0xa0fb608a
	nop
	nop
PATCH lco_connect_no_pim1, 0xA0FB6006, 2
	nop
PATCH lco_connect_no_pim2, 0xA0FB6024, 2
	nop
PATCH lco_connect_no_pim3, 0xA0FB6026, 2
	nop

PATCH_DATA goep_max_packet, 0xA0121758, 4
	.word GOEP_MAX_PACKET

PATCH_DATA goep_no_sniff, 0xA01229E8, 4
	.word GOEP_LINK_POLICY_NO_SNIFF

PATCH no_window_connect, 0xA0FB6044, 2
	nop
PATCH no_window_transfer, 0xA0FB6214, 2
	nop
PATCH no_exclusive_reenter, 0xA0FB61DE, 2
	b 0xa0fb6254

PATCH get_copyright, 0xA0FB72B4, 2
	b 0xa0fb72bc
PATCH get_drm_raw, 0xA0FB747C, 2
	bne 0xa0fb743c

PATCH root_on_connect, 0xA0FB6016, 2
	movs r1, #FOLDER_ROOT
PATCH root_on_setpath, 0xA1181EE4, 2
	movs r0, #FOLDER_ROOT

PATCH proc_name_format, 0xA0FB75E4, 2
	add r1, pc, #NAME_FORMAT_OFFSET
PATCH_DATA name_format_str, 0xA0FB7794, 6
	.asciz "%.2d "

PATCH folder_listing, 0xA0FB76FC, 0x24
	subs r0, #FOLDER_ROOT
	cmp r0, #FOLDER_VIDEOS - FOLDER_ROOT
	bls 1f
	subs r0, #FOLDER_GAMES - FOLDER_ROOT
	cmp r0, #FOLDER_FS - FOLDER_GAMES
	bhi 0xa0fb7720
1:	movs r1, r7
	movs r0, r6
	bl veneer_folder_listing
	cmp r0, #FOLDER_LISTING_WITH_FILES
	beq 0xa0fb7720
	bhi 0xa0fb7812
	b 0xa0fb77f6

PATCH get_object_call, 0xA0FB7908, 4
	bl veneer_get_object

PATCH cave_connect, 0xA0FB6052, 2
	b 0xa0fb608a
PATCH veneers, 0xA0FB6054, 0x36
	VENEER veneer_folder_listing, fs_folder_listing
	VENEER veneer_get_object, fs_get_object

PATCH cave_transfer, 0xA0FB621C, 2
	b 0xa0fb6254
PATCH veneers2, 0xA0FB6220, 0x34
	VENEER veneer_conndisc_bound, obex_conndisc_bound

PATCH_DATA vt_on_connect, 0xA170F0E0, 4
	.word fs_on_connect
PATCH_DATA vt_on_put_headers, 0xA170F0F0, 4
	.word fs_on_put_headers
PATCH_DATA vt_on_get_headers, 0xA170F0F4, 4
	.word fs_on_get_headers
PATCH_DATA vt_on_set_path, 0xA170F0F8, 4
	.word fs_on_set_path
PATCH_DATA vt_on_delete, 0xA170F100, 4
	.word fs_on_delete
PATCH_DATA vt_on_data_available, 0xA170F104, 4
	.word fs_on_data_available
PATCH_DATA vt_on_data_requested, 0xA170F10C, 4
	.word fs_on_data_requested
PATCH_DATA vt_on_put_complete, 0xA170F110, 4
	.word fs_on_put_complete

PATCH_DATA vt_app_put_data, 0xA173FC38, 4
	.word fs_app_put_data
PATCH_DATA vt_app_put_del, 0xA173FC3C, 4
	.word fs_app_put_del
PATCH_DATA vt_app_put_data_comp, 0xA173FC40, 4
	.word fs_app_put_data_comp
PATCH_DATA vt_app_put_comp, 0xA173FC44, 4
	.word fs_app_put_comp
