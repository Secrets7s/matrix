#ifndef __MEMORY_H
#define __MEMORY_H
#include "matrix.h"
#include "dlist.h"
#include "general.h"

#define mx_memory_container(addr, attribute) container(addr, mx_memory_t, attribute)
#define mx_memory_next(memory) container(memory->dlist.next, mx_memory_t, dlist)
#define mx_memory_prev(memory) container(memory->dlist.prev, mx_memory_t, dlist)

typedef struct
{
    char* name;         // memory algorithm name
    mx_void_pt addr;    // start address of memory space
    mx_usize_t size;    // size of memory space
    mx_void_pt end;     // end address of memory space
    mx_void_pt ops;     // memory algorithm operations
    mx_dlist_t dlist;   // double list
} mx_memory_t, *mx_memory_pt;

typedef void (*mx_memory_mount_t) (mx_memory_pt pmemory, mx_void_pt parm);
typedef mx_void_pt (*mx_memory_alloc_t) (mx_memory_pt pmemory, mx_usize_t size);
typedef void (*mx_memory_free_t) (mx_memory_pt pmemory, mx_void_pt addr);

typedef struct
{
    mx_memory_mount_t mount;
    mx_memory_alloc_t alloc;
    mx_memory_free_t free;
} mx_memory_ops_t, *mx_memory_ops_pt;

void mx_memory_mount (mx_memory_pt pmemory, char* name, mx_memory_ops_pt ops,
                      mx_void_pt addr, mx_usize_t size, mx_void_pt parm);
mx_void_pt mx_memory_alloc (mx_memory_pt pmemory, mx_usize_t size);
void mx_memory_free (mx_memory_pt pmemory, mx_void_pt addr);

#endif
