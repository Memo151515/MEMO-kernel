/* Minimal AArch64 bring-up console for QEMU virt (PL011 UART0). */
#include <stdint.h>

#define UART0 ((volatile uint32_t *)0x09000000UL)
#define UART_DR 0
#define UART_FR 6
#define UART_IBRD 9
#define UART_FBRD 10
#define UART_LCRH 11
#define UART_CR 12
#define UART_FR_TXFF (1u << 5)

static void uart_putc(char c)
{
    if (c == '\n') uart_putc('\r');
    while (UART0[UART_FR] & UART_FR_TXFF) {}
    UART0[UART_DR] = (uint32_t)(uint8_t)c;
}

static void uart_puts(const char *s)
{
    while (*s) uart_putc(*s++);
}

void arm64_main(void)
{
    UART0[UART_CR] = 0;
    UART0[UART_IBRD] = 13;
    UART0[UART_FBRD] = 1;
    UART0[UART_LCRH] = 0x70;
    UART0[UART_CR] = 0x301;
    uart_puts("MNG/MEMO ARM64 booted on QEMU virt\n");
    uart_puts("PL011 UART is alive; MMU, GIC, timer, scheduler and userland are not ported yet.\n");
    for (;;) __asm__ volatile("wfi");
}
