#include "semaphore.h"
#include "conductor.h"

void mx_semaphore_init (mx_semaphore_pt psem)
{
    psem->suspend = mx_null;
    mx_atom_init(&psem->atom);
}

mx_inline static mx_bool_t semaphore_wait (mx_semaphore_pt psem, mx_size_t factor, mx_size_t tick)
{
    mx_bool_t ret = mx_true;

    /* wait forever */
    if (tick == 0)
    {
        while (mx_true)
        {
            if (psem->factor == factor)
            {
                break;
            }
            else
            {
                mx_thread_pt activetd = mx_conductor_active();
                if (psem->suspend == mx_null)
                {
                    psem->suspend = &activetd->list;
                    mx_thread_suspend(activetd, mx_null, 0);
                }
                else
                {
                    mx_thread_suspend(activetd, psem->suspend, 0);
                }
            }
        }
    }
    else
    {
        mx_thread_pt activetd = mx_conductor_active();
        do
        {
            if (psem->factor == factor)
            {
                break;
            }
            else
            {
                if (psem->suspend == mx_null)
                {
                    psem->suspend = &activetd->list;
                    mx_thread_suspend(activetd, mx_null, tick);
                }
                else
                {
                    mx_thread_suspend(activetd, psem->suspend, tick);
                }
            }
        } while (mx_timer_isenable(&activetd->timer) || ({ret = mx_false; ret;}));
    }

    return ret;
}

mx_bool_t mx_semaphore_wait (mx_semaphore_pt psem, mx_size_t factor, mx_size_t tick)
{
    return semaphore_wait(psem, factor, tick);
}

void mx_semaphore_waitforever (mx_semaphore_pt psem, mx_size_t factor)
{
    semaphore_wait(psem, factor, 0);
}

void mx_semaphore_sign (mx_semaphore_pt psem, mx_size_t factor)
{
    mx_bool_t lock = mx_atom_lock(&psem->atom, mx_null);

    if (lock)
    {
        psem->factor = factor;
        mx_atom_unlock(&psem->atom, mx_null);
        if (psem->suspend != mx_null)
        {
            mx_thread_resumeall(psem->suspend);
            psem->suspend == mx_null;
        }
    }
}
