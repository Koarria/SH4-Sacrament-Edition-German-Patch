ENTRY(entry)
SECTIONS {
 . = 0x140001000;
 .text : { *(.text*) }
 . = ALIGN(0x1000);
 .rdata : { *(.rodata*) *(.data.rel.ro*) }
 . = ALIGN(0x1000);
 .data : { *(.data*) *(.iat) }
 . = ALIGN(0x1000);
 .bss (NOLOAD) : { *(.bss*) *(COMMON) }
 /DISCARD/ : { *(.comment*) *(.note*) *(.eh_frame*) }
}
