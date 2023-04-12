#ifndef __MMBLOCK_H
#define __MMBLOCK_H
#include "matrix.h"

typedef struct
{
    mx_void_pt addr;        // start address of memory space
    mx_usize_t size;        // size of memory space
    mx_void_pt end;         // end address of memory space
    mx_usize_t bsize;       // block size
    mx_void_pt allocaddr;
    mx_void_pt apointer;
    mx_void_pt fpointer;
} mx_mmblock_t, *mx_mmblock_pt;

void mx_mmblock_init (mx_mmblock_pt pmmblock, mx_void_pt addr, mx_usize_t size, mx_usize_t bsize);
mx_void_pt mx_mmblock_alloc (mx_mmblock_pt pmmblock);
void mx_mmblock_free (mx_mmblock_pt pmmblock, mx_void_pt addr);
void mx_mmblock_freeall (mx_mmblock_pt pmmblock);

#endif
