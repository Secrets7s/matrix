#ifndef __SEMAPHORE_H
#define __SEMAPHORE_H
#include "matrix.h"
#include "atom.h"
#include "list.h"

typedef struct
{
    mx_size_t factor;
    mx_list_pt suspend;
    mx_list_pt selfsuspend;
    mx_atom_t atom;
} mx_semaphore_t, *mx_semaphore_pt;

void mx_semaphore_init (mx_semaphore_pt psem);
mx_bool_t mx_semaphore_wait (mx_semaphore_pt psem, mx_size_t factor, mx_size_t tick);
void mx_semaphore_waitforever (mx_semaphore_pt psem, mx_size_t factor);
void mx_semaphore_sign (mx_semaphore_pt psem, mx_size_t factor);

#endif
