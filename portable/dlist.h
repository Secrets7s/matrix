#ifndef __DLIST_H
#define __DLIST_H
#include "matrix.h"

/* double list definition */
typedef struct mx_dlist
{
    struct mx_dlist* prev;
    struct mx_dlist* next;
} mx_dlist_t, *mx_dlist_pt;

/**
 * this function will iterate the specified double list
 * @prototype: void mx_dlist_foreach (mx_dlist_pt, <l>, {...});
 * @note: do not change the struct of double list, such as remove or insert nodes
 */
#define mx_dlist_foreach(sl, l, ...) {   \
    mx_dlist_pt l; mx_bool_t flag = mx_true; \
    for (l = sl; l != sl || ({mx_bool_t rf = mx_false; if (flag) {flag = mx_false; rf = mx_true;} rf;}); l = l->next) {__VA_ARGS__}}

/* double link list init */
void mx_dlist_init (mx_dlist_pt l);
/* insert the node before the specified double list node */
void mx_dlist_insert_before (mx_dlist_pt tl, mx_dlist_pt l);
/* insert the node after the specified double list node */
void mx_dlist_insert_after (mx_dlist_pt tl, mx_dlist_pt l);
/* remove the specified double list node */
void mx_dlist_remove (mx_dlist_pt l);
/* get the count of double list */
mx_usize_t mx_dlist_count (mx_dlist_pt tl);

#endif
