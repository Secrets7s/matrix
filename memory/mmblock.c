#include "memory.h"
#include "mmblock.h"
#include "assert.h"

static void mmblock_init (mx_memory_pt pmemory, mx_void_pt parm)
{
    mx_usize_t bsize = (mx_usize_t)parm;
    mx_mmblock_pt pmmblock = (mx_mmblock_pt)pmemory;

    assert_true(bsize != 0);
    
    /* PLATFORM_BIT_WIDTH align */
    bsize += PLATFORM_BIT_WIDTH_MASK;
    bsize &= ~PLATFORM_BIT_WIDTH_MASK;
    
    pmmblock->apointer = pmemory->addr;
    pmmblock->fpointer = mx_null;
}

static mx_void_pt mmblock_alloc (mx_memory_pt pmemory, mx_usize_t size)
{

}

static void mmblock_free (mx_memory_pt pmemory, mx_void_pt addr)
{

}

static mx_memory_ops_t ops = {
    .init = mmblock_init,
    .alloc = mmblock_alloc,
    .free = mmblock_free
};
