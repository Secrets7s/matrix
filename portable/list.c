#include "list.h"

/**
 * link list init
 * @param l: list pointer
 * @return: void
 */
void mx_list_init (mx_list_pt l)
{
    l->prev = l;
    l->next = l;
}

/**
 * insert the node before the specified list node
 * @param tl: target list pointer
 * @param l: list pointer
 * @return: void
 */
void mx_list_insert_before (mx_list_pt tl, mx_list_pt l)
{
    tl->prev->next = l;
    l->prev = tl->prev;
    l->next = tl;
    tl->prev = l;
}

/**
 * insert the node after the specified list node
 * @param tl: target list pointer
 * @param l: list pointer
 * @return: void
 */
void mx_list_insert_after (mx_list_pt tl, mx_list_pt l)
{
    tl->next->prev = l;
    l->next = tl->next;
    l->prev = tl;
    tl->next = l;
}

/**
 * remove the specified list node
 * @param: the list pointer
 * @return: void
 */
void mx_list_remove (mx_list_pt l)
{
    l->prev->next = l->next;
    l->next->prev = l->prev;
    l->prev = l;
    l->next = l;
}

/**
 * get the count of list
 * @param: the list pointer
 * @return: the count of list
 */
mx_usize_t mx_list_count (mx_list_pt tl)
{
    mx_usize_t count = 0;
    if (tl != mx_null)
    {
        mx_list_foreach(tl, l, {
            count ++;
        });
    }
    return count;
}
