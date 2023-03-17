#include "memory.h"
#include "assert.h"

typedef struct
{
    mx_usize_t bszie;
    mx_void_pt apointer;
    mx_void_pt fpointer;
} mmblock_t;

static mx_memory_t memory;
static mmblock_t mmblock;

static void mmblock_init (mx_memory_pt pmemory, mx_void_pt addr, mx_usize_t size, mx_void_pt parm)
{
    mx_usize_t bsize = (mx_usize_t)parm;

    assert_true(pmemory != mx_null);
    assert_true(addr != mx_null);
    assert_true(size != 0);
    assert_true(bsize != 0);
    
    /* PLATFORM_BIT_WIDTH align */
    bsize += PLATFORM_BIT_WIDTH_MASK;
    bsize &= ~PLATFORM_BIT_WIDTH_MASK;
    
    memory.addr = addr;
    memory.size = size;

    mmblock.apointer = addr;
    mmblock.fpointer = mx_null;
}

static mx_memory_ops_t ops = {
    .init = mmblock_init,
};
