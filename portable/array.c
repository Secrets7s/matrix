#include "array.h"

void mx_array_init (mx_array_pt parray)
{
    parray->count = 0;
    mx_dlist_init(&parray->dlist);
}

void mx_array_node_init (mx_array_node_pt pnode)
{
    pnode->owner = mx_null;
    mx_dlist_init(&pnode->dlist);
}

void mx_array_remove (mx_array_node_pt pnode)
{
    if (pnode->owner != mx_null)
    {
        pnode->owner->count --;
        pnode->owner = mx_null;
        mx_dlist_remove(&pnode->dlist);
    }
}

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

mx_size_t mx_array_count (mx_array_pt parray)
{
    return parray->count;
}

mx_bool_t mx_array_iscontain (mx_array_pt parray, mx_array_node_pt pnode)
{
    return (parray == pnode->owner);
}
