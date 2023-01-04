#include "uart.h"

#define PL011_UARTDR                0x000
#define PL011_UARTFR                0x018
#define PL011_UARTFR_TXFF_BIT       5
#define PL011_UART0_BASE            0x09000000
#define PL011_UART0_SIZE            0x00001000

static mx_uint8_t readl(volatile mx_uint8_pt addr)
{
    return *addr;
}

static void writel(mx_uint8_t v, volatile mx_uint8_pt addr)
{
    *addr = v;
}

void put_string(char* str)
{
    int i;
    while (readl((mx_uint8_pt)(PL011_UART0_BASE + PL011_UARTFR)) & (1 << PL011_UARTFR_TXFF_BIT));

    for(i = 0; str[i] != 0; i++)
    {
        writel(str[i], (mx_uint8_pt)(PL011_UART0_BASE + PL011_UARTDR));
    }
}

void put_char(char c)
{
    while (readl((mx_uint8_pt)(PL011_UART0_BASE + PL011_UARTFR)) & (1 << PL011_UARTFR_TXFF_BIT));
    writel(c, (mx_uint8_pt)(PL011_UART0_BASE + PL011_UARTDR));
}
