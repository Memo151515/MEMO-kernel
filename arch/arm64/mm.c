/* MNG/MEMO - ARM64 memory management (minimal).
 * We run with MMU off initially — identity mapping (phys == virt).
 * Full stage-1 translation setup is a later milestone.
 */
#include <memo/arch.h>

uint64_t kernel_cr3(void) { return 0; }          /* no paging yet */

void arch_map_mmio(uint64_t phys, size_t size)
{
    /* With MMU off, MMIO regions are already accessible at their
     * physical addresses — nothing to map. */
    (void)phys; (void)size;
}

void arch_mm_init(uintptr_t ram_limit, uintptr_t mmio, size_t mmio_size)
{
    (void)ram_limit; (void)mmio; (void)mmio_size;
    /* Future: build stage-1 translation tables, enable MMU (SCTLR_EL1.M),
     * map RAM identity + higher-half, mark MMIO device memory. */
}
