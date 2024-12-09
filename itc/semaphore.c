#include "semaphore.h"
#include "conductor.h"
#include "interrupt.h"

/**
 * initialize the specified semaphore
 * @param psem: the descriptor of semaphore
 * @param tcount: total count of semaphore, tcount >= 1
 * @param vcount: valid count of semaphore, the number of semaphores available for initialization, vcount <= tcount
 * @return: void
 */
void mx_semaphore_init (mx_semaphore_pt psem, mx_usize_t tcount, mx_usize_t vcount)
{
    psem->vc = vcount;
    psem->ivc = tcount;
    psem->suspend = mx_null;
    mx_atom_init(&psem->atom);
}

/**
 * waiting for a semaphore
 * @param pesm: the descriptor of semaphore
 * @param tick: timeout, if tick == 0, means that wait forever
 * @note: this function can't be called in interrupt and it can interrupt nest
 * @return: if any error occured or timeout
 */
mx_inline static mx_bool_t semaphore_wait (mx_semaphore_pt psem, mx_usize_t tick)
{
    mx_bool_t ret = mx_false;
    /* avoid mx_semaphore_sign function called in interrupt and access vc too,
       and don't want enalbe interrupt before mx_thread_suspend */
    mx_usize_t istate = mx_interrupt_disable_nest();

    /* vc == 0 means that there is no valid count for applicant */
    if (psem->vc == 0)
    {
        mx_thread_pt activetd = mx_conductor_active();
        do
        {
            /* do suspend and intert the thread to sem's suspend-chain,
               needn't enable interrupt before call the mx_thread_suspend function */
            if (psem->suspend == mx_null)
            {
                psem->suspend = &activetd->list;
                mx_thread_suspend(activetd, mx_null, tick);
            }
            else
            {
                mx_thread_suspend(activetd, psem->suspend, tick);
            }
            /* the interrupt still disable */
        } while (psem->vc == 0 /* && is not timesup otherwise ret = mx_false */ || ({psem->vc--; ret = mx_true; mx_false;}));
    }
    else
    {
        psem->vc --;
        ret = mx_true;
    }
    mx_interrupt_enable_nest(istate);

    return ret;
}

/**
 * waiting for a semaphore to be sign within the specified time
 * @param psem: the descriptor of semaphore
 * @param tick: timeout, can not be 0
 * @note: this function can't be called in interrupt and it can interrupt nest
 * @return: if any error occured or timeout
 */
mx_bool_t mx_semaphore_wait (mx_semaphore_pt psem, mx_usize_t tick)
{
    return semaphore_wait(psem, tick);
}

/**
 * waiting for a semaphore to be sign forever
 * @param psem: the descriptor of semaphore
 * @note: this function can't be called in interrupt and it can interrupt nest
 * @return: void
 */
void mx_semaphore_waitforever (mx_semaphore_pt psem)
{
    semaphore_wait(psem, 0);
}

/**
 * sign a semaphore
 * @param psem: the descriptor of semaphore
 * @note: this function can be called in interrupt and it can interrupt nest
 * @return: void
 */
void mx_semaphore_sign (mx_semaphore_pt psem)
{
    mx_usize_t istate = mx_interrupt_disable_nest();
    if (psem->vc < psem->ivc)
    {
        psem->vc ++;
        /* the vd must be 0 when psem->suspend == null */
        if (psem->suspend != mx_null)
        {
            mx_dlist_pt tmp = psem->suspend;
            /* all of suspend thread has been set to ready, therefore set it to null */
            psem->suspend = mx_null;
            /* needn't enable interrupt before call the mx_thread_suspend function */
            mx_thread_resumeall(tmp);
        }
    }
    mx_interrupt_enable_nest(istate);
}
