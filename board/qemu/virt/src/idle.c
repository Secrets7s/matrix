#include "matrix.h"
#include "console.h"

mx_int32_t idle (void)
{
    console("idle looping... \r\n");
    while (mx_true)
    {
        // volatile __asm("nop");
    }
    return 0;
}
