#include "memory.h"

typedef struct
{
    mx_memory_t memory;
    mx_usize_t bszie;
    mx_void_pt apointer;
    mx_void_pt fpointer;
} mmblock_t;
