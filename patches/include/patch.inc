	.syntax unified
	.thumb

.macro PATCH name, addr, size
	.section .patch.\name, "ax", %progbits
	.p2align 1
.endm

.macro PATCH_FREE origin, length
.endm

.macro PATCH_DATA name, addr, size
	.section .patch.\name, "a", %progbits
.endm

.macro VENEER name, target
	.p2align 2
\name:
	bx pc
	nop
	.arm
	ldr pc, [pc, #-4]
	.word \target
	.thumb
.endm

.macro ARM_VENEER name, target
	.p2align 2
	.arm
\name:
	ldr pc, [pc, #-4]
	.word \target
	.thumb
.endm
