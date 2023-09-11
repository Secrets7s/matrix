#ifndef __BIT_H
#define __BIT_H
#include "stdtype.h"

/* basic data type processing */
#if(MX_CPU_BITWIDE == 32)
#define SETBIT(var, index) ((var) |= (0x01U << (index)))      // set the bit to 1.
#define CLSBIT(var, index) ((var) &= (~(0x01U << (index))))   // clear the bit to 0.
#define FILRNG(var, maxindex, minindex, value) ((var) = ((((var) & (((value) << (minindex)) | ((~(0xffffffffU << (minindex))) & (var)))) | ((value) << (minindex))) | (((var) >> ((maxindex) + 1)) << ((maxindex) + 1))))   // fill in the specified range with specified data.
#else
#define SETBIT(var, index) ((var) |= (0x01UL << (index)))     // set the bit to 1.
#define CLSBIT(var, index) ((var) &= (~(0x01UL << (index))))  // clear the bit to 0.
#define FILRNG(var, maxindex, minindex, value) ((var) = ((((var) & (((mx_uint64_t)(value) << (minindex)) | ((~(0xffffffffffffffffUL << (minindex))) & (var)))) | ((mx_uint64_t)(value) << (minindex))) | (((var) >> ((maxindex) + 1)) << ((maxindex) + 1))))    // fill in the specified range with specified data.
#endif
#define GETBIT(var, index) (((var) >> (index)) & 0x01U)       // get the bit.
#define FLPBIT(var, index) (GETBIT(var, index) == 1 ? CLSBIT(var, index) : SETBIT(var, index))    // flip the bit.

/* bit mask */
#if(MX_CPU_BITWIDE == 32)
#define BITMSK(index) (1U << (index))           // get the mask by index
#define RNGMSK(end, start) ((0xFFFFFFFFU >> (32 - ((end) - (start) + 1))) << (start))   // get the mask by index range, as long as (end - start) is less than 32
#define FILMSKS(var, mask, value) ((var) = (((var) & (~(mask))) | (((value) << lsbindex(mask)) & (mask))))  // fill the specified data which start at 0 with bit mask
#else
#define BITMSK(index) (1UL << (index))          // get the mask by index
#define RNGMSK(end, start) ((0xFFFFFFFFFFFFFFFFUL >> (64 - ((end) - (start) + 1))) << (start))  // get the mask by index range, as long as (end - start) is more than 32
#define FILMSKS(var, mask, value) ((var) = (((var) & (~(mask))) | (((mx_uint64_t)(value) << lsbindex(mask)) & (mask)))) // fill the specified data which start at 0 with bit mask
#endif
#define SETMSK(var, mask) ((var) |= (mask))     // set the bit value of the mask bit to 1
#define CLSMSK(var, mask) ((var) &= (~(mask)))  // clear the bit value of the mask bit to 0
#define GETMSK(var, mask) ((var) & (mask))      // get the value by bit mask
#define FILMSK(var, mask, value) ((var) = (((var) & (~(mask))) | ((value) & (mask))))   // fill the specified data with bit mask
#define GETMSKS(var, mask) (((var) & (mask)) >> lsbindex(mask))     // get the value by bit mask and shift it to start at address 0

#if(MX_CPU_BITWIDE == 32)
/* get the msb index */
mx_int8_t msbindex (mx_uint32_t data);
/* get the lsb index */
mx_int8_t lsbindex (mx_uint32_t data);
#else
/* get the msb index */
mx_int8_t msbindex (mx_uint64_t data);
/* get the lsb index */
mx_int8_t lsbindex (mx_uint64_t data);
#endif

#endif
