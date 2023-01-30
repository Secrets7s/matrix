#include "conductor.h"
#include "list.h"

/* the current active thread */
static mx_thread_pt activetd = mx_null;
static mx_list_pt threads = mx_null;
static mx_list_pt ready = mx_null;

static void chstat_ready (mx_thread_pt thread)
{
    if (thread->status == MX_THREAD_STATUS_READY)
    {
        return;
    }
    mx_list_remove(&thread->list);
    if (ready == mx_null)
    {
        ready = &thread->list;
    }
    else
    {
        mx_bool_t noinsert = mx_true;
        mx_list_foreach(ready, l, {
            mx_thread_pt al_baset = mx_thread_container(l, list);
            if (thread->priority == al_baset->priority)
            {
                mx_list_insert_after(l, &thread->list);
                noinsert = mx_false;
                break;
            }
            if (thread->priority < al_baset->priority)
            {
                mx_list_insert_before(l, &thread->list);
                if (l == ready)
                {
                    ready = &thread->list;
                }
                noinsert = mx_false;
                break;
            }
        });
        if (noinsert)
        {
            mx_list_insert_after(ready, &thread->list);
        }
    }
}

static void chstat_dead (mx_thread_pt thread)
{
    if (ready == &thread->list)
    {
        ready = thread->list.next == &thread->list ? mx_null : thread->list.next;
    }
    mx_list_remove(&thread->list);
    mx_conductor_insert(thread);
}

void mx_conductor_insert (mx_thread_pt thread)
{
    if (threads == mx_null)
    {
        threads = &thread->list;
    }
    else
    {
        mx_bool_t noinsert = mx_true;
        mx_list_foreach(threads, l, {
            mx_thread_pt al_baset = mx_thread_container(l, list);
            if (thread->priority == al_baset->priority)
            {
                mx_list_insert_after(l, &thread->list);
                noinsert = mx_false;
                break;
            }
            if (thread->priority < al_baset->priority)
            {
                mx_list_insert_before(l, &thread->list);
                if (l == threads)
                {
                    threads = &thread->list;
                }
                noinsert = mx_false;
                break;
            }
        });
        if (noinsert)
        {
            mx_list_insert_after(threads, &thread->list);
        }
    }
}

void mx_conductor_remove (mx_thread_pt thread)
{

}

void mx_conductor_chstat (mx_thread_pt thread, mx_thread_status_t status)
{
    switch (status)
    {
    case MX_THREAD_STATUS_READY:
        chstat_ready(thread);
        break;
    case MX_THREAD_STATUS_DEAD:
        chstat_dead(thread);
        break;
    case MX_THREAD_STATUS_RUNING:
        break;
    }
}

mx_thread_pt mx_conductor_highest (mx_thread_pt activetd)
{
    mx_thread_pt ret;
    mx_thread_pt thread = mx_thread_container(ready, list);
    if (activetd == mx_null)
    {
        ret = thread;
    }
    else
    {
        if (thread->priority < activetd->priority)
        {
            ret = thread;
        }
        else if (thread->priority == activetd->priority)
        {
            mx_thread_pt next = mx_thread_container(activetd->list.next, list);
            if (next->priority != thread->priority)
            {
                ret = thread;
            }
            else
            {
                ret = next;
            }
        }
    }
    return ret;
}
