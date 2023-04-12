#ifndef __ERROR_H
#define __ERROR_H
#include "stdtype.h"

/* error check */
#define mx_error_isok(eno) (eno > 0)
#define mx_error_iswr(eno) (eno < 1)

typedef enum
{
    DEV_EOK = 1,
    DEV_EER = 0,
    DEV_ERO = -1,
    DEV_EWO = -2,
} mx_error_device;

#endif
