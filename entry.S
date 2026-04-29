.section .bss.monitor, "aw", %nobits
.balign 16
.global monitor_stack_top
monitor_stack:
	.skip 0x2000
monitor_stack_top:

.section .text.monitor, "ax", %progbits
.balign 2048
.global enter_monitor
.global monitor_vector
.global default_handler
.global smc_entry

.macro vector_slot handler
	.balign 0x80
	b \handler
.endm

monitor_vector:
	vector_slot default_handler    /* Current EL with SP0: sync */
	vector_slot default_handler    /* Current EL with SP0: IRQ */
	vector_slot default_handler    /* Current EL with SP0: FIQ */
	vector_slot default_handler    /* Current EL with SP0: SError */
	vector_slot default_handler    /* Current EL with SPx: sync */
	vector_slot default_handler    /* Current EL with SPx: IRQ */
	vector_slot default_handler    /* Current EL with SPx: FIQ */
	vector_slot default_handler    /* Current EL with SPx: SError */
	vector_slot smc_entry          /* Lower EL using AArch64: sync */
	vector_slot default_handler    /* Lower EL using AArch64: IRQ */
	vector_slot default_handler    /* Lower EL using AArch64: FIQ */
	vector_slot default_handler    /* Lower EL using AArch64: SError */
	vector_slot smc_entry          /* Lower EL using AArch32: sync */
	vector_slot default_handler    /* Lower EL using AArch32: IRQ */
	vector_slot default_handler    /* Lower EL using AArch32: FIQ */
	vector_slot default_handler    /* Lower EL using AArch32: SError */

.balign 0x800
enter_monitor:
	mov x0, #1
	msr SPSel, x0

	ldr x0, =monitor_stack_top
	mov sp, x0

	ldr x1, =__bss_start
	ldr x2, =__bss_end
clear_bss:
	cmp x1, x2
	b.hs clear_bss_done
	str xzr, [x1], #8
	b clear_bss
clear_bss_done:

	ldr x0, =monitor_vector
	msr VBAR_EL3, x0
	isb

	mrs x0, SCR_EL3
	orr x0, x0, #(1 << 0)   /* NS: next lower EL is non-secure. */
	orr x0, x0, #(1 << 10)  /* RW: next lower EL uses AArch64. */
	msr SCR_EL3, x0
	isb

	ret

default_handler:
	wfe
	b default_handler
