#include "interrupt.h"

/* interrupts table */
static mx_interrupt_handler_t intrtable[MX_INTERRUPT_NUM];

/**
 * register the interrupt handler to system
 * @param intno: the interrupt number
 * @param handler: the handler of the interrupt
 * @return: void
 */
void mx_interrupt_register (mx_size_t intno, mx_interrupt_handler_t handler)
{
    intrtable[intno] = handler;
}

/**
 * handle the interrupt by interrupt number
 * @param intno: the interrupt number
 * @return: void
 */
void mx_interrupt_handle (mx_size_t intno, mx_void_pt context)
{
    intrtable[intno](context);
}
