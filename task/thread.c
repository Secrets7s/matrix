#include "thread.h"
#include "conductor.h"
#include "interrupt.h"

/**
 * function [ mx_thread_stack_init ] implementation
 * @prototype: mx_void_pt mx_thread_stack_init (mx_void_pt stack, mx_usize_t size, mx_thread_entry_t entry, mx_thread_boot_t boot, mx_thread_pt thread);
 *      @param stack: the start address of stac
 *      @param size: the size of stack memory s
 *      @param entry: the entry point of thread
 *      @param boot: the boot handler of thread
 *      @param thread: the descriptor of thread
 *      @return: the bottom of stack
 * @desc: save the context of thread at the bottom of the stack, and return the bottom address of the stack
 */
extern mx_void_pt mx_thread_stack_init (mx_void_pt stack, mx_usize_t size, mx_thread_entry_t entry, mx_thread_boot_t boot, mx_thread_pt thread);

/**
 * function [ mx_thread_switch ] implementation
 * @prototype: void mx_thread_switch (mx_void_pt from, mx_void_pt to);
 *      @param from: the stack of source thread
 *      @param to: the stack of target thread
 *      @return: void
 * @desc: thread switching in non-interrupt environment
 */
extern void mx_thread_switch (mx_void_pt from, mx_void_pt to);

/**
 * function [ mx_thread_switch_interrupt ] implementation
 * @prototype: void mx_thread_switch_interrupt (mx_void_pt fromcontext, mx_void_pt from, mx_void_pt to);
 *      @param fromcontext: the context of from thread
 *      @param from: the stack of source thread
 *      @param to: the stack of target thread
 * @desc: thread switch in interrupt environment
 * @note: the interrupt in matrix-os can't be nesting
 */
extern void mx_thread_switch_interrupt (mx_void_pt fromcontext, mx_void_pt from, mx_void_pt to);

/* schedule in timer interrupt flag */
static mx_bool_t timerschedule = mx_false;

/**
 * do task schedule, it's invoked out of interrupt
 * @param: void
 * @note: subsequent code that calls this function is reachable
 * @return: void, when "mx_thread_switch" returned, it's be another thread
 */
void mx_thread_schedule ()
{
    mx_bool_t enintr = mx_interrupt_disable();
    /* get active thread */
    mx_thread_pt activetd = mx_conductor_active();
    /* get the highst priority thread */
    mx_thread_pt targettd = mx_conductor_highest();
    /* check whether the target thread is active thread */
    if (targettd != mx_null && targettd != activetd)
    {
        /* if the highest priority group has more than 1 thread, than need do time-slice switch */
        if (mx_conductor_hascrew(targettd))
        {
            /* the time status is pause means that the target thread is doing time-slice when be breaked */
            if (mx_timer_ispause(&targettd->timer))
            {
                mx_timer_start(&targettd->timer);
            }
            else
            {
                mx_timer_restart(&targettd->timer);
            }
        }

        /* change the status of target thread to running */
        mx_conductor_chstat(targettd, MX_THREAD_STATUS_RUNING);

        /* change the active thread to target thread */
        mx_conductor_chactive(targettd);

        /* two cases the activetd is null
           1. the system startup first time and don't do schedule in the 'mxboot' function
           2. the active thread dead and do schedule in 'thread_boot' function */
        if (activetd == mx_null)
        {
            /* FIXME: here need a better way to handle it */
            mx_uint8_t nouse[2048];
            mx_interrupt_enable(enintr);    /* ISSUE: if interrupt cause thread switch during `mx_thread_switch` , and the target thread is still current ?? */
            mx_thread_switch((mx_void_pt)&nouse[2048], targettd->stack);
            /* ATTENTION here is the reachable code after thread back */
        }
        else
        {
            /* if the status of active thread is runing, means that no special operations. e.g. sleep */
            if (activetd->status == MX_THREAD_STATUS_RUNING)
            {
                mx_conductor_chstat(activetd, MX_THREAD_STATUS_READY);
                /* if the timer status of active thread is enable, means it's do time slice cycle,
                   thus need pause the time of active thread */
                if (mx_timer_isenable(&activetd->timer))
                {
                    mx_timer_pause(&activetd->timer);
                }
            }
            /* do switch */
            mx_interrupt_enable(enintr);    /* ISSUE: if interrupt cause thread switch during `mx_thread_switch` , and the target thread is still current ?? */
            mx_thread_switch(activetd->stack, targettd->stack);
            /* ATTENTION here is the reachable code after thread back */
        }
    }
    else
    {
        mx_interrupt_enable(enintr);
    }
}

/**
 * do task schedule in interrupt, it's invoked by interrupt
 * @return: void, this function never be return, thread switch in "mx_thread_switch_interrupt"
 */
void mx_thread_schedule_interrupt ()
{
    /* get the context of interrupted thread */
    mx_void_pt context = mx_interrupt_getcontext();
    /* must call the function `mx_interrupt_enter` in interrupt handler ensure that
       the context of interrupted thread be saved a temp */
    if (context != mx_null)
    {
        /* get active thread */
        mx_thread_pt activetd = mx_conductor_active();
        /* get the highst priority thread */
        mx_thread_pt targettd = mx_conductor_highest();
        /* check whether the target thread is active thread */
        if (targettd != mx_null && targettd != activetd)
        {
            if (mx_conductor_hascrew(targettd))
            {
                if (mx_timer_ispause(&targettd->timer))
                {
                    mx_timer_start(&targettd->timer);
                }
                else
                {
                    mx_timer_restart(&targettd->timer);
                }
            }

            /* change the status of target thread to running */
            mx_conductor_chstat(targettd, MX_THREAD_STATUS_RUNING);

            /* change the active thread to target thread */
            mx_conductor_chactive(targettd);
            
            /* two cases the activetd is null
            1. the system startup first time and don't do schedule in the 'mxboot' function
            2. the active thread dead and do schedule in 'thread_boot' function */
            if (activetd == mx_null)
            {
                /* FIXME: here need a better way to handle it */
                mx_uint8_t nouse[2048];
                mx_thread_switch_interrupt(context, (mx_void_pt)&nouse[2048], targettd->stack);
            }
            else
            {
                /* if the status of active thread is runing, means that no special operations. e.g. sleep */
                if (activetd->status == MX_THREAD_STATUS_RUNING)
                {
                    mx_conductor_chstat(activetd, MX_THREAD_STATUS_READY);
                    /* if the timer status of active thread is enable, means it's do time slice cycle,
                    thus need pause the time of active thread */
                    if (mx_timer_isenable(&activetd->timer))
                    {
                        mx_timer_pause(&activetd->timer);
                    }
                }
                /* do switch */
                mx_thread_switch_interrupt(context, activetd->stack, targettd->stack);
            }
        }
    }
}

/**
 * boot the thread when the thread first execute, this function the real thread entry
 * and do the remedial work after thread exited
 * @note: this function should place in the context of thread (break-point), and set
 *        the "call environment" to pass thread descriptor to it, ensure it be invoke
 *        the first time the thread run.
 * @param: the thread descriptor
 * @return: void, this function never be return, thread switch in "mx_thread_schedule"
 */
static void thread_boot (mx_thread_pt thread)
{
    mx_int32_t exitcode;

    /* go to the entry-point of thread */
    exitcode = thread->entry(thread->param);

    mx_interrupt_disable_row();
    /* un-mount the timer of thread */
    mx_timer_umount(&thread->timer);
    
    /* change the status of dead thread to MX_THREAD_STATUS_DEAD */
    mx_conductor_chstat(thread, MX_THREAD_STATUS_DEAD);

    /* set the active thread to null */
    mx_conductor_chactive(mx_null);
    mx_interrupt_enable_row();

    /* do schedule the switch to another thread */
    mx_thread_schedule();
}

/**
 * check whether do schedule in system timer interrupt
 * @return: void
 * @note: called in system timer interrupt, this function never be return, so call it after
 *        ack timer interrupt (such as GIC | Peripheral etc.) or other necessary things
 */
void mx_thread_timer_check ()
{
    if (timerschedule)
    {
        timerschedule = mx_false;
        mx_thread_schedule_interrupt();
    }
}

/* the timer handler of thread */
static void thread_timer_handler (mx_timer_pt timer)
{
    mx_thread_pt thread = mx_thread_container(timer, timer);
    switch (thread->status)
    {
        /* case for time slice retation between the same priorities */
    case MX_THREAD_STATUS_RUNING:
        timerschedule = mx_true;    // set flag, mark that need do schedule in interrupt
        mx_timer_reset(timer);
        break;
        /* case for thread sleep */
    case MX_THREAD_STATUS_BLOCK:
        mx_conductor_chstat(thread, MX_THREAD_STATUS_READY);
        mx_timer_init(timer, thread->count);
        timerschedule = mx_true;    // set flag, mark that need do schedule in interrupt
        break;
    }
}

/**
 * mount a thread to the thread queue
 * @note: the thread status will be set with "MX_THREAD_STATUS_INIT"
 * @param thread: the thread descriptor
 * @param name: the thread name
 * @param priority: the thread priority, the smaller the value, the lower the priority
 * @param tick: time slice, switching time between threads of the same priority
 * @param stack: the stack start address of thread
 * @param size: the stack space size
 * @param entry: the entry point of thread
 * @param param: the parameter of thread
 * @return: void
 */
void mx_thread_mount (mx_thread_pt thread, char* name, mx_uint8_t priority, mx_usize_t tick,
                      mx_void_pt stack, mx_usize_t size, mx_thread_entry_t entry, mx_void_pt param)
{
    /* initialize property */
    thread->name = name;
    thread->priority = priority;
    thread->size = size;
    thread->entry = entry;
    thread->param = param;
    thread->count = tick;
    mx_dlist_init(&thread->list);
    /* initialize the initial stack structure */
    thread->stack = mx_thread_stack_init(stack, size, entry, thread_boot, thread);
    /* initialize the timer of thread for time slice switching */
    mx_timer_mount(&thread->timer);
    mx_timer_control(&thread->timer, MX_TIMER_CONTROL_BEGCNT, (mx_void_pt)tick);
    mx_timer_control(&thread->timer, MX_TIMER_CONTROL_CALLBACK, (mx_void_pt)thread_timer_handler);
    /* change the status of thread to init */
    mx_conductor_chstat(thread, MX_THREAD_STATUS_INIT);

    mx_bool_t enintr = mx_interrupt_disable();
    /* insert the thread by conductor */
    mx_conductor_add(thread);
    mx_interrupt_enable(enintr);
}

/**
 * start up a specified thread, this thread will run immediately if it priority higher than active thread
 * @param thread: the thread descriptor
 * @return: void, it will not return if there are threads running, or just mark the specified thread 
 *                status is "MX_THREAD_STATUS_READY"
 */
void mx_thread_start (mx_thread_pt thread)
{
    mx_bool_t enintr = mx_interrupt_disable();
    /* change the status of specified thread to ready */
    mx_conductor_chstat(thread, MX_THREAD_STATUS_READY);
    mx_interrupt_enable(enintr);

    /* we can't do schedule before initialization phase (until mx_boot function execution is completed) */
    if (mx_conductor_active() != mx_null)
    {
        mx_thread_schedule();
    }
}

/**
 * make current thread to sleep
 * @param ms: millisecond for sleep
 * @return: void
 */
void mx_thread_sleep (mx_usize_t ms)
{
    if (ms != 0)
    {
        /* get active thread */
        mx_thread_pt activetd = mx_conductor_active();

        /* disable the interrupt to avoid time slice cycle or higher thread come */
        mx_bool_t enintr = mx_interrupt_disable();
        /* launch the timer of block to periodically wake-up self */
        mx_timer_launch(&activetd->timer, MX_TIMER_MS(ms));
        /* change this status of active thread to ready */
        mx_conductor_chstat(activetd, MX_THREAD_STATUS_BLOCK);
        mx_interrupt_enable(enintr);

        /* do schedule */
        mx_thread_schedule();
    }
}

/**
 * make the specified thread to BLOCK, which status is RUNING or READY
 * @param pthread: the thread descriptor
 * @param tls: target list which you want to insert after suspend, it can be null
 * @param tick: delay tick that the thread in BLOCK status
 * @note: this function can be called in interrupt
 * @return: void
 */
void mx_thread_suspend (mx_thread_pt pthread, mx_dlist_pt tls, mx_usize_t tick)
{
    mx_bool_t enintr = mx_interrupt_disable();
    mx_uint8_t status = pthread->status;

    if (status == MX_THREAD_STATUS_RUNING || status == MX_THREAD_STATUS_READY)
    {
        /* change this status of active thread to ready */
        mx_conductor_chstat(pthread, MX_THREAD_STATUS_BLOCK);
        if (tick != 0)
        {
            /* launch the timer of block to periodically wake-up self */
            mx_timer_launch(&pthread->timer, tick);
        }
        else
        {
            if (mx_timer_isenable(&pthread->timer))
            {
                mx_timer_pause(&pthread->timer);
            }
        }
        /* insert to target list */
        if (tls != mx_null)
        {
            mx_dlist_insert_before(tls, &pthread->list);
        }
        /* do schedule when the target thread is runing */
        if (status == MX_THREAD_STATUS_RUNING)
        {
            /* do schedule */
            if (mx_interrupt_isentered())
            {
                /* the `global interrupt flag` is diffirent with hardware when this function called in interrupt and it must be `mx_false`
                   (means that the interrupt is enable), the interrupt can't be enable here because there are specific please to open interrupt later,
                   so here just recover `global interrupt flag` to mx_false */
                mx_interrupt_flag_set(mx_false);
                mx_thread_schedule_interrupt();
            }
            else
            {
                mx_interrupt_enable(enintr);
                mx_thread_schedule();
                /* ATTENTION here is the reachable code after thread back */
            }
        }
    }
    else
    {
        mx_interrupt_enable(enintr);
    }
}

/**
 * make the specified thread from BLOCK to READY
 * @param pthread: the thread descriptor
 * @note: this function can be called in interrupt
 * @return: void
 */
void mx_thread_resume (mx_thread_pt pthread)
{
    mx_bool_t enintr = mx_interrupt_disable();

    if (pthread->status == MX_THREAD_STATUS_BLOCK)
    {
        mx_conductor_chstat(pthread, MX_THREAD_STATUS_READY);
        /* close the block timer */
        if (mx_timer_isenable(&pthread->timer))
        {
            mx_timer_init(&pthread->timer, pthread->count);
        }

        /* do schedule */
        if (mx_interrupt_isentered())
        {
            /* same as above in mx_thread_suspend */
            mx_interrupt_flag_set(mx_false);
            mx_thread_schedule_interrupt();
        }
        else
        {
            mx_interrupt_enable(enintr);
            mx_thread_schedule();
        }
    }
    else
    {
        mx_interrupt_enable(enintr);
    }
}

/**
 * make all of thread's status which in the specified list from BLOCK to READY
 * @param list: the list of thread and theirs status are all BLOCK
 * @note: this function can be called in interrupt
 * @return: void
 */
void mx_thread_resumeall (mx_dlist_pt list)
{
    mx_bool_t enintr = mx_interrupt_disable();

    /* change all of thread'status in list to READY */
    mx_dlist_foreach_removable(list, l, {
        mx_thread_pt thread = mx_thread_container(l, list);
        /* check whether the status is BLOCK */
        if (thread->status == MX_THREAD_STATUS_BLOCK)
        {
            /* change the thread status to READY and mount it to READY list */
            mx_conductor_chstat(thread, MX_THREAD_STATUS_READY);
            /* close the weakup timer */
            if (mx_timer_isenable(&thread->timer))
            {
                mx_timer_init(&thread->timer, thread->count);
            }
        }
    });
    /* do schedule */
    if (mx_interrupt_isentered())
    {
        /* same as above in mx_thread_suspend */
        mx_interrupt_flag_set(mx_false);
        mx_thread_schedule_interrupt();
    }
    else
    {
        mx_interrupt_enable(enintr);
        mx_thread_schedule();
    }
}

/**
 * kill a thread no matter what status it is in, change status to DEAD
 * @param pthread: the thread descriptor
 * @note: this function can be called in interrupt
 * @return: void
 */
void mx_thread_kill (mx_thread_pt pthread)
{
    mx_bool_t enintr = mx_interrupt_disable();

    /* change the status of thread to dead */
    mx_conductor_chstat(pthread, MX_THREAD_STATUS_DEAD);
    /* un-mount the timer of thread */
    mx_timer_umount(&pthread->timer);
    if (pthread->status == MX_THREAD_STATUS_RUNING)
    {
        /* set the active thread to null */
        mx_conductor_chactive(mx_null);
        /* do schedule */
        if (mx_interrupt_isentered())
        {
            /* same as above in mx_thread_suspend */
            mx_interrupt_flag_set(mx_false);
            mx_thread_schedule_interrupt();
        }
        else
        {
            mx_interrupt_enable(enintr);
            mx_thread_schedule();
        }
    }
    else
    {
        mx_interrupt_enable(enintr);
    }
}

/**
 * exit the current thread
 * @param: void
 * @note: this function can't be called in interrupt
 * @return: void
 */
void mx_thread_exit ()
{
    mx_bool_t enintr = mx_interrupt_disable();
    /* get active thread */
    mx_thread_pt activetd = mx_conductor_active();

    if (activetd != mx_null)
    {
        /* change the status of thread to dead */
        mx_conductor_chstat(activetd, MX_THREAD_STATUS_DEAD);
        /* un-mount the timer of thread */
        mx_timer_umount(&activetd->timer);
        /* set the active thread to null */
        mx_conductor_chactive(mx_null);
        mx_interrupt_enable(enintr);
        /* do schedule */
        mx_thread_schedule();
    }
    else
    {
        mx_interrupt_enable(enintr);
    }
}

/**
 * voluntarily give up the cpu slice
 * @param: void
 * @note: this function can't be called in interrupt
 * @return: void
 */
void mx_thread_concede ()
{
    mx_bool_t enintr = mx_interrupt_disable();
    /* get active thread */
    mx_thread_pt activetd = mx_conductor_active();

    if (activetd != mx_null)
    {
        /* change the status of thread to ready */
        mx_conductor_chstat(activetd, MX_THREAD_STATUS_READY);
        /* reset timer to cancel the time-slice */
        mx_timer_reset(&activetd->timer);
        mx_interrupt_enable(enintr);
        /* do schedule */
        mx_thread_schedule();
    }
    else
    {
        mx_interrupt_enable(enintr);
    }
}
