#include "conductor.h"
#include "list.h"

/* active thread */
static mx_thread_pt activetd = mx_null;
/* highest ready thread begin */
static mx_thread_pt highest_begin = mx_null;
/* highest ready thread end */
static mx_thread_pt highest_end = mx_null;

void mx_conductor_insert (mx_thread_pt thread) { /* do nothing */ }

void mx_conductor_remove (mx_thread_pt thread) { /* do nothing */ }

mx_inline static void ready_insert (mx_thread_pt thread)
{
    if (highest_begin == mx_null)
    {
        highest_begin = thread;
        highest_end = thread;
    }
    else
    {
        if (thread->priority == highest_begin->priority)
        {
            mx_list_insert_after(&highest_end->list, &thread->list);
            highest_end = thread;
            /* 最高优先级线程只有一个时插入相同优先级的线程，需要启动正在运行线程的定时器，否则会导致时间片轮转失效 */
            if (activetd != mx_null && mx_timer_isdisable(&activetd->timer))
            {
                mx_timer_start(&activetd->timer);
            }
        }
        else if (thread->priority < highest_begin->priority)
        {
            mx_list_insert_before(&highest_begin->list, &thread->list);
            highest_begin = thread;
            highest_end = thread;
        }
        else
        {
            mx_thread_pt second = mx_thread_next(highest_end);
            if (second == highest_begin)
            {
                mx_list_insert_after(&highest_end->list, &thread->list);
            }
            else
            {
                mx_list_foreach(&second->list, l, {
                    mx_thread_pt next = mx_thread_container(l, list);
                    if (thread->priority < next->priority)
                    {
                        mx_list_insert_before(l, &thread->list);
                        break;
                    }
                    else
                    {
                        mx_list_insert_after(l, &thread->list);
                        break;
                    }
                });
            }
        }
    }
}

mx_inline static void ready_remove (mx_thread_pt thread)
{
    if (thread == activetd)
    {
        activetd = mx_null;
    }
    if (thread->priority == highest_begin->priority)
    {
        /* highest_begin == highest_end == thread */
        if (highest_begin == highest_end)
        {
            highest_begin = mx_thread_next(highest_begin);
            if (highest_begin == highest_end)
            {
                highest_begin = mx_null;
                highest_end = mx_null;
            }
            else
            {
                /* check whether there have the same priority thread */
                mx_list_foreach(highest_begin->list.next, l, {
                    mx_thread_pt next = mx_thread_container(l, list);
                    if (next->priority != highest_begin->priority || next == highest_begin)
                    {
                        highest_end = mx_thread_prev(next);
                        break;
                    }
                });
                mx_list_remove(&thread->list);
            }
        }
        else
        {
            if (thread == highest_begin)
            {
                highest_begin = mx_thread_next(highest_begin);
            }
            else if (thread == highest_end)
            {
                highest_end = mx_thread_prev(highest_end);
            }
            mx_list_remove(&thread->list);
        }
    }
    else
    {
        mx_list_remove(&thread->list);
    }
}

mx_inline static void chstat_ready (mx_thread_pt thread, mx_thread_action_t action)
{
    switch (action)
    {
    case MX_THREAD_ACTION_START:
        mx_timer_reset(&thread->timer);
        ready_insert(thread);
        break;
    
    case MX_THREAD_ACTION_CONCEDE:
        mx_timer_reset(&thread->timer);
        break;

    case MX_THREAD_ACTION_TIMEOUT:
        mx_timer_reset(&thread->timer);
        ready_insert(thread);
        break;

    case MX_THREAD_ACTION_SCHEDULE:
        /* check whether the old actived thread is highest priority now, if there have another higher
           priority thread, pause the timer of old actived thread */
        if (highest_begin->priority == thread->priority)
        {
            mx_timer_reset(&thread->timer);
        }
        else
        {
            mx_timer_pause(&thread->timer);
        }
        break;
    }
}

mx_inline static void chstat_block (mx_thread_pt thread, mx_thread_action_t action, mx_void_pt param)
{
    switch (action)
    {
    case MX_THREAD_ACTION_SLEEP:
        /* TODO: 如果被移除的线程是活动线程，且优先级为当前系统中最高，且系统用存在多个同优先级的线程，移除时需要将次线程的下一个线程换到 highest_begin 的位置，方便调度，不然时间片轮转不准 */
        ready_remove(thread);
        mx_timer_launch(&thread->timer, MX_TIMER_MS((mx_size_t)param));
        break;
    }
}

mx_inline static void chstat_dead (mx_thread_pt thread, mx_thread_action_t action)
{   // TODO: actived ???
    switch (action)
    {
    case MX_THREAD_ACTION_NORMALEXIT:
        if (highest_begin == highest_end)
        {
            highest_begin = mx_thread_next(thread);
            if (highest_begin == thread)
            {
                highest_begin = mx_null;
                highest_end = mx_null;
            }
            else
            {
                /* check whether there have the same priority thread */
                mx_list_foreach(highest_begin->list.next, l, {
                    mx_thread_pt next = mx_thread_container(l, list);
                    if (next->priority != highest_begin->priority || next == highest_begin)
                    {
                        highest_end = mx_thread_prev(next);
                        break;
                    }
                });
                mx_list_remove(&thread->list);
            }
        }
        else
        {
            if (highest_begin == thread)
            {
                highest_begin = mx_thread_next(thread);
            }
            else if (highest_end == thread)
            {
                highest_end = mx_thread_prev(thread);
            }
            mx_list_remove(&thread->list);
        }
        break;
    }
}

void mx_conductor_chstat (mx_thread_pt thread, mx_thread_action_t action, mx_thread_status_t status, mx_void_pt param)
{
    switch (status)
    {
    case MX_THREAD_STATUS_INIT:
        thread->status = MX_THREAD_STATUS_INIT;
        break;

    case MX_THREAD_STATUS_READY:
        chstat_ready(thread, action);
        thread->status = MX_THREAD_STATUS_READY;
        break;

    case MX_THREAD_STATUS_BLOCK:
        chstat_block(thread, action, param);
        thread->status = MX_THREAD_STATUS_BLOCK;
        break;

    case MX_THREAD_STATUS_RUNING:
        if (highest_begin != highest_end)
        {
            mx_timer_start(&thread->timer);
        }
        thread->status = MX_THREAD_STATUS_RUNING;
        break;

    case MX_THREAD_STATUS_DEAD:
        chstat_dead(thread, action);
        thread->status = MX_THREAD_STATUS_DEAD;
        break;
    }
}

mx_thread_pt mx_conductor_highest ()
{
    mx_thread_pt ret;
    if (activetd == mx_null)
    {
        ret = highest_begin;
    }
    else
    {
        if (highest_begin->priority < activetd->priority)
        {
            ret = highest_begin;
        }
        else if (highest_begin->priority == activetd->priority)
        {
            /* active thread time slice over */
            if (mx_timer_isenable(&activetd->timer))
            {
                ret = activetd;
            }
            else
            {
                if (activetd == highest_end)
                {
                    ret = highest_begin;
                }
                else
                {
                    ret = mx_thread_next(activetd);
                }
            }
        }
        else
        {
            ret = activetd;
        }
    }
    return ret;
}

mx_thread_pt mx_conductor_active (void)
{
    return activetd;
}

void mx_conductor_chactive (mx_thread_pt newtd)
{
    /* more than one of the same priority */
    if (newtd != mx_null && highest_begin != highest_end)
    {
        mx_timer_start(&newtd->timer);
    }
    /* change the active thread */
    activetd = newtd;
}
