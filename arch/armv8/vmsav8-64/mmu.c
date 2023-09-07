#include "mmu.h"
#include "assert.h"

#define ALIGN_4K 12
#define ALIGN_4K_MASK ((1 << ALIGN_4K) - 1)

mx_void_pt table_alloc_tg4k ()
{
    mx_uint64_t start_addr = 0x40040000;
    mx_uint64_t ret;
    static mx_size_t incr = 0;
    ret = start_addr + incr;
    incr += 0x1000;
    return (mx_void_pt)ret;
}

void mmu_table_construct_4k (mx_uint64_pt tbadr)
{
    /* entrys bit[0] of level0 always be 0, bss clear */
}

void mmu_map_4k (mx_uint64_pt table, mx_uint64_t va, mx_uint64_t pa, mx_usize_t multi)
{
    mx_uint64_pt entry;
    assert_true(((mx_uint64_t)table & (ALIGN_4K_MASK)) == 0);
    assert_true((va & (ALIGN_4K_MASK)) == 0);
    assert_true((pa & (ALIGN_4K_MASK)) == 0);

    /* level0 table descriptor entry assignment */
    mx_uint64_t l0_va_idx = GETMSKS(va, MMU_VA_4K_LEVEL0_MASK);
    entry = &table[l0_va_idx];
    if (GETMSKS(*entry, MMU_TABLE_ENTRY_AVALID_MASK) == 1)
    {
        /* get level1 entry address */
        entry = &((mx_uint64_pt)GETMSKS(*entry, MMU_NTADDR_TG4K_MASK))[GETMSKS(va, MMU_VA_4K_LEVEL1_MASK)];
    }
    else
    {
        mx_void_pt addr = table_alloc_tg4k();
        // TODO: need memory set to 0
        assert_true((addr != mx_null) && (((mx_uint64_t)addr & ALIGN_4K_MASK) == 0));
        *entry = MMU_TABLED_ENTRY_4K(1, 0, 0, 0, (mx_uint64_t)addr);
        mx_uint64_t l1_va_idx = GETMSKS(va, MMU_VA_4K_LEVEL1_MASK);
        entry = &((mx_uint64_pt)addr)[l1_va_idx];
    }
    /* level1 table descriptor entry assignment */
    if (GETMSKS(*entry, MMU_TABLE_ENTRY_AVALID_MASK) == 1)
    {
        entry = &((mx_uint64_pt)GETMSKS(*entry, MMU_NTADDR_TG4K_MASK))[GETMSKS(va, MMU_VA_4K_LEVEL2_MASK)];
    }
    else
    {
        mx_void_pt addr = table_alloc_tg4k();
        // TODO: need memory set to 0
        assert_true((addr != mx_null) && (((mx_uint64_t)addr & ALIGN_4K_MASK) == 0));
        *entry = MMU_TABLED_ENTRY_4K(1, 0, 0, 0, (mx_uint64_t)addr);
        mx_uint64_t l2_va_idx = GETMSKS(va, MMU_VA_4K_LEVEL2_MASK);
        entry = &((mx_uint64_pt)addr)[l2_va_idx];
    }
    /* level2 table descriptor entry assignment */
    if (GETMSKS(*entry, MMU_TABLE_ENTRY_AVALID_MASK) == 1)
    {
        entry = &((mx_uint64_pt)GETMSKS(*entry, MMU_NTADDR_TG4K_MASK))[GETMSKS(va, MMU_VA_4K_LEVEL3_MASK)];
    }
    else
    {
        mx_void_pt addr = table_alloc_tg4k();
        // TODO: need memory set to 0
        assert_true((addr != mx_null) && (((mx_uint64_t)addr & ALIGN_4K_MASK) == 0));
        *entry = MMU_TABLED_ENTRY_4K(1, 0, 0, 0, (mx_uint64_t)addr);
        mx_uint64_t l3_va_idx = GETMSKS(va, MMU_VA_4K_LEVEL3_MASK);
        entry = &((mx_uint64_pt)addr)[l3_va_idx];
    }
    /* level3 block entry assignment */
    for (mx_size_t i = 0; i < multi; i++, pa += (1 << ALIGN_4K))
    {
        entry[i] = MMU_BLOCK_ENTRY_4K_L3(0, 0, 0, 1, 2, 0, 0, 0, pa);
    }
}
