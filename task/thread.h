#ifndef __THREAD_H
#define __THREAD_H
#include "matrix.h"
#include "list.h"
#include "timer.h"
#include "general.h"

/* default definition */
#define MX_DEFAULT_STACK_SIZE (1024 * 8)    // default stack size of thread
#define MX_DEFAULT_PRIORITY (255 / 2)       // default priority of thread
#define MX_DEFAULT_TICK MX_TIMER_MS(20)     // default time slice (20ms)
#define MX_PRIORITY_MAX 0                   // the highest priority of thread
#define MX_PRIORITY_MIN 255                 // the lowest priority of thread

/* get the thread descritor by attribute */
#define mx_thread_container(addr, attribute) container(addr, mx_thread_t, attribute)
/* get the next thread */
#define mx_thread_next(thread) container(thread->list.next, mx_thread_t, list)
/* get the previous thread */
#define mx_thread_prev(thread) container(thread->list.prev, mx_thread_t, list)

/**
 * thread status definition
 */
typedef enum
{
    MX_THREAD_STATUS_INIT = 0,      // thread initialization status
    MX_THREAD_STATUS_READY,         // thread ready status
    MX_THREAD_STATUS_BLOCK,         // thread block status
    MX_THREAD_STATUS_RUNING,        // thread runing status
    MX_THREAD_STATUS_DEAD           // thread dead status
} mx_thread_status_t;

/**
 * the action of change status definition
 */
typedef enum
{
    MX_THREAD_ACTION_CONCEDE = 0,   // thread concede action
    MX_THREAD_ACTION_SLEEP,         // thread sleep action
    MX_THREAD_ACTION_TIMEOUT,       // thread timeout action
    MX_THREAD_ACTION_SCHEDULE,      // do schedule action
    MX_THREAD_ACTION_NORMALEXIT,    // thread normal exit action
    MX_THREAD_ACTION_INIT,          // thread initial action
    MX_THREAD_ACTION_START,         // thread start action
} mx_thread_action_t;

/**
 * thread entry point function definition
 * @param param: the argument of thread
 * @return: void
 */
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
    mx_uint8_t priority;        // schedule priority
    mx_timer_t timer;           // thread timer
    mx_list_t list;             // linked list
} mx_thread_t, *mx_thread_pt;

/**
 * boot the specified thread
 * @param thread: the descriptor of thread
 * @return: void
 */
typedef void (*mx_thread_boot_t) (mx_thread_pt thread);

/* do task schedule, it's invoked out of interrupt */
void mx_thread_schedule (void);
/* check whether do schedule in system timer interrupt */
void mx_thread_timer_check (mx_void_pt context);
/* mount a thread to the thread queue */
void mx_thread_mount (mx_thread_pt thread, char* name, mx_uint8_t priority, mx_size_t tick, mx_void_pt stack, mx_size_t size, mx_thread_entry_t entry, mx_void_pt param);
/* start up a specified thread, this thread will run immediately if it priority higher than active thread */
void mx_thread_start (mx_thread_pt thread);
void mx_thread_sleep (mx_size_t ms);
void mx_thread_exit (void);
/* voluntarily give up the right to use the cpu, and it will find a higher priority thread or same priority than active thread to run */
void mx_thread_concede (void);

#endif
