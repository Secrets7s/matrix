#ifndef __MSTRING_H
#define __MSTRING_H
#include "stdtype.h"

mx_size_t mx_strlen (const char* const s);
mx_size_t mx_strcmp (const char *p1, const char *p2);
void mx_memset (mx_uint8_pt addr, mx_uint8_t value, mx_usize_t size);
char* mx_strtrim (char* str);
mx_size_t mx_strsplitc (char* str, char c, char** arr);
mx_bool_t mx_strisempt (char* str);
mx_void_pt mx_memcpy (mx_uint8_pt dest, mx_uint8_pt src, mx_usize_t count);
mx_string_pt mx_strcpy (mx_string_pt dst, mx_string_pt src);

#endif
