#include "thread.h"
#include "console.h"
#include "conductor.h"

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

/* the current active thread */
static mx_thread_pt activetd = mx_null;

static void thread_exit (mx_thread_pt thread)
{
    mx_int32_t exitcode;
    exitcode = thread->entry(thread->param);
    /* TODO: debug print */
    console("%s exited, code = %d\n", thread->name, exitcode);
    
    mx_conductor.chstat(thread, MX_THREAD_STATUS_DEAD);
    thread->status = MX_THREAD_STATUS_DEAD;

    activetd = mx_null;
    mx_thread_schedule();
}

void mx_thread_mount (mx_thread_pt thread, char* name, mx_uint8_t priority, mx_size_t tick,
                     mx_void_pt stack, mx_size_t size, mx_thread_entry_t entry, mx_void_pt param)
{
    /* initialize property */
    thread->name = name;
    thread->priority = priority;
    thread->size = size;
    thread->entry = entry;
    thread->param = param;
    thread->status = MX_THREAD_STATUS_INIT;
    mx_list_init(&thread->list);
    /* initialize the initial stack structure */
    thread->stack = mx_thread_stack_init(stack, size, entry, thread_exit, thread);
    /* initialize the timer of thread for time slice switching */
    mx_timer_mount(&thread->timer);
    mx_timer_control(&thread->timer, MX_TIMER_CONTROL_BEGCNT, (mx_void_pt)tick);

    mx_conductor.insert(thread);
}

void mx_thread_start (mx_thread_pt thread)
{
    mx_conductor.chstat(thread, MX_THREAD_STATUS_READY);
    thread->status = MX_THREAD_STATUS_READY;
    if (activetd != mx_null)
    {
        mx_thread_schedule();
    }
}

void mx_thread_sleep (mx_size_t ms)
{

}

void mx_thread_exit ()
{

}

void mx_thread_schedule ()
{
    mx_thread_pt targettd = mx_conductor.tdhigh(activetd);
    if (targettd != activetd)
    {
        mx_conductor.chstat(targettd, MX_THREAD_STATUS_RUNING);
        targettd->status = MX_THREAD_STATUS_RUNING;

        if (activetd == mx_null)
        {
            activetd = targettd;
            mx_uint8_t nouse[2048];
            mx_thread_switch((mx_void_pt)&nouse[2048], targettd->stack);
        }
        else
        {
            mx_thread_pt tmptd = activetd;
            activetd = targettd;
            mx_thread_switch(tmptd->stack, targettd->stack);
        }
    }
}

void mx_thread_concede ()
{
    mx_thread_schedule();
}
