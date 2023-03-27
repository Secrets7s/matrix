#ifndef __MEMORY_H
#define __MEMORY_H
#include "matrix.h"
#include "oarray.h"
#include "general.h"

#define mx_memory_container(addr, attribute) container(addr, mx_memory_t, attribute)
#define mx_memory_next(memory) container(memory->dlist.next, mx_memory_t, dlist)
#define mx_memory_prev(memory) container(memory->dlist.prev, mx_memory_t, dlist)

typedef enum
{
    MX_MEMORY_TYPE_UNDEFINE = 0,
    MX_MEMORY_TYPE_BLOCK,
    MX_MEMORY_TYPE_FLAT
} mx_memory_type_t;

typedef struct
{
    mx_oarray_node_t node;  // (must be in the first place)
    mx_memory_type_t type;  // memory type (need specify by subclass)
    mx_void_pt addr;        // start address of memory space
    mx_usize_t size;        // size of memory space
    mx_void_pt end;         // end address of memory space
    mx_usize_t gran;        // allocation granularity (need specify by subclass if use)
    mx_void_pt ops;         // memory algorithm operations
} mx_memory_t, *mx_memory_pt;

typedef void (*mx_memory_init_t) (mx_memory_pt pmemory, mx_void_pt parm);
typedef mx_void_pt (*mx_memory_alloc_t) (mx_memory_pt pmemory, mx_usize_t size);
typedef void (*mx_memory_free_t) (mx_memory_pt pmemory, mx_void_pt addr);

typedef struct
{
    mx_memory_init_t init;
    mx_memory_alloc_t alloc;
    mx_memory_free_t free;
} mx_memory_ops_t, *mx_memory_ops_pt;

void mx_memory_mount (mx_memory_pt pmemory, mx_memory_ops_pt ops,
                      mx_void_pt addr, mx_usize_t size, mx_void_pt parm);
mx_void_pt mx_memory_alloc (mx_usize_t size);
void mx_memory_free (mx_void_pt addr);

#endif
