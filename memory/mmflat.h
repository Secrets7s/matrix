#ifndef __MMFLAT_H
#define __MMFLAT_H
#include "carray.h"

typedef struct
{
    mx_carray_node_t cnode;
    mx_usize_t attr;
    mx_usize_t size;
} mx_mmflat_head_t, *mx_mmflat_head_pt;

typedef struct
{
    mx_carray_t carray;
    mx_void_pt start;
    mx_usize_t size;    /* total size */
    mx_usize_t fsize;   /* free size */
} mx_mmflat_t, *mx_mmflat_pt;

void mx_mmflat_init (mx_mmflat_pt pmmflat, mx_void_pt start, mx_usize_t size);
mx_void_pt mx_mmflat_alloc (mx_mmflat_pt pmmflat, mx_usize_t size);
void mx_mmflat_free (mx_mmflat_pt pmmflat, mx_void_pt addr);

#endif
