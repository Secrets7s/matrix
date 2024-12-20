#include "matrix.h"
#include "stm32f4xx.h"
#include "memory.h"
#include "interrupt.h"
#include "thread.h"

extern void Image$$RW_IRAM1$$ZI$$Limit;
extern void Image$$RW_IRAM1$$Limit;

static mx_void_pt _head_start = (mx_void_pt)&Image$$RW_IRAM1$$ZI$$Limit;
/* FIXME: how to get the _head_end from .lds */
// static mx_void_pt _head_end = (mx_void_pt)&Image$$RW_IRAM1$$Limit;
static mx_void_pt _head_end = (mx_void_pt)(0x20000000 + 0x00020000);

/* customize, trigger a PENDSV interrupt */
void mx_thread_schedule ()
{
    /* record the CPU interrupt state */
    mx_usize_t istate = mx_interrupt_disable_nest();
    /* trigger PENDSV interrupt */
    SCB->ICSR |= SCB_ICSR_PENDSVSET_Msk;
    /* force enable interrupt for PENDSV */
    mx_interrupt_enable();
    /* recover CPU interrup state */
    mx_interrupt_enable_nest(istate);
}

/* the PENDSV interrupt handle */
static void pendsv_intr_handler (mx_void_pt param)
{
    /* do schedule */
    mx_thread_schedule_interrupt();
}

static void board_init ()
{
    SystemInit();
    /* 0 bit for pre-emption priority, 4 bits for subpriority
       that can disable interrupt nesting */
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_0);
    /* initialize memory */
    mx_memory_register("IRAM1", _head_start, _head_end - _head_start);
    /* configure PENDSV, NVIC and interrupt handle */
    NVIC_SetPriority(PendSV_IRQn, NVIC_EncodePriority(NVIC_PriorityGroup_0, 0, 0));
    mx_interrupt_register("pendsv-int14", 0x0e, pendsv_intr_handler, mx_null);
}
MX_BOARDINIT_EXPORT(board_init, 0);
