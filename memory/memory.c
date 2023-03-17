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
            if (pmemory->end < next->addr)
            {
                assert_true(mx_memory_prev(next)->end < pmemory->addr);
                mx_dlist_insert_before(dl, &pmemory->dlist);
                break;
            }
        });
        if (pmemory->dlist.next == mx_null)
        {
            assert_true(mx_memory_container(mmbase->prev, dlist)->end < pmemory->addr);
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

    pmemory->name = name;
    pmemory->ops = ops;
    pmemory->addr = addr;
    pmemory->size = size;
    pmemory->end = (mx_void_pt)((mx_usize_t)addr + size);

    order_insert(pmemory);
    
    mx_memory_ops_pt ops = (mx_memory_ops_pt)pmemory->ops;
    ops->mount(pmemory, parm);
}

mx_void_pt mx_memory_alloc (mx_memory_pt pmemory, mx_usize_t size)
{
    /* 这里需要优先分配算法，能不能不需要 pmemory 参数 */
    mx_memory_ops_pt ops = (mx_memory_ops_pt)pmemory->ops;
    return ops->alloc(pmemory, size);
}

void mx_memory_free (mx_memory_pt pmemory, mx_void_pt addr)
{
    mx_memory_ops_pt ops = (mx_memory_ops_pt)pmemory->ops;
    ops->free(pmemory, addr);
}
