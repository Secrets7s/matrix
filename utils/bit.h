#ifndef __BIT_H
#define __BIT_H
#include "stdtype.h"

/* basic data type processing, the "index" argument can't exceed 31 */
#define SETBIT(var, index) ((var) |= (0x01U << (index)))      // set the bit to 1.
#define CLSBIT(var, index) ((var) &= (~(0x01U << (index))))   // clear the bit to 0.
#define GETBIT(var, index) (((var) >> (index)) & 0x01U)       // get the bit.
#define FLPBIT(var, index) (GETBIT(var, index) == 1 ? CLSBIT(var, index) : SETBIT(var, index))    // flip the bit.
#define FILRNG(var, maxindex, minindex, value) ((((var) & (((value) << (minindex)) | ((~(0xffffffffU << (minindex))) & (var)))) | ((value) << (minindex))) | (((var) >> ((maxindex) + 1)) << ((maxindex) + 1)))    // fill in the specified range with specified data.

/* bit mask */
#define BITMSK(index) (1UL << (index))          // get the mask by index
#define RNGMSK(end, start) ((0xFFFFFFFFU >> (32 - ((end) - (start) + 1))) << (start))   // get the mask by index range, as long as (end - start) is less than 32, you can use this function without using RNGMSK64
#define RNGMSK64(end, start) ((0xFFFFFFFFFFFFFFFFUL >> (64 - ((end) - (start) + 1))) << (start))
#define SETMSK(var, mask) ((var) |= (mask))     // set the bit value of the mask bit to 1
#define CLSMSK(var, mask) ((var) &= (~(mask)))  // clear the bit value of the mask bit to 0
#define GETMSK(var, mask) ((var) & (mask))      // get the value by bit mask
#define FILMSK(var, mask, value) ((var) = (((var) & (~(mask))) | ((value) & (mask))))   // fill the specified data with bit mask
#define FILMSKST(var, mask, value) ((var) = (((var) & (~(mask))) | ((value << lsbindex(mask)) & (mask))))   // fill the specified data which start at 0 with bit mask

/* get the msb index */
mx_int8_t msbindex (mx_uint32_t data);
/* get the lsb index */
mx_int8_t lsbindex (mx_uint32_t data);

#endif
