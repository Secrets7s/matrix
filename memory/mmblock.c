#include "memory.h"
#include "mmblock.h"
#include "assert.h"
#include "mstring.h"
#include "bit.h"

mx_inline static void mmblock_mark (mx_memory_pt pmemory, mx_void_pt addr)
{
    mx_mmblock_pt pmmblock = (mx_mmblock_pt)pmemory;
    mx_usize_t bitno = (addr - pmmblock->allocaddr) / pmemory->gran;
    mx_usize_t bitgr = bitno >> BYTE_WIDTH_NUM;
    SETBIT(((mx_uint8_pt)pmemory->addr)[bitgr], bitno & BYTE_WIDTH_MASK);
}

mx_inline static void mmblock_unmark (mx_memory_pt pmemory, mx_void_pt addr)
{
    mx_mmblock_pt pmmblock = (mx_mmblock_pt)pmemory;
    mx_usize_t bitno = (addr - pmmblock->allocaddr) / pmemory->gran;
    mx_usize_t bitgr = bitno >> BYTE_WIDTH_NUM;
    CLSBIT(((mx_uint8_pt)pmemory->addr)[bitgr], bitno & BYTE_WIDTH_MASK);
}

static void mmblock_init (mx_memory_pt pmemory, mx_void_pt parm)
{
    mx_usize_t bsize = (mx_usize_t)parm;
    mx_mmblock_pt pmmblock = (mx_mmblock_pt)pmemory;

    assert_true(bsize != 0);
    
    /* PLATFORM_BIT_WIDTH align */
    bsize += PLATFORM_BIT_WIDTH_MASK;
    bsize &= ~PLATFORM_BIT_WIDTH_MASK;

    /* calculate reserved area size */
    mx_uint8_t rasize = pmemory->size / bsize;
    rasize = rasize / 8;
    rasize += PLATFORM_BIT_WIDTH_MASK;
    rasize &= ~PLATFORM_BIT_WIDTH_MASK;

    /* initialize properties */
    pmemory->gran = bsize;
    pmmblock->apointer = pmemory->addr + rasize;
    pmmblock->allocaddr = pmmblock->apointer;
    pmmblock->fpointer = mx_null;
    mx_memset((mx_uint8_pt)pmemory->addr, 0, rasize);
}

static mx_void_pt mmblock_alloc (mx_memory_pt pmemory, mx_usize_t size)
{
    mx_void_pt ret = mx_null;
    mx_mmblock_pt pmmblock = (mx_mmblock_pt)pmemory;

    if (size <= pmemory->gran)
    {
        if (pmmblock->fpointer != mx_null)
        {
            ret = pmmblock->fpointer;
            mmblock_mark(pmemory, ret);
            pmmblock->fpointer = (mx_void_pt)*((mx_addr_pt)pmmblock->fpointer);
        }
        else
        {
            
        }
    }
    return ret;
}

static void mmblock_free (mx_memory_pt pmemory, mx_void_pt addr)
{

}

static mx_memory_ops_t ops = {
    .init = mmblock_init,
    .alloc = mmblock_alloc,
    .free = mmblock_free
};
