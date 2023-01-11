#ifndef __UART_H
#define __UART_H
#include "matrix.h"

void put_string(char* str);
void put_char(char c);
mx_int16_t get_char (void);

#endif
