#include "bit.h"

/**
 * get the msb index
 * @param data: target data
 * @return: the msb index, it will return -1 when the target data is 0
 */
#if(MX_CPU_BITWIDE == 32)
mx_int8_t msbindex (mx_uint32_t data)
#else
mx_int8_t msbindex (mx_uint64_t data)
#endif
{
    mx_int8_t i;
    for (i = -1; data != 0; data >>= 1)
    {
        i++;
    }
    return i;
}

/**
 * get the lsb index
 * @param data: target data
 * @return: the lsb index, it will return -1 when the target data is 0
 */
#if(MX_CPU_BITWIDE == 32)
mx_int8_t lsbindex (mx_uint32_t data)
#else
mx_int8_t lsbindex (mx_uint64_t data)
#endif
{
    mx_int8_t i = -1;
    if (data != 0)
    {
        for (i = 0; (data & 0x01U) != 1; data >>= 1)
        {
            i++;
        }
    }
    return i;
}

/**
 * delay (cpu cycles)
 * @param lc: loop count
 * @return: void
 */
void mx_delay (mx_usize_t lc)
{
    while (lc--);
}
