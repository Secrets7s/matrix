#pragma once
#include "matrix.h"
#include "list.h"
#include "timer.h"

#define MX_DEFAULT_STACK_SIZE (1024 * 8)
#define MX_DEFAULT_PRIORITY (255 / 2)
#define MX_DEFAULT_TICK 200
#define MX_PRIORITY_MAX 0
#define MX_PRIORITY_MIN 255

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
    char* name;
    mx_uint8_t status;
    mx_list_t list;

    mx_void_pt param;           // parameter of thread
    mx_thread_entry_t entry;    // entry point of thread

    mx_void_pt stack;           // stack address
    mx_size_t size;             // the size of stack

    mx_uint8_t priority;
    mx_timer_t timer;
} mx_thread_t, *mx_thread_pt;

typedef void (*mx_thread_exit_t) (mx_thread_pt thread);

/**
 * function [ mx_thread_stack_init ] implementation
 * @prototype: mx_void_pt mx_thread_stack_init (mx_void_pt stack, mx_size_t size, mx_thread_entry_t entry, mx_thread_exit_t exit, mx_thread_pt thread);
 *      @param stack: the start address of stac
 *      @param size: the size of stack memory s
 *      @param entry: the entry point of thread
 *      @param exit: the exit handler of thread
 *      @param thread: the descriptor of thread
 *      @return: the top of stack
 * @desc: save the context of thread at the top of the stack, and return the top address of the stack
 */
extern mx_void_pt mx_thread_stack_init (mx_void_pt stack, mx_size_t size, mx_thread_entry_t entry, mx_thread_exit_t exit, mx_thread_pt thread);

/**
 * function [ mx_thread_switch ] implementation
 * @prototype: void mx_thread_switch (mx_void_pt from, mx_void_pt to);
 *      @param from: the stack of source thread
 *      @param to: the stack of target thread
 *      @return: void
 * @desc: thread switching in non-interrupt environment
 */
extern void mx_thread_switch (mx_void_pt from, mx_void_pt to);

/* TODO: thread switch in interrupt */

void mx_thread_mount (mx_thread_pt thread, char* name, mx_uint8_t priority, mx_size_t tick, mx_void_pt stack, mx_size_t size, mx_thread_entry_t entry, mx_void_pt param);
void mx_thread_start (mx_thread_pt thread);
void mx_thread_sleep (mx_thread_pt thread, mx_size_t ms);
void mx_thread_exit (mx_thread_pt thread);
void mx_thread_schedule ();
