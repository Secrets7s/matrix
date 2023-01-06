#include "thread.h"

extern mx_void_pt mx_thread_stack_init (mx_void_pt stack, mx_size_t size, mx_thread_entry_t entry, mx_thread_exit_t exit, mx_void_pt param);
/* thread cut-out implementation */
extern void mx_thread_cutout (mx_thread_t pthread);
/* thread cut-in implementation */
extern void mx_thread_cutin (mx_thread_t pthread);

static void thread_exit (mx_void_pt param)
{

}

void mx_thread_init (mx_thread_pt thread, char* name, mx_uint8_t priority, mx_size_t tick,
                     mx_void_pt stack, mx_size_t size, mx_thread_entry_t entry, mx_void_pt param)
{
    thread->name = name;
    thread->priority = priority;
    thread->stack = stack;
    thread->size = size;
    thread->entry = entry;
    thread->param = param;

    thread->sp = mx_thread_stack_init(stack, size, entry, thread_exit, param);

    mx_timer_mount(&thread->timer);
    mx_timer_control(&thread->timer, MX_TIMER_CONTROL_BEGCNT, (mx_void_pt)tick);
}
