#include "matrix.h"
#include "console.h"

mx_int32_t idle (void)
{
    console("idle entried... \r\n");
    while (mx_true)
    {
        __asm volatile("nop");
    }
    return 0;
}
