#include <patch.inc>

PATCH_FREE 0xA198B000, 0x1000

	.equ L2CAP_MTU, 1013
	.equ L2CAP_HEADER, 4
	.equ HCI_ACL_HEADER, 4
	.equ HCI_MAX_PACKET, L2CAP_MTU + L2CAP_HEADER + HCI_ACL_HEADER
	.equ L2CAP_RESEND_DELAY_MS, 1
	.equ RFCOMM_MAX_FRAME, 1000

PATCH bd_data_features, 0xA016F3B0, 16
	blx veneer_bd_data
	movs r2, #0xe1
	b 0xa016f3c0
	ARM_VENEER veneer_bd_data, bt_read_bd_data_command

PATCH_DATA twu_message_handler, 0xA016FFA4, 4
	.word bt_handle_twu_message

PATCH_DATA twu_max_rx_payload, 0xA197199C, 4
	.word HCI_MAX_PACKET
PATCH_DATA hci_max_rx_packet, 0xA19719CC, 4
	.word HCI_MAX_PACKET
PATCH_DATA hci_max_tx_packet, 0xA19719D4, 4
	.word HCI_MAX_PACKET
PATCH_DATA l2cap_mtu, 0xA1971ABC, 4
	.word L2CAP_MTU
PATCH_DATA l2cap_resend_delay, 0xA1971ACC, 4
	.word L2CAP_RESEND_DELAY_MS
PATCH_DATA rfcomm_max_frame, 0xA1971B94, 4
	.word RFCOMM_MAX_FRAME
