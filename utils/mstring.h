#ifndef __MSTRING_H
#define __MSTRING_H
#include "matrix.h"

int mx_strlen (const char* const s);
int mx_strcmp (const char *p1, const char *p2);
void mx_memset (mx_uint8_pt addr, mx_uint8_t value, mx_usize_t size);

#endif
