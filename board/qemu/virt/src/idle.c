#include "matrix.h"
#include "console.h"

mx_int32_t idle (void)
{
    console("idle entried... \r\n");
    while (mx_true)
    {
        asm volatile("nop");
    }
    return 0;
}
