#ifndef __OARRAY_H
#define __OARRAY_H
#include "matrix.h"
#include "dlist.h"

typedef enum
{
    MX_OARRAY_SORT_NONE = 0,    // none order
    MX_OARRAY_SORT_ASCE,        // ascending order
    MX_OARRAY_SORT_DESC         // descending order
} mx_oarray_sort_t;

typedef struct
{
    mx_dlist_t dlist;
    mx_oarray_sort_t sort;
    mx_size_t count;
} mx_oarray_t, *mx_oarray_pt;

typedef struct
{
    mx_dlist_t dlist;
    mx_usize_t seque;
    mx_oarray_pt owner;
};


#endif
