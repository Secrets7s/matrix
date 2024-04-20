#ifndef __MEMORY_H
#define __MEMORY_H
#include "dlist.h"
#include "mmflat.h"

#define mx_memory_container(addr, attribute) container(addr, mx_memory_t, attribute)
#define mx_memory_next(memory) container(memory->dlist.next, mx_memory_t, dlist)
#define mx_memory_prev(memory) container(memory->dlist.prev, mx_memory_t, dlist)

#define mx_memory_register(name, start, size) { \
    static mx_memory_t _memory; \
    mx_memory_mount(&_memory, name, start, size);   \
}

typedef struct
{
    mx_string_pt name;
    mx_void_pt start;
    mx_usize_t size;
    mx_void_pt end;
    mx_mmflat_t mmflat;
    mx_dlist_t dlist;
} mx_memory_t, *mx_memory_pt;

void mx_memory_mount (mx_memory_pt pmemory, mx_string_pt name, mx_void_pt start, mx_usize_t size);
mx_void_pt mx_memory_alloc (mx_usize_t size);
void mx_memory_free (mx_void_pt addr);

#endif
