#ifndef __ATOM_H
#define __ATOM_H
#include "matrix.h"

typedef struct
{
    mx_size_t flag;
    mx_void_pt owner;
} mx_atom_t, *mx_atom_pt;

void mx_atom_init (mx_atom_pt patom);

/**
 * lock the specified atomic lock
 * @param patom: atomic lock
 * @return: whether the lock operation is successful
 */
mx_bool_t mx_atom_lock (mx_atom_pt patom, mx_void_pt owner);

void mx_atom_unlock (mx_atom_pt patom, mx_void_pt owner);

#endif
