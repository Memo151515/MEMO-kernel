/* MNG/MEMO - ARM64 entry point.
 * QEMU virt loads the kernel ELF at physical 0x40000000 and jumps here
 * at EL2. We run without MMU initially (identity mapping), set up a
 * stack, clear .bss, and jump into kernel_main.
 *
 * Built with:
 *   aarch64-linux-gnu-as -c boot.S -o build/arm64/boot.o
 */

    .section .text
    .global _start
    .align 4

_start:
    /* QEMU virt may start secondary CPUs; park all but CPU0. */
    mrs x0, mpidr_el1
    and x0, x0, #0xff
    cbz x0, 1f
0:  wfi
    b 0b
1:
    /* Set up a stack below the kernel image */
    ldr x1, =boot_stack_top
    mov sp, x1

    /* Clear .bss (zero-initialized memory) */
    ldr x0, =__bss_start
    ldr x1, =__bss_end
clr_bss_loop:
    cmp x0, x1
    b.hs clr_bss_done
    str xzr, [x0], #8
    b clr_bss_loop
clr_bss_done:

    /* Call kernel_main */
    bl arm64_main

.hang:
    wfi
    b .hang

    .section .bss
    .align 12
boot_stack:
    .skip 16384           /* 16 KiB boot stack */
boot_stack_top:

