#include "mutex.h"
#include "conductor.h"

void mx_mutex_init (mx_mutex_pt pmutex)
{
    pmutex->suspend = mx_null;
    mx_atom_init(&pmutex->atom);
}

void mx_mutex_enter (mx_mutex_pt pmutex)
{
    mx_bool_t lock;
    mx_thread_pt activetd = mx_conductor_active();
    
    if (activetd != mx_null)
    {
        lock = mx_atom_lock(&pmutex->atom, activetd);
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

void mx_mutex_leave (mx_mutex_pt pmutex)
{
    mx_thread_pt activetd = mx_conductor_active();

    if (activetd != mx_null)
    {
        mx_atom_unlock(&pmutex->atom, activetd);
        if (pmutex->suspend != mx_null)
        {
            mx_thread_resumeall(pmutex->suspend);
        }
    }
}
