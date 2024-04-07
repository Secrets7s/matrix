#ifndef __ATOM_H
#define __ATOM_H
#include "matrix.h"

/**
 * atom definition
 */
typedef struct
{
    mx_usize_t flag;     // the atomic flag
    mx_void_pt owner;   // the atom owner, a unique identifier, assigned when the lock is acquired
} mx_atom_t, *mx_atom_pt;

/**
 * function [ mx_atom_init ] implementation
 * @prototype: void mx_atom_init (mx_atom_pt patom);
 *      @param patom: the descriptor of atom
 *      @return: void
 * @desc: initialize the specified atom
 * @note: this function has default implement
 */
void mx_atom_init (mx_atom_pt patom);

/**
 * function [ mx_atom_lock ] implementation
 * @prototype: mx_bool_t mx_atom_lock (mx_atom_pt patom, mx_void_pt owner);
 *      @param patom: he descriptor of atom
 *      @param owner: the unique identifier of the host that acquires the lock, it is can be a number or address
 *      @return: whether the lock operation is successful
 * @desc: lock the specified atomic lock
 */
mx_bool_t mx_atom_lock (mx_atom_pt patom, mx_void_pt owner);

/**
 * function [ mx_atom_unlock ] implementation
 * @prototype: void mx_atom_unlock (mx_atom_pt patom, mx_void_pt owner);
 *      @param patom: he descriptor of atom
 *      @param owner: the unique identifier of the host that acquires the lock, it is can be a number or address
 * @desc: unlock the specified atomic lock
 */
void mx_atom_unlock (mx_atom_pt patom, mx_void_pt owner);

#endif
