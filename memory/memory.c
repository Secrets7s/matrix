#include "memory.h"
#include "assert.h"

static mx_dlist_pt mmbase = mx_null;

mx_inline static void order_insert (mx_memory_pt pmemory)
{
    if (mmbase != mx_null)
    {
        pmemory->dlist.next = mx_null;
        mx_memory_pt next;
        mx_dlist_foreach(mmbase, dl, {
            next = mx_memory_container(dl, dlist);
            if ((mx_usize_t)pmemory->end < (mx_usize_t)next->addr)
            {
                assert_true((mx_usize_t)(mx_memory_prev(next)->end) < (mx_usize_t)pmemory->addr);
                mx_dlist_insert_before(dl, &pmemory->dlist);
                break;
            }
        });
        if (pmemory->dlist.next == mx_null)
        {
            assert_true((mx_usize_t)(mx_memory_container(mmbase->prev, dlist)->end) < (mx_usize_t)pmemory->addr);
            mx_dlist_insert_before(mmbase, &pmemory->dlist);
        }
    }
    else
    {
        mmbase = &pmemory->dlist;
    }
}

void mx_memory_mount (mx_memory_pt pmemory, char* name, mx_memory_ops_pt ops,
                      mx_void_pt addr, mx_usize_t size, mx_void_pt parm)
{
    assert_true(pmemory != mx_null);
    assert_true(name != mx_null);
    assert_true(ops != mx_null);
    assert_true(addr != mx_null);
    assert_true(size != 0);
    /* initialize parameters */
    pmemory->name = name;
    pmemory->ops = (mx_void_pt)ops;
    pmemory->addr = addr;
    pmemory->size = size;
    pmemory->end = (mx_void_pt)((mx_usize_t)addr + size);
    /* mount the specified memory algorithm to the chain */
    order_insert(pmemory);
    
    ops->init(pmemory, parm);
}

mx_void_pt mx_memory_alloc (mx_usize_t size)
{
    mx_void_pt ret = mx_null;
    if (mmbase != mx_null)
    {
        mx_memory_pt next;
        mx_memory_ops_pt ops;
        mx_dlist_foreach(mmbase, dl, {
            next = mx_memory_container(dl, dlist);
            ops = (mx_memory_ops_pt)next->ops;
            ret = ops->alloc(next, size);
            if (ret)
            {
                break;
            }
        });
    }
    return ret;
}

void mx_memory_free (mx_void_pt addr)
{
    if (mmbase != mx_null)
    {
        mx_memory_pt next;
        mx_memory_ops_pt ops;
        mx_dlist_foreach(mmbase, dl, {
            next = mx_memory_container(dl, dlist);
            if ((mx_usize_t)addr < (mx_usize_t)next->end)
            {
                ops = (mx_memory_ops_pt)next->ops;
                ops->free(next, addr);
            }
        });
    }
}
