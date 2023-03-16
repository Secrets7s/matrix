#include "memory.h"
#include "bit.h"

#define PLATFORM_WID sizeof(mx_void_pt)
#define ADDRESS_MASK (PLATFORM_WID - 1)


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
    /* PLATFORM_WID align */
    bsize += ADDRESS_MASK;
    bsize &= ~ADDRESS_MASK;
    
    memory.addr = addr;
    memory.size = size;

    mmblock.apointer = addr;
    mmblock.fpointer = mx_null;
}

static mx_memory_ops_t ops = {
    .init = mmblock_init,
};

static void dev_mmblock_init ()
{
    memory.data = &mmblock;

}
