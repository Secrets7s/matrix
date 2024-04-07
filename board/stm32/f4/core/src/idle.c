#include "matrix.h"
#include "console.h"

mx_int32_t idle (void)
{
    consoleline("idle entried...");
    while (mx_true)
    {
        __asm volatile("nop");
    }
    return 0;
}
