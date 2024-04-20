#include "matrix.h"
#include "stm32f4xx.h"
#include "memory.h"

extern void Image$$RW_IRAM1$$ZI$$Limit;
extern void Image$$RW_IRAM1$$Limit;

static mx_void_pt _head_start = (mx_void_pt)&Image$$RW_IRAM1$$ZI$$Limit;
static mx_void_pt _head_end = (mx_void_pt)&Image$$RW_IRAM1$$Limit;

static void board_init ()
{
    SystemInit();
    /* 2 bit for pre-emption priority, 2 bits for subpriority */
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    /* initialize memory */
    mx_memory_register("IRAM1", _head_start, _head_end - _head_start);
}
MX_BOARDINIT_EXPORT(board_init, 0);
