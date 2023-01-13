#ifndef __CONDUCTOR_H
#define __CONDUCTOR_H
#include "matrix.h"
#include "thread.h"
#include "list.h"

typedef void (*mx_conductor_insert_t) (mx_thread_pt thread);
typedef void (*mx_conductor_remove_t) (mx_thread_pt thread);
typedef void (*mx_conductor_chstat_t) (mx_thread_pt thread, mx_thread_status_t status);
typedef mx_thread_pt (*mx_conductor_tdhigh_t) (mx_thread_pt activetd);

typedef struct
{
    mx_conductor_insert_t insert; // insert thread
    mx_conductor_remove_t remove; // remove thread
    mx_conductor_chstat_t chstat; // change the thread status
    mx_conductor_tdhigh_t tdhigh; // highest ready thread
} mx_conductor_t, *mx_conductor_pt;

extern mx_conductor_t mx_conductor;

#endif
