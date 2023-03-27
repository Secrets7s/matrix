#include "memory.h"
#include "assert.h"

static mx_oarray_t block_base;
static mx_oarray_t flat_base;

void mx_memory_mount (mx_memory_pt pmemory, mx_memory_ops_pt ops,
                      mx_void_pt addr, mx_usize_t size, mx_void_pt parm)
{
    assert_true(pmemory != mx_null);
    assert_true(ops != mx_null);
    assert_true(addr != mx_null);
    assert_true(size != 0);

    /* initialize parameters */
    pmemory->type = MX_MEMORY_TYPE_UNDEFINE;
    pmemory->ops = (mx_void_pt)ops;
    pmemory->addr = addr;
    pmemory->size = size;
    pmemory->end = (mx_void_pt)((mx_usize_t)addr + size - 1);
    pmemory->gran = 0;
    /* call the initialization implementation of the algorithm */
    ops->init(pmemory, parm);
    assert_true(pmemory->type == MX_MEMORY_TYPE_BLOCK || pmemory->type == MX_MEMORY_TYPE_FLAT);
    assert_false(pmemory->type == MX_MEMORY_TYPE_BLOCK && pmemory->gran == 0);
    /* mount the specified memory algorithm to the chain */
    if (pmemory->type == MX_MEMORY_TYPE_BLOCK)
    {
        mx_oarray_add(&block_base, (mx_oarray_node_pt)pmemory);
    }
    else
    {
        mx_oarray_add(&flat_base, (mx_oarray_node_pt)pmemory);
    }
}

mx_void_pt mx_memory_alloc (mx_usize_t size)
{
    mx_void_pt ret = mx_null;
    mx_memory_pt last = (mx_memory_pt)mx_oarray_lastnode(&block_base);
    mx_memory_pt mem;
    if (block_base.count != 0 && size <= last->gran)
    {
        mx_oarray_foreach(&block_base, node, {
            mem = (mx_memory_pt)node;
            if (size <= mem->gran)
            {
                ret = ((mx_memory_ops_pt)mem->ops)->alloc(mem, size);
                if (ret != mx_null)
                {
                    break;
                }
            }
        });
    }
    if (ret == mx_null && mx_oarray_count(&flat_base) != 0)
    {
        mx_oarray_foreach(&flat_base, node, {
            mem = (mx_memory_pt)node;
            ret = ((mx_memory_ops_pt)mem->ops)->alloc(mem, size);
            if (ret != mx_null)
            {
                break;
            }
        });
    }
    return ret;
}

void mx_memory_free (mx_void_pt addr)
{
    mx_memory_pt mem;
    mx_oarray_foreach(&block_base, node, {
        mem = (mx_memory_pt)node;
        if (addr >= mem->addr && addr <= mem->end)
        {
            ((mx_memory_ops_pt)mem->ops)->free(mem, addr);
            return;
        }
    });
    mx_oarray_foreach(&flat_base, node, {
        mem = (mx_memory_pt)node;
        if (addr >= mem->addr && addr <= mem->end)
        {
            ((mx_memory_ops_pt)mem->ops)->free(mem, addr);
            break;
        }
    });
}

static void mx_memory_system_init ()
{
    mx_oarray_init(&block_base, MX_OARRAY_SORT_ASCE);
    mx_oarray_init(&flat_base, MX_OARRAY_SORT_NONE);
}
MX_BOARDINIT_EXPORT(mx_memory_system_init, 0);
