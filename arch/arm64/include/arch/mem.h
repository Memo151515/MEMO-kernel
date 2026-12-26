/* MNG/MEMO - ARM64 memory maps (minimal, MMU-off safe). */
#pragma once

/* ARM virt machine: kernel typically at 0x40000000 with -kernel,
 * but for a hobby no-MMU port we keep things simple. */
#define PHYS_BASE 0ULL
#define KERNEL_VMA 0x40000000ULL
#define PHYS_TO_VIRT(p) ((void *)((uint64_t)(p)))
#define KIMAGE_TO_PHYS(v) ((uint64_t)(uintptr_t)(v))
#define VIRT_TO_PHYS(v) ((uint64_t)(uintptr_t)(v))

/* Granule size: 4KiB (standard for ARM64) */
#define ARM64_PAGE_SHIFT 12
#define ARM64_PAGE_SIZE (1ULL << ARM64_PAGE_SHIFT)
#define ARM64_SECTION_SHIFT 18
#define ARM64_SECTION_SIZE (1ULL << ARM64_SECTION_SHIFT)
