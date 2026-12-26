/* MNG/MEMO - ARM64 CPU initialization (minimal). */
#include <memo/console.h>
#include <memo/arch.h>

const char arch_name[] = "arm64";

void arch_early_init(void)
{
    /* No GDT/TSS/IDT on ARM64 yet. Minimal:
     * - Keep exceptions default (EL2/HVC mode under QEMU -kernel)
     * - Nothing else needed for first boot
     */
    printk("[ ARM64 ] arch_early_init: minimal ARM64 init done\n");
}

uintptr_t arch_boot_stack_top(void)
{
    return (uintptr_t)&boot_stack_top;
}

void arch_set_kernel_stack(uintptr_t top)
{
    /* Nothing to do yet (no per-task stack switching on ARM64 yet) */
    (void)top;
}
