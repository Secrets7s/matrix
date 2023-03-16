#ifndef __MEMORY_H
#define __MEMORY_H
#include "matrix.h"

typedef struct
{
    char* name;
    mx_void_pt addr;
    mx_usize_t size;
    mx_void_pt data;
    mx_void_pt ops;
} mx_memory_t, *mx_memory_pt;

typedef void (*mx_memory_init_t) (mx_memory_pt pmemory, mx_void_pt addr, mx_usize_t size, mx_void_pt parm);
typedef mx_void_pt (*mx_memory_alloc_t) (mx_memory_pt pmemory, mx_usize_t size);
typedef void (*mx_memory_free_t) (mx_memory_pt pmemory, mx_void_pt addr);

typedef struct
{
    mx_memory_init_t init;
    mx_memory_alloc_t alloc;
    mx_memory_free_t free;
} mx_memory_ops_t, *mx_memory_ops_pt;

void mx_memory_init (mx_memory_pt pmemory, mx_void_pt addr, mx_usize_t size, mx_void_pt parm);
mx_void_pt mx_memory_alloc (mx_memory_pt pmemory, mx_usize_t size);
void mx_memory_free (mx_memory_pt pmemory, mx_void_pt addr);

#endif
