#pragma once
#include "matrix.h"
#include "thread.h"
#include "list.h"

typedef void (*mx_conductor_add_t) (mx_thread_pt thread);
typedef void (*mx_conductor_del_t) (mx_thread_pt thread);
typedef void (*mx_conductor_chm_t) (mx_thread_pt thread, mx_thread_status_t status);
typedef mx_thread_pt (*mx_conductor_grt_t) (void);

typedef struct
{
    mx_conductor_add_t add; // add thread
    mx_conductor_del_t del; // delete thread
    mx_conductor_chm_t chm; // change the thread status
    mx_conductor_grt_t grt; // get ready thread
} mx_conductor_t, *mx_conductor_pt;

extern mx_conductor_t mx_conductor;
