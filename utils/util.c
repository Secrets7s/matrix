#include "bit.h"

/**
 * delay (cpu cycles)
 * @param lc: loop count
 * @return: void
 */
void mx_delay (mx_usize_t lc)
{
    while (lc--);
}
