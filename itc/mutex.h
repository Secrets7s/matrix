#ifndef __MUTEX_H
#define __MUTEX_H
#include "matrix.h"
#include "thread.h"
#include "atom.h"
#include "list.h"

typedef struct
{
    mx_list_pt suspend;
    mx_atom_t atom;
} mx_mutex_t, *mx_mutex_pt;

void mx_mutex_init (mx_mutex_pt pmutex);
void mx_mutex_enter (mx_mutex_pt pmutex);
void mx_mutex_leave (mx_mutex_pt pmutex);

#endif
