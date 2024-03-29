#ifndef __UART_H
#define __UART_H
#include "device.h"
#include "semaphore.h"

typedef enum
{
    MX_UART_BAUDRATE_4800,
    MX_UART_BAUDRATE_9600,
    MX_UART_BAUDRATE_115200
} mx_uart_baudrate_t;

typedef struct
{
    mx_device_t dev;
} mx_uart_t, *mx_uart_pt;

#endif
