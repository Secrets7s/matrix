#include "conductor.h"
#include "general.h"

static mx_list_pt threadlist = mx_null;
static mx_list_pt readylist = mx_null;

static void chm_ready (mx_thread_pt thread)
{
    if (thread->status == MX_THREAD_STATUS_READY)
    {
        return;
    }
    mx_list_remove(&thread->list);
    if (readylist == mx_null)
    {
        readylist = &thread->list;
    }
    else
    {
        mx_bool_t noinsert = mx_true;
        mx_list_foreach(readylist, l, {
            mx_thread_pt al_baset = container(l, mx_thread_t, list);
            if (thread->priority == al_baset->priority)
            {
                mx_list_insert_after(l, &thread->list);
                noinsert = mx_false;
                break;
            }
            if (thread->priority < al_baset->priority)
            {
                mx_list_insert_before(l, &thread->list);
                if (l == readylist)
                {
                    readylist = &thread->list;
                }
                noinsert = mx_false;
                break;
            }
        });
        if (noinsert)
        {
            mx_list_insert_after(readylist, &thread->list);
        }
    }
}

static void chm_dead (mx_thread_pt thread)
{
    if (readylist == &thread->list)
    {
        readylist = thread->list.next == &thread->list ? mx_null : thread->list.next;
    }
    mx_list_remove(&thread->list);
    mx_conductor.add(thread);
}

static void add (mx_thread_pt thread)
{
    if (threadlist == mx_null)
    {
        threadlist = &thread->list;
    }
    else
    {
        mx_bool_t noinsert = mx_true;
        mx_list_foreach(threadlist, l, {
            mx_thread_pt al_baset = container(l, mx_thread_t, list);
            if (thread->priority == al_baset->priority)
            {
                mx_list_insert_after(l, &thread->list);
                noinsert = mx_false;
                break;
            }
            if (thread->priority < al_baset->priority)
            {
                mx_list_insert_before(l, &thread->list);
                if (l == threadlist)
                {
                    threadlist = &thread->list;
                }
                noinsert = mx_false;
                break;
            }
        });
        if (noinsert)
        {
            mx_list_insert_after(threadlist, &thread->list);
        }
    }
}

static void del (mx_thread_pt thread)
{

}

static void chm (mx_thread_pt thread, mx_thread_status_t status)
{
    switch (status)
    {
    case MX_THREAD_STATUS_READY:
        chm_ready(thread);
        break;
    case MX_THREAD_STATUS_DEAD:
        chm_dead(thread);
        break;
    }
}

static mx_thread_pt grt ()
{
    mx_thread_pt thread = container(readylist, mx_thread_t, list);
    return thread;
}

mx_conductor_t mx_conductor = {
    .add = add,
    .del = del,
    .chm = chm,
    .grt = grt
};
