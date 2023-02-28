#ifndef __GENERAL_H
#define __GENERAL_H
#include "matrix.h"

/* get the base by the property which contained inside */
#define container(addr, type, attr) ((type*)((mx_addr_t)addr - (mx_addr_t)(&((type*)0)->attr)))
/* get array length */
#define len(type, arr) (sizeof(arr) / sizeof(type))

#endif
