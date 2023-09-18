#include "mmflat.h"
#include "assert.h"
#include "console.h"    // TODO: FOR DEBUG

#define ATTR_NOUSED 0
#define ATTR_USED 1

#define SIZE_OF_HEAD (sizeof(mx_mmflat_head_t))
#define SIZE_OF_MIN (SIZE_OF_HEAD + MX_CPU_BITWIDE_BYTE)

#define CPU_ALIGN(v) ((v + MX_CPU_BITWIDE_MASK) & ~MX_CPU_BITWIDE_MASK)

static mx_bool_t mmflat_isenough (mx_usize_t size)
{
    mx_bool_t ret = mx_true;
    if (size < SIZE_OF_MIN)
    {
        ret = mx_false;
    }
    return ret;
}

void mx_mmflat_init (mx_mmflat_pt pmmflat, mx_void_pt start, mx_usize_t size)
{
    assert_true(pmmflat != mx_null);
    assert_true(((mx_addr_t)start & MX_CPU_BITWIDE_MASK) == 0);
    assert_true(size >= SIZE_OF_MIN);

    pmmflat->start = start;
    pmmflat->size = size;
    pmmflat->fsize = size - SIZE_OF_HEAD;
    mx_carray_init(&pmmflat->carray);

    mx_mmflat_head_pt phead = (mx_mmflat_head_pt)start;
    phead->attr = ATTR_NOUSED;
    phead->size = pmmflat->fsize;
    mx_carray_node_init(&phead->cnode);
    mx_carray_append(&pmmflat->carray, &phead->cnode);
}

mx_void_pt mx_mmflat_alloc (mx_mmflat_pt pmmflat, mx_usize_t size)
{
    mx_void_pt ret = mx_null;
    mx_mmflat_head_pt match = mx_null;
    if (pmmflat != mx_null && size != 0 && size <= pmmflat->fsize)
    {
        mx_carray_foreach(&pmmflat->carray, node, {
            mx_mmflat_head_pt phead = container(node, mx_mmflat_head_t, cnode);
            if (phead->attr == ATTR_NOUSED && size <= phead->size)
            {
                if (match != mx_null)
                {
                    if (phead->size < match->size)
                    {
                        match = phead;
                    }
                }
                else
                {
                    match = phead;
                }
            }
        });

        if (match != mx_null)
        {
            size = CPU_ALIGN(size);
            /* whether create new head or not */
            if (match->size >= (SIZE_OF_MIN + size))
            {
                /* create new head */
                mx_mmflat_head_pt nhead = (mx_mmflat_head_pt)((mx_addr_t)&match[1] + size);
                nhead->attr = ATTR_NOUSED;
                nhead->size = match->size - (SIZE_OF_HEAD + size);
                mx_carray_node_init(&nhead->cnode);
                mx_carray_node_insert_after(&match->cnode, &nhead->cnode);
                /* modify the attribute of size */
                match->size = size;
                pmmflat->fsize -= SIZE_OF_HEAD;
            }

            match->attr = ATTR_USED;
            pmmflat->fsize -= match->size;
            ret = (mx_void_pt)((mx_addr_t)match + SIZE_OF_HEAD);
        }
    }
    return ret;
}

void mx_mmflat_free (mx_mmflat_pt pmmflat, mx_void_pt addr)
{
    mx_carray_foreach(&pmmflat->carray, node, {
        mx_mmflat_head_pt phead = container(node, mx_mmflat_head_t, cnode);
        /* find the node contains the specify `addr` */
        if ((mx_addr_t)addr >= (mx_addr_t)phead && (mx_addr_t)addr < ((mx_addr_t)phead + phead->size))
        {
            mx_bool_t notcombin = mx_true;
            mx_mmflat_head_pt adj_head; // adjoin head

            /* calculate the new `free size` expect SIZE_OF_HEAD */
            pmmflat->fsize += phead->size;

            /* check whether the attribute of the nodes on both sides of this node are `ATTR_NOUSED` */
            if (!mx_carray_node_isfirst(node) &&
                (adj_head = container(mx_carray_node_prev(node), mx_mmflat_head_t, cnode))->attr == ATTR_NOUSED)
            {
                /* combin with previous head */
                adj_head->size += SIZE_OF_HEAD + phead->size;
                mx_carray_remove(node);
                phead = adj_head;
                notcombin = mx_false;
                /* free the head */
                pmmflat->fsize += SIZE_OF_HEAD;
            }

            if (!mx_carray_node_islast(&phead->cnode) &&
                (adj_head = container(mx_carray_node_next(&phead->cnode), mx_mmflat_head_t, cnode))->attr == ATTR_NOUSED)
            {
                /* combin with next head */
                phead->size += SIZE_OF_HEAD + adj_head->size;
                mx_carray_remove(&adj_head->cnode);
                notcombin = mx_false;
                /* free the head */
                pmmflat->fsize += SIZE_OF_HEAD;
            }

            /* there is no `ATTR_NOUSED` node on both sides */
            if (notcombin)
            {
                phead->attr = ATTR_NOUSED;
            }

            break;
        }
    });
}
