/* MNG/MEMO - ARM64 linker script.
 * QEMU virt machine loads the kernel ELF at physical 0x40000000.
 * We run without MMU initially (identity mapping).
 */
ENTRY(_start)
SECTIONS
{
    . = 0x40000000;

    .text : {
        *(.text .text.*)
        *(.glue_7)
        *(.v4.bx)
    }

    .rodata : {
        *(.rodata .rodata.*)
        . = ALIGN(4);
        __initcall_start = .;
        KEEP(*(.initcall.1)) KEEP(*(.initcall.2)) KEEP(*(.initcall.3))
        __initcall_end = .;
    }

    .data : {
        *(.data .data.*)
    }

    .bss : {
        __bss_start = .;
        *(COMMON)
        *(.bss .bss.*)
        . = ALIGN(4);
        __bss_end = .;
    }

    kernel_end = .;
}
