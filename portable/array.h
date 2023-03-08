#ifndef __ARRAY_H
#define __ARRAY_H
#include "matrix.h"
#include "dlist.h"
#include "general.h"
#include "assert.h"

/**
 * @note: make sure that the specified node in an array
 */
#define mx_array_node_next(node) ({ \
    assert_true((node)->owner != mx_null);    \
    mx_array_node_pt ret;   \
    if ((node)->dlist.next == &((node)->owner->dlist)) {   \
        ret = container((node)->owner->dlist.next, mx_array_node_t, dlist);  \
    } else {    \
        ret = container((node)->dlist.next, mx_array_node_t, dlist); \
    }   \
    ret;    \
})

#define mx_array_node_prev(node) ({ \
    assert_true((node)->owner != mx_null);    \
    mx_array_node_pt ret;   \
    if ((node)->dlist.prev == &((node)->owner->dlist)) {   \
        ret = container((node)->owner->dlist.prev, mx_array_node_t, dlist);  \
    } else {    \
        ret = container((node)->dlist.prev, mx_array_node_t, dlist); \
    }   \
    ret;    \
})

#define mx_array_foreach(array, node, ...) {    \
    for (mx_dlist_pt next = ((array)->dlist).next; next != &(array)->dlist; next = next->next) {   \
        mx_array_node_pt node = container(next, mx_array_node_t, dlist);    \
        __VA_ARGS__ \
    }   \
}

#define mx_array_foreach_prev(array, node, ...) {    \
    for (mx_dlist_pt prev = ((array)->dlist).prev; prev != &(array)->dlist; prev = prev->prev) {   \
        mx_array_node_pt node = container(prev, mx_array_node_t, dlist);    \
        __VA_ARGS__ \
    }   \
}

typedef struct
{
    mx_dlist_t dlist;
    mx_size_t count;
} mx_array_t, *mx_array_pt;

typedef struct
{
    mx_array_pt owner;
    mx_dlist_t dlist;
} mx_array_node_t, *mx_array_node_pt;

void mx_array_init (mx_array_pt parray);
void mx_array_node_init (mx_array_node_pt pnode);
void mx_array_remove (mx_array_node_pt pnode);
void mx_array_add (mx_array_pt parray, mx_array_node_pt pnode);
mx_array_node_pt mx_array_get (mx_array_pt parray, mx_usize_t index);
mx_size_t mx_array_index (mx_array_node_pt pnode);
mx_size_t mx_array_count (mx_array_pt parray);
mx_bool_t mx_array_iscontain (mx_array_pt parray, mx_array_node_pt pnode);

#endif
