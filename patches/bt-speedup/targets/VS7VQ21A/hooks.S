#include <patch.inc>

PATCH_FREE 0xA0EF0000, 0x800

	.equ BT_UART_DIVISOR_921600, 0x0d
	.equ BT_UART_RTS_TRIGGER_921600, 6

PATCH bt_params, 0xA0175928, 12
	VENEER veneer_bt_set_params, bt_set_params

PATCH uart_divisor_default, 0xA002B6B6, 2
	movs r0, #BT_UART_DIVISOR_921600
PATCH uart_baud_default, 0xA002B6EE, 2
	str r2, [r5, #8]
PATCH uart_baud_fallback, 0xA002B702, 2
	str r2, [r5, #8]
PATCH_DATA uart_rts_trigger_921600, 0xA070DC80, 4
	.word BT_UART_RTS_TRIGGER_921600
PATCH bt_platform_static_alloc, 0xA003EC20, 8
	.p2align 2
	ldr r1, 1f
	bx r1
1:	.word bt_platform_static_alloc
