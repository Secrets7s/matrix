#include "matrix.h"
#include "uart.h"
#include "GICv3.h"
#include "interrupt.h"
#include "console.h"
#include "bit.h"
#include "semaphore.h"

extern mx_semaphore_t tsem;

/* uart interrupt handler */
static void uart_intr_handler ()
{
    mx_int16_t ch = get_char();
    console("%c\r\n", (char)ch);
    if ((char)ch == 'a')
    {
        console("mx_semaphore_sign(&tsem, 10);\r\n");
        mx_semaphore_sign(&tsem, 10);
    }
    else
    {
        console("mx_semaphore_sign(&tsem, 20);\r\n");
        mx_semaphore_sign(&tsem, 20);
    }
}

static void uart_init ()
{
    mx_uint16_pt uartcr = (mx_uint16_pt)PL011_UARTCR;
    mx_uint16_pt uartimsc = (mx_uint16_pt)PL011_UARTIMSC;

    /* uart spi interrupt configuration */
    SetSPIRoute(PL011_UART0_IRQNUM, 0, gicdirouter_ModeSpecific);    // Route INTID 33 to 0.0.0.0 (this core)
    SetSPIPriority(PL011_UART0_IRQNUM, 0);                           // Set INTID 33 to priority to 0
    ConfigureSPI(PL011_UART0_IRQNUM, gicdicfgr_Level);               // Set INTID 33 as level-sensitive
    EnableSPI(PL011_UART0_IRQNUM);                                   // Enable INTID 33

    /* register uart interrupt handler to system */
    mx_interrupt_register(PL011_UART0_IRQNUM, uart_intr_handler);

    /* uart configuration */
    SETBIT(*uartimsc, 4);   // enable uart rx interrupt
    SETBIT(*uartcr, 0);     // enable uart
}
MX_BOARDINIT_EXPORT(uart_init, 1);
