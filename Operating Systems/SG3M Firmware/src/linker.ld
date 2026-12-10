ENTRY (_start)

SECTIONS {
    STACK_BASE = .;
    . = 0x000FFFFF;
    STACK_TOP = .;
    . = 0x18100800;
    .text   : { *(.text) }
    .rodata : { *(.rodata) }
    .data   : { *(.data) }
    .bss    : { *(.bss COMMON) }
    _EOI = .;
}