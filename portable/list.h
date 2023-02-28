#ifndef __LIST_H
#define __LIST_H
#include "matrix.h"

/* double list definition */
typedef struct mx_list
{
    struct mx_list* prev;
    struct mx_list* next;
} mx_list_t, *mx_list_pt;

/**
 * this function will iterate the specified double list
 * @prototype: void mx_list_foreach (mx_list_pt, <l>, {...});
 * @note: do not change the struct of double list, such as remove or insert nodes
 */
#define mx_list_foreach(sl, l, ...) {   \
    mx_list_pt l; mx_bool_t flag = mx_true; \
    for (l = sl; l != sl || ({mx_bool_t rf = mx_false; if (flag) {flag = mx_false; rf = mx_true;} rf;}); l = l->next) {__VA_ARGS__}}

/* link list init */
void mx_list_init (mx_list_pt l);
/* insert the node before the specified list node */
void mx_list_insert_before (mx_list_pt tl, mx_list_pt l);
/* insert the node after the specified list node */
void mx_list_insert_after (mx_list_pt tl, mx_list_pt l);
/* remove the specified list node */
void mx_list_remove (mx_list_pt l);
/* get the count of list */
mx_usize_t mx_list_count (mx_list_pt tl);

#endif
