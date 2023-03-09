#include "array.h"

/**
 * initialize the specified array
 * @param parray: the descriptor of array
 * @return: void
 */
void mx_array_init (mx_array_pt parray)
{
    parray->count = 0;
    mx_dlist_init(&parray->dlist);
}

/**
 * initialize the specified array node
 * @param pnode: the descriptor of array node
 * @return: void
 */
void mx_array_node_init (mx_array_node_pt pnode)
{
    pnode->owner = mx_null;
    mx_dlist_init(&pnode->dlist);
}

/**
 * remove the specified array node from array which it is affiliated
 * @param pnode: the descriptor of array node
 * @return: void
 */
void mx_array_remove (mx_array_node_pt pnode)
{
    if (pnode->owner != mx_null)
    {
        pnode->owner->count --;
        pnode->owner = mx_null;
        mx_dlist_remove(&pnode->dlist);
    }
}

/**
 * add an array node to the specified array
 * @param parray: the descriptor of array
 * @param pnode: the descriptor of array node
 * @return: void
 */
void mx_array_add (mx_array_pt parray, mx_array_node_pt pnode)
{
    if (pnode->owner != mx_null)
    {
        pnode->owner->count --;
        mx_dlist_remove(&pnode->dlist);
    }
    parray->count ++;
    pnode->owner = parray;
    mx_dlist_insert_before(&parray->dlist, &pnode->dlist);
}

/**
 * get an array node from array by index
 * @param parray: the descriptor of array
 * @param index: array node index
 * @return: the descriptor of array node
 */
mx_array_node_pt mx_array_get (mx_array_pt parray, mx_usize_t index)
{
    mx_array_node_pt ret = mx_null;
    if (index < parray->count)
    {
        mx_usize_t i;
        if (parray->count - index - 1 < index)
        {
            i = parray->count - 1;
            mx_array_foreach_prev(parray, node, {
                if (i == index)
                {
                    ret = node;
                    break;
                }
                i --;
            });
        }
        else
        {
            i = 0;
            mx_array_foreach(parray, node, {
                if (i == index)
                {
                    ret = node;
                    break;
                }
                i ++;
            });
        }
    }
    return ret;
}

/**
 * get the index of the specified array node in his host
 * @param pnode: the descriptor of array node
 * @return: the index of array node
 */
mx_size_t mx_array_index (mx_array_node_pt pnode)
{
    mx_size_t count = -1;
    if (pnode->owner != mx_null)
    {
        mx_array_foreach(pnode->owner, node, {
            count ++;
            if (node == pnode)
            {
                break;
            }
        });
    }
    return count;
}

/**
 * get the count of the specified array
 * @param parray: the descriptor of array
 * @return: the count of node(s)
 */
mx_size_t mx_array_count (mx_array_pt parray)
{
    return parray->count;
}

/**
 * check whether the specified node contain in the array
 * @param parray: the descriptor of array
 * @param pnode: the descriptor of array node
 * @return: mx_true(contain) / mx_false(not contain)
 */
mx_bool_t mx_array_iscontain (mx_array_pt parray, mx_array_node_pt pnode)
{
    return (parray == pnode->owner);
}
