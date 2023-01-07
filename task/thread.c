#include "thread.h"
#include "console.h"
#include "conductor.h"

/* the current active thread */
static mx_thread_pt activetd = mx_null;

static void thread_exit (mx_thread_pt thread)
{
    mx_int32_t exitcode;
    exitcode = thread->entry(thread->param);
    /* TODO: debug print */
    console("%s exited, code = %d\n", thread->name, exitcode);
    
    mx_conductor.chm(thread, MX_THREAD_STATUS_DEAD);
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

    mx_conductor.add(thread);
}

void mx_thread_start (mx_thread_pt thread)
{
    mx_conductor.chm(thread, MX_THREAD_STATUS_READY);
    thread->status = MX_THREAD_STATUS_READY;
    if (activetd != mx_null)
    {
        mx_thread_schedule();
    }
}

void mx_thread_sleep (mx_thread_pt thread, mx_size_t ms)
{

}

void mx_thread_exit (mx_thread_pt thread)
{

}

void mx_thread_schedule ()
{
    mx_thread_pt tmp;
    mx_thread_pt targettd = mx_conductor.grt();
    if (targettd != activetd)
    {
        if (activetd == mx_null)
        {
            activetd = targettd;
            mx_uint8_t nouse[2048];
            mx_thread_switch((mx_void_pt)&nouse[2048 - 16], targettd->stack);
        }
        else
        {
            tmp = activetd;
            activetd = targettd;
            mx_thread_switch(tmp->stack, targettd->stack);
        }
    }
}
