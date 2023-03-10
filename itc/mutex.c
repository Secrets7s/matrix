/**
 * FIXME: 目前还存在重大 bug，例如当两个线程等待同一个互斥锁时，线程调度可能破坏
 *        互斥锁 suspend 链表
 */

#include "mutex.h"
#include "conductor.h"

/**
 * initialize the specified mutex
 * @param pmutex: the descriptor of mutex
 * @return: void
 */
void mx_mutex_init (mx_mutex_pt pmutex)
{
    pmutex->suspend = mx_null;
    mx_atom_init(&pmutex->atom);
}

/**
 * enter the mutex
 * @param pmutex: the descriptor of mutex
 * @return: void
 */
void mx_mutex_enter (mx_mutex_pt pmutex)
{
    mx_bool_t lock;
    mx_thread_pt activetd = mx_conductor_active();

    if (activetd != mx_null)
    {
        /* try to get lock, the lock id use thread descritor */
        lock = mx_atom_lock(&pmutex->atom, activetd);
        /* enter the suspend state if the lock is held by someone else */
        if (!lock)
        {
            if (pmutex->suspend == mx_null)
            {
                pmutex->suspend = &activetd->list;
                mx_thread_suspend(activetd, mx_null, 0);
            }
            else
            {
                mx_thread_suspend(activetd, pmutex->suspend, 0);
            }
        }
    }
}

/**
 * leave the mutex
 * @param pmutex: the descriptor of mutex
 * @return: void
 */
void mx_mutex_leave (mx_mutex_pt pmutex)
{
    mx_thread_pt activetd = mx_conductor_active();

    if (activetd != mx_null)
    {
        mx_atom_unlock(&pmutex->atom, activetd);
        if (pmutex->suspend != mx_null)
        {
            mx_dlist_pt temp = pmutex->suspend;
            pmutex->suspend = mx_null;
            mx_thread_resumeall(temp);
        }
    }
}
