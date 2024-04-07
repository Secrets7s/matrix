#include "atom.h"

/**
 * initialize the specified atom
 * @param patom: he descriptor of atom
 * @return: void
 */
mx_weak void mx_atom_init (mx_atom_pt patom)
{
    patom->flag = 0;
    patom->owner = 0;
}
