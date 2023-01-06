#pragma once
#include "matrix.h"
#include "list.h"
#include "timer.h"

typedef mx_int32_t (*mx_thread_entry_t) (mx_void_pt param);
typedef void (*mx_thread_exit_t) (mx_void_pt param);

typedef enum
{
    MX_THREAD_STATUS_INIT = 0,
    MX_THREAD_STATUS_READY,
    MX_THREAD_STATUS_BLOCK,
    MX_THREAD_STATUS_RUNING,
    MX_THREAD_STATUS_DEAD
} mx_thread_status_t;

typedef struct
{
    char* name;
    mx_uint32_t status;
    mx_list_t list;

    mx_void_pt sp;              // stack pointer

    mx_void_pt param;           // parameter of thread
    mx_thread_entry_t entry;    // entry point of thread

    mx_void_pt stack;           // stack address
    mx_size_t size;             // the size of stack

    mx_uint8_t priority;
    mx_timer_t timer;
} mx_thread_t, *mx_thread_pt;
