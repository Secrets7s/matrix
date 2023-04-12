/**
 * FIXME: 目前还存在重大 bug，例如当两个线程等待同一个信号量时，线程调度可能破坏
 *        信号量 suspend 链表
 */

#include "semaphore.h"
#include "conductor.h"

#define SEMAPHORE_INVALID -1

/**
 * initialize the specified semaphore
 * @param psem: the descriptor of semaphore
 * @return: void
 */
void mx_semaphore_init (mx_semaphore_pt psem)
{
    psem->factor = SEMAPHORE_INVALID;
    psem->suspend = mx_null;
    mx_atom_init(&psem->atom);
}

/**
 * waiting for a semaphore to be sign
 * @param pesm: the descriptor of semaphore
 * @param factor: the target factor of semaphore, can not less than 0
 * @param tick: timeout, if tick == 0, means that wait forever
 * @return: if any error occured or timeout
 */
mx_inline static mx_bool_t semaphore_wait (mx_semaphore_pt psem, mx_size_t factor, mx_usize_t tick)
{
    mx_bool_t ret = mx_true;
    /* factor can not less than 0 */
    if (factor < 0)
    {
        ret = mx_false;
    }
    else
    {
        /* wait forever when parameter tick == 0 */
        if (tick == 0)
        {
            /* get active thread, in other words get it self */
            mx_thread_pt activetd = mx_conductor_active();
            /* check whether factor hit if someone signed the semaphore,
               set the factor = SEMAPHORE_INVALID if hit */
            while (psem->factor != factor || ({psem->factor = SEMAPHORE_INVALID; mx_false;}))
            {
                /* suspend the active thread and attach it to linked list of semaphore,
                   attention here, the thread cannot be inserted into the suspend queue until it is removed from the ready list */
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
        else
        {
            mx_thread_pt activetd = mx_conductor_active();
            /* this loop will exit when block timeout of thread */
            do
            {
                if (psem->factor == factor)
                {
                    psem->factor = SEMAPHORE_INVALID;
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
                    }   // FIXME: 超时自动从 block 变成 ready ，破坏了 suspend 链表
                }
            } while (mx_timer_isenable(&activetd->timer) || ({psem->factor = SEMAPHORE_INVALID; ret = mx_false; ret;}));
            /* FIXME：该函数无法确定是被 sign 唤醒还是被超时唤醒 */
        }
    }
    return ret;
}

/**
 * waiting for a semaphore to be sign within the specified time
 * @param psem: the descriptor of semaphore
 * @param factor: the target factor of semaphore, can not less than 0
 * @param tick: timeout, can not be 0
 * @return: if any error occured or timeout
 */
mx_bool_t mx_semaphore_wait (mx_semaphore_pt psem, mx_size_t factor, mx_usize_t tick)
{
    mx_bool_t ret = mx_false;

    if (tick > 0)
    {
        ret = semaphore_wait(psem, factor, tick);
    }
    return ret;
}

/**
 * waiting for a semaphore to be sign forever
 * @param psem: the descriptor of semaphore
 * @param factor: the target factor of semaphore, can not less than 0
 * @return: void
 */
void mx_semaphore_waitforever (mx_semaphore_pt psem, mx_size_t factor)
{
    semaphore_wait(psem, factor, 0);
}

/**
 * sign a semaphore
 * @param psem: the descriptor of semaphore
 * @param factor: the target factor of semaphore, can not less than 0
 * @return: void
 */
void mx_semaphore_sign (mx_semaphore_pt psem, mx_size_t factor)
{
    /* get atom lock for operation semaphore */
    mx_bool_t lock = mx_atom_lock(&psem->atom, mx_null);

    if (lock)
    {
        /* set the factor of semaphore */
        psem->factor = factor;
        /* unlock atom lock means that already done */
        mx_atom_unlock(&psem->atom, mx_null);
        /* resume all of suspend thread which hanging on the linked list of semaphore */
        if (psem->suspend != mx_null)
        {
            mx_dlist_pt temp = psem->suspend;
            /* all of suspend thread has been set to ready, therefore set it to null */
            psem->suspend = mx_null;
            mx_thread_resumeall(temp);
        }
    }
}
