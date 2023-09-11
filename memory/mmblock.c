#include "mmblock.h"
#include "assert.h"
#include "mstring.h"
#include "bit.h"

mx_inline static void mmblock_mark (mx_mmblock_pt pmmblock, mx_void_pt addr)
{
    mx_usize_t bitno = (addr - pmmblock->allocaddr) / pmmblock->bsize;
    mx_usize_t bitgr = bitno >> MX_BYTEWIDE_NUM;
    SETBIT(((mx_uint8_pt)pmmblock->addr)[bitgr], bitno & MX_BYTEWIDE_MASK);
}

mx_inline static void mmblock_unmark (mx_mmblock_pt pmmblock, mx_void_pt addr)
{
    mx_usize_t bitno = (addr - pmmblock->allocaddr) / pmmblock->bsize;
    mx_usize_t bitgr = bitno >> MX_BYTEWIDE_NUM;
    CLSBIT(((mx_uint8_pt)pmmblock->addr)[bitgr], bitno & MX_BYTEWIDE_MASK);
}

mx_inline static mx_bool_t mmblock_isuse (mx_mmblock_pt pmmblock, mx_void_pt addr)
{
    mx_usize_t bitno = (addr - pmmblock->allocaddr) / pmmblock->bsize;
    mx_usize_t bitgr = bitno >> MX_BYTEWIDE_NUM;
    GETBIT(((mx_uint8_pt)pmmblock->addr)[bitgr], bitno & MX_BYTEWIDE_MASK);
}

void mx_mmblock_init (mx_mmblock_pt pmmblock, mx_void_pt addr, mx_usize_t size, mx_usize_t bsize)
{
    assert_true(pmmblock != mx_null);
    assert_true(addr != mx_null);
    assert_true(bsize != 0);
    assert_true(size > bsize);
    
    /* cpu bit wide align */
    bsize += MX_CPU_BITWIDE_MASK;
    bsize &= ~MX_CPU_BITWIDE_MASK;

    /* calculate reserved area size */
    mx_uint8_t rasize = size / bsize;
    rasize = (rasize + MX_BYTEWIDE_MASK) >> MX_BYTEWIDE_NUM;
    rasize += MX_CPU_BITWIDE_MASK;
    rasize &= ~MX_CPU_BITWIDE_MASK;

    /* initialize properties */
    pmmblock->addr = addr;
    pmmblock->size = size;
    pmmblock->end = addr + size;
    pmmblock->bsize = bsize;
    pmmblock->allocaddr = pmmblock->addr + rasize;
    pmmblock->apointer = pmmblock->allocaddr;
    pmmblock->fpointer = mx_null;
    mx_memset((mx_uint8_pt)pmmblock->addr, 0, rasize);
}

mx_void_pt mx_mmblock_alloc (mx_mmblock_pt pmmblock)
{
    mx_void_pt ret = mx_null;
    if (pmmblock->fpointer != mx_null)
    {
        /* use fpointer's block if fpointer not null */
        ret = pmmblock->fpointer;
        mmblock_mark(pmmblock, ret);
        pmmblock->fpointer = (mx_void_pt)*((mx_addr_pt)pmmblock->fpointer);
    }
    else
    {
        /* use apointer's block if apointer not out of range */
        if ((pmmblock->apointer + pmmblock->bsize) <= pmmblock->end)
        {
            ret = pmmblock->apointer;
            mmblock_mark(pmmblock, ret);
            pmmblock->apointer += pmmblock->bsize;
        }
    }
    return ret;
}

void mx_mmblock_free (mx_mmblock_pt pmmblock, mx_void_pt addr)
{
    if (addr >= pmmblock->allocaddr && addr <= pmmblock->end)
    {
        /* block align */
        addr = (mx_void_pt)(((((mx_usize_t)addr - (mx_usize_t)pmmblock->allocaddr) / pmmblock->bsize) * pmmblock->bsize) + pmmblock->allocaddr);
        mmblock_unmark(pmmblock, addr);
        *((mx_addr_pt)addr) = (mx_addr_t)pmmblock->fpointer;
        pmmblock->fpointer = addr;
    }
}

void mx_mmblock_freeall (mx_mmblock_pt pmmblock)
{
    mx_memset(pmmblock->addr, 0, pmmblock->allocaddr - pmmblock->addr);
    pmmblock->apointer = pmmblock->allocaddr;
    pmmblock->fpointer = mx_null;
}
