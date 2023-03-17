#ifndef __MMBLOCK_H
#define __MMBLOCK_H
#include "memory.h"

typedef struct
{
    mx_memory_t memory;
    mx_usize_t bszie;
    mx_void_pt apointer;
    mx_void_pt fpointer;
} mx_mmblock_t, *mx_mmblock_pt;

#endif
