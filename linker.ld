ENTRY(enter_monitor)

PHDRS
{
	text PT_LOAD FLAGS(5);
	data PT_LOAD FLAGS(6);
}

SECTIONS
{
	. = 0x0;

	.text : ALIGN(0x800) {
		KEEP(*(.text.monitor))
		*(.text.smc)
		*(.text*)
	} :text

	.rodata : ALIGN(16) {
		*(.rodata*)
	} :text

	.data : ALIGN(16) {
		*(.data*)
	} :data

	.bss (NOLOAD) : ALIGN(16) {
		__bss_start = .;
		*(.bss.monitor)
		*(.bss*)
		*(COMMON)
		__bss_end = .;
	} :data

	/DISCARD/ : {
		*(.comment)
		*(.note*)
		*(.eh_frame*)
	}
}
