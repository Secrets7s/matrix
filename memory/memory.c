#include "memory.h"

void mx_memory_init (mx_memory_pt pmemory, mx_void_pt addr, mx_usize_t size, mx_void_pt parm)
{
    mx_memory_ops_pt ops = (mx_memory_ops_pt)pmemory->ops;
    ops->init(pmemory, addr, size, parm);
}

mx_void_pt mx_memory_alloc (mx_memory_pt pmemory, mx_usize_t size)
{
    mx_memory_ops_pt ops = (mx_memory_ops_pt)pmemory->ops;
    return ops->alloc(pmemory, size);
}

void mx_memory_free (mx_memory_pt pmemory, mx_void_pt addr)
{
    mx_memory_ops_pt ops = (mx_memory_ops_pt)pmemory->ops;
    ops->free(pmemory, addr);
}
