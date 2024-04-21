#ifndef __MEMORY_H
#define __MEMORY_H
#include "dlist.h"
#include "mmflat.h"

/* get the memory descriptor by attribute */
#define mx_memory_container(addr, attribute) container(addr, mx_memory_t, attribute)
/* get the next memroy */
#define mx_memory_next(memory) container(memory->dlist.next, mx_memory_t, dlist)
/* get the previous memory */
#define mx_memory_prev(memory) container(memory->dlist.prev, mx_memory_t, dlist)

/**
 * register a head memory region without the descriptor
 * @prototype: void mx_memory_register (mx_string_pt, mx_void_pt, mx_usize_t);
 * @note: it's a package for `mx_memory_mount`
 */
#define mx_memory_register(name, start, size) { \
    static mx_memory_t _i_memory; \
    mx_memory_mount(&_i_memory, name, start, size);   \
}

/* memory descriptor definition */
typedef struct
{
    mx_string_pt name;
    mx_void_pt start;
    mx_usize_t size;
    mx_void_pt end;
    mx_mmflat_t mmflat;
    mx_dlist_t dlist;
} mx_memory_t, *mx_memory_pt;

/* mount a head memory region to the heap memory chain */
void mx_memory_mount (mx_memory_pt pmemory, mx_string_pt name, mx_void_pt start, mx_usize_t size);
/* allocate a memory from the chain of head memory */
mx_void_pt mx_memory_alloc (mx_usize_t size);
/* free a memory */
void mx_memory_free (mx_void_pt addr);

#endif
