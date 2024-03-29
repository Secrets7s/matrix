#include "matrix.h"
#include "stm32f4xx.h"

static void board_init ()
{
    SystemInit();
    /* 2 bit for pre-emption priority, 2 bits for subpriority */
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
}
MX_BOARDINIT_EXPORT(board_init, 0);
