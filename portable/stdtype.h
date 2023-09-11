#ifndef __STDTYPE_H
#define __STDTYPE_H
#include "platform.h"

#define mx_null    (void*)0
#define mx_true    1
#define mx_false   0
#define mx_io volatile

/* common definition */
#define MX_BYTEWIDE  8
#define MX_BYTEWIDE_NUM  3
#define MX_BYTEWIDE_MASK (MX_BYTEWIDE - 1)

/* cpu bit wide relevant */
#if defined(MX_CPU_BITWIDE)
    #if(MX_CPU_BITWIDE == 32)
        #define MX_CPU_BITWIDE_NUM 2
    #elif(MX_CPU_BITWIDE == 64)
        #define MX_CPU_BITWIDE_NUM 3
    #else
        #error "MX_CPU_BITWIDE definition error."
    #endif
    #define MX_CPU_BITWIDE_BYTE (MX_CPU_BITWIDE / 8)
    #define MX_CPU_BITWIDE_MASK (MX_CPU_BITWIDE_BYTE - 1)
#elif
    #error "please definition the MX_CPU_BITWIDE!"
#endif

/* compiler */
#if defined(__GNUC__)
    #define mx_inline inline
    #define mx_weak __attribute((weak))
#else
    #error "please specify the compiler!"
#endif

/* define unsigned 8bits pointer */
typedef mx_uint8_t* mx_uint8_pt;

/* define unsigned 16bits pointer */
typedef mx_uint16_t* mx_uint16_pt;

/* define unsigned 32bits pointer */
typedef mx_uint32_t* mx_uint32_pt;

/* define unsigned 64bits pointer */
typedef mx_uint64_t* mx_uint64_pt;

/* define signed 8bits pointer */
typedef mx_int8_t* mx_int8_pt;

/* define signed 16bits pointer */
typedef mx_int16_t* mx_int16_pt;

/* define signed 32bits pointer */
typedef mx_int32_t* mx_int32_pt;

/* define signed 64bits pointer */
typedef mx_int64_t* mx_int64_pt;

/* define unsigned machine wide pointer */
typedef mx_usize_t* mx_usize_pt;

/* define signed machine wide pointer */
typedef mx_size_t* mx_size_pt;

/* define unknown pointer */
typedef void* mx_void_pt;

/* define machine address wide */
typedef mx_usize_t mx_addr_t;

/* define machine address wide pointer */
typedef mx_usize_t* mx_addr_pt;

/* define bool type */
typedef mx_uint8_t mx_bool_t;

/* define string type */
typedef char* mx_string_pt;

#endif
