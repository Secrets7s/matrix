#include "interrupt.h"

/* interrupts table */
static mx_interrupt_t intrtable[MX_INTERRUPT_NUM];
/* interrupted context, for thread switch in interrupt */
static mx_void_pt intrdcontext = mx_null;
/* interrupted flag */
static mx_bool_t intrdflag = mx_false;

/**
 * mark the interrupt already entried
 * @param context: the context the thread which is interrupted by called interrupt handle
 * @return: void
 */
void mx_interrupt_enter (mx_void_pt context)
{
    /* mark enter the interrupt */
    intrdflag = mx_true;
    /* save the interrupted thread's context */
    intrdcontext = context;
}

/**
 * mark the interrupt already left, clear all flags
 * @param: void
 * @return: void
 */
void mx_interrupt_leave (void)
{
    /* clear the interrupted thread's context */
    intrdcontext = mx_null;
    /* mark leave the interrupt */
    intrdflag = mx_false;
}

/**
 * get the thread's context which has been interrupted
 * @param: void
 * @return: the context of interrupted thread
 */
mx_void_pt mx_interrupt_getcontext ()
{
    mx_void_pt temp = intrdcontext;
    mx_interrupt_leave();
    return temp;
}

/**
 * check if it is currently interrupted
 * @param:void
 * @return: mx_true/mx_false
 */
mx_bool_t mx_interrupt_isentered ()
{
    return intrdflag;
}

/**
 * register the interrupt handler to system
 * @param name: interrupt name
 * @param intno: the interrupt number
 * @param handler: the handler of the interrupt
 * @param param: interrupt parameter
 * @return: void
 */
void mx_interrupt_register (char* name, mx_usize_t intno, mx_interrupt_handler_t handler, mx_void_pt param)
{
    intrtable[intno].name = name;
    intrtable[intno].handler = handler;
    intrtable[intno].param = param;
}

/**
 * handle the interrupt by interrupt number
 * @param intno: the interrupt number
 * @return: void
 */
void mx_interrupt_handle (mx_usize_t intno)
{
    if (intno < MX_INTERRUPT_NUM && intrtable[intno].handler != mx_null)
    {
        intrtable[intno].handler(intrtable[intno].param);
    }
}
