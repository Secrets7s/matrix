#ifndef __THREAD_H
#define __THREAD_H
#include "matrix.h"
#include "list.h"
#include "timer.h"
#include "general.h"

#define MX_DEFAULT_STACK_SIZE (1024 * 8)
#define MX_DEFAULT_PRIORITY (255 / 2)
#define MX_DEFAULT_TICK 200
#define MX_PRIORITY_MAX 0
#define MX_PRIORITY_MIN 255

#define mx_thread_container(addr, attribute) container(addr, mx_thread_t, attribute)

typedef enum
{
    MX_THREAD_STATUS_INIT = 0,
    MX_THREAD_STATUS_READY,
    MX_THREAD_STATUS_BLOCK,
    MX_THREAD_STATUS_RUNING,
    MX_THREAD_STATUS_DEAD
} mx_thread_status_t;

typedef mx_int32_t (*mx_thread_entry_t) (mx_void_pt param);

/**
 * the descriptor of thread definition
 */
typedef struct
{
    /* base information of thread */
    char* name;
    mx_uint8_t status;
    /* entry point of thread */
    mx_void_pt param;           // parameter of thread
    mx_thread_entry_t entry;    // entry point of thread
    /* context of thread */
    mx_void_pt stack;           // stack address
    mx_size_t size;             // the size of stack
    /* schedule correlation */
    mx_uint8_t priority;
    mx_timer_t timer;
    mx_list_t list;
} mx_thread_t, *mx_thread_pt;

typedef void (*mx_thread_boot_t) (mx_thread_pt thread);

void mx_thread_schedule (void);
void mx_thread_timer_check (mx_void_pt context);
void mx_thread_mount (mx_thread_pt thread, char* name, mx_uint8_t priority, mx_size_t tick, mx_void_pt stack, mx_size_t size, mx_thread_entry_t entry, mx_void_pt param);
void mx_thread_start (mx_thread_pt thread);
void mx_thread_sleep (mx_size_t ms);
void mx_thread_exit (void);
void mx_thread_concede (void);

#endif
