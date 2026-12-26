/* MNG/MEMO - ARM64 (AArch64) architecture helpers.
 * Injected via include/memo/arch.h when __aarch64__ is defined.
 * Provides cli/sti/hlt and other low-level helpers.
 */
#pragma once

#include <stdint.h>

/* Disable IRQs via DAIF set */
static inline void cli(void) {
    __asm__ volatile("msr daifset, #2" ::: "memory");
}

/* Enable IRQs via DAIF clear */
static inline void sti(void) {
    __asm__ volatile("msr daifclr, #2" ::: "memory");
}

static inline uintptr_t irq_save(void) {
    uintptr_t daif;
    __asm__ volatile("mrs %0, daif\n\tmsr daifset, #2" : "=r"(daif) :: "memory");
    return daif;
}
static inline void irq_restore(uintptr_t daif) {
    __asm__ volatile("msr daif, %0" :: "r"(daif) : "memory");
}

/* Wait for interrupt */
static inline void hlt(void) {
    __asm__ volatile("wfi" ::: "memory");
}
