#include "memory.h"
#include "assert.h"

/* base memory pointer */
volatile static mx_memory_pt membase = mx_null;

/**
 * mount a head memory region to the heap memory chain
 * @param pmemory: the memory descriptor
 * @param name: the name of head memory region
 * @param start: the start address of heap memory region
 * @param size: the size of head memory region
 * @return: void
 */
void mx_memory_mount (mx_memory_pt pmemory, mx_string_pt name, mx_void_pt start, mx_usize_t size)
{
    assert_true(pmemory != mx_null);
    assert_true(name != mx_null);
    assert_true(start != mx_null);
    assert_true(size != 0);

    /* initialize parameters */
    pmemory->name = name;
    pmemory->start = start;
    pmemory->size = size;
    pmemory->end = (mx_void_pt)((mx_usize_t)start + size);
    /* initialize double-list */
    if (membase == mx_null)
    {
        mx_dlist_init(&pmemory->dlist);
        membase = pmemory;
    }
    else
    {
        mx_dlist_insert_before(&membase->dlist, &pmemory->dlist);
    }
    /* initialize mmflat */
    mx_mmflat_init(&pmemory->mmflat, start, size);
}

/**
 * allocate a memory from the chain of head memory
 * @param size: the size of memory
 * @return: the start address of allocated memory, otherwise return mx_null
 */
mx_void_pt mx_memory_alloc (mx_usize_t size)
{
    assert_true(size != 0);

    mx_void_pt ret = mx_null;
    mx_dlist_foreach(&membase->dlist, dl, {
        mx_memory_pt pmemory = mx_memory_container(dl, dlist);
        ret = mx_mmflat_alloc(&pmemory->mmflat, size);
        if (ret != mx_null)
        {
            break;
        }
    });
    return ret;
}

/**
 * free a memory
 * @param addr: the address of memory
 * @return: void
 */
void mx_memory_free (mx_void_pt addr)
{
    mx_dlist_foreach(&membase->dlist, dl, {
        mx_memory_pt pmemory = mx_memory_container(dl, dlist);
        if ((mx_usize_t)addr >= (mx_usize_t)pmemory->start && (mx_usize_t)addr < (mx_usize_t)pmemory->end)
        {
            mx_mmflat_free(&pmemory->mmflat, addr);
            break;
        }
    });
}
