/* memory operations */
#ifndef __MMO_H
#define __MMO_H
#include "stdtype.h"

/* set the memeory region with `mx_uint8_t` data */
void mmo_set8 (mx_uint8_t data, mx_uint8_pt paddr, mx_usize_t len);
/* set the memeory region with `mx_uint16_t` data */
void mmo_set16 (mx_uint16_t data, mx_uint16_pt paddr, mx_usize_t len);
/* copy a memory region to another */
void mmo_copy (mx_uint8_pt dst, mx_uint8_pt src, mx_usize_t size);

#endif
