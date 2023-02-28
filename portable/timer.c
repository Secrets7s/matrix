#include "bit.h"
#include "timer.h"

#define TIMER_CTRL_ONESHOOT_MASK BITMSK(0)

static volatile mx_timer_pt pbase = mx_null;

/**
 * mount a timer to system
 * @param ptimer: the timer descriptor
 * @return: void
 */
void mx_timer_mount (mx_timer_pt ptimer)
{
    mx_timer_pt pnext;
    ptimer->status = MX_TIMER_STATUS_DISABLE;
    ptimer->next = mx_null;
    ptimer->ctrl = TIMER_CTRL_ONESHOOT_MASK;
    ptimer->begcnt = 0;
    ptimer->curcnt = 0;
    ptimer->func = mx_null;
    if (pbase == mx_null)
    {
        pbase = ptimer;
    }
    else
    {
        pnext = pbase;
        while (pnext->next != mx_null)
        {
            pnext = pnext->next;
        }
        pnext->next = ptimer;
    }
}

/**
 * umount a timer from system
 * @param ptimer: the timer descriptor
 * @return: void
 */
void mx_timer_umount (mx_timer_pt ptimer)
{
    mx_timer_pt pnext;
    if (pbase == ptimer)
    {
        pbase = ptimer->next;
    }
    else
    {
        for (pnext = pbase; pnext != mx_null; pnext = pnext->next)
        {
            if (pnext->next == ptimer)
            {
                pnext->next = ptimer->next;
                break;
            }
        }
    }
}

/**
 * init the spcified timer
 * @param ptimer: the timer descriptor
 * @param count: the timer count
 * @return: void
 */
void mx_timer_init (mx_timer_pt ptimer, mx_usize_t count)
{
    ptimer->begcnt = count;
    ptimer->curcnt = 0;
    ptimer->status = MX_TIMER_STATUS_DISABLE;
}

/**
 * reset the spcified timer and stop it
 * @param ptimer: the timer descriptor
 * @return: void
 */
void mx_timer_reset (mx_timer_pt ptimer)
{
    ptimer->curcnt = 0;
    ptimer->status = MX_TIMER_STATUS_DISABLE;
}

/**
 * clear and replace the timer configuration and stop it
 * @param ptimer: the timer descriptor
 * @param count: the new timer count
 * @return: void
 */
void mx_timer_clear (mx_timer_pt ptimer, mx_usize_t count)
{
    ptimer->begcnt = count;
    ptimer->curcnt = 0;
    ptimer->status = MX_TIMER_STATUS_DISABLE;
}

/**
 * reset the current tick of timer and start it
 * @param ptimer: the timer descriptor
 * @return: void
 */
void mx_timer_restart (mx_timer_pt ptimer)
{
    ptimer->curcnt = 0;
    ptimer->status = MX_TIMER_STATUS_ENABLE;
}

/**
 * start the timer when the 'begin tick' not qeual to 0
 * @param ptimer: the timer descriptor
 * @return: void
 */
void mx_timer_start (mx_timer_pt ptimer)
{
    if (ptimer->begcnt != 0 && ptimer->begcnt > ptimer->curcnt)
    {
        ptimer->status = MX_TIMER_STATUS_ENABLE;
    }
}

/**
 * pause the timer while it is runing
 * @param ptimer: the timer descriptor
 * @return: void
 */
void mx_timer_pause (mx_timer_pt ptimer)
{
    if (ptimer->status == MX_TIMER_STATUS_ENABLE)
    {
        ptimer->status = MX_TIMER_STATUS_PAUSE;
    }
}

/**
 * stop the timer while it is runing
 * @param ptimer: the timer descriptor
 * @return: void
 */
void mx_timer_stop (mx_timer_pt ptimer)
{
    if (ptimer->status == MX_TIMER_STATUS_ENABLE)
    {
        ptimer->status = MX_TIMER_STATUS_DISABLE;
    }
}

/**
 * start the timer with new configuration
 * @param ptimer: the timer descriptor
 * @param count: the new timer tick
 * @return: void
 */
void mx_timer_launch (mx_timer_pt ptimer, mx_usize_t count)
{
    ptimer->begcnt = count;
    ptimer->curcnt = 0;
    ptimer->status = MX_TIMER_STATUS_ENABLE;
}

/**
 * bind a call back function to the timer
 * @param ptimer: the timer descriptor
 * @param func: the call back function
 * @return: void
 */
void mx_timer_attach (mx_timer_pt ptimer, mx_timer_func_t func)
{
    ptimer->func = func;
}

/**
 * get the status of timer
 * @param ptimer: the timer descriptor
 * @return: the timer status
 */
mx_timer_status_t mx_timer_status (mx_timer_pt ptimer)
{
    return ptimer->status;
}

/**
 * check whether the timer is timeout
 * @param ptimer: the timer descriptor
 * @return: void
 */
mx_bool_t mx_timer_istimeout (mx_timer_pt ptimer)
{
    if (ptimer->status == MX_TIMER_STATUS_TIMEOUT)
    {
        return mx_true;
    }
    else
    {
        return mx_false;
    }
}

/**
 * check whether the timer is enable
 * @param ptimer: the timer descriptor
 * @return: void
 */
mx_bool_t mx_timer_isenable (mx_timer_pt ptimer)
{
    if (ptimer->status == MX_TIMER_STATUS_ENABLE)
    {
        return mx_true;
    }
    else
    {
        return mx_false;
    }
}

/**
 * check whether the timer is disable
 * @param ptimer: the timer descriptor
 * @return: void
 */
mx_bool_t mx_timer_isdisable (mx_timer_pt ptimer)
{
    if (ptimer->status == MX_TIMER_STATUS_DISABLE)
    {
        return mx_true;
    }
    else
    {
        return mx_false;
    }
}

/**
 * check whether the timer is paused
 * @param ptimer: the timer descriptor
 * @return: void
 */
mx_bool_t mx_timer_ispause (mx_timer_pt ptimer)
{
    if (ptimer->status == MX_TIMER_STATUS_PAUSE)
    {
        return mx_true;
    }
    else
    {
        return mx_false;
    }
}

/**
 * get current count of the specified timer
 * @param ptimer: the timer descriptor
 * @return: current count
 */
mx_usize_t mx_timer_current (mx_timer_pt ptimer)
{
    return ptimer->curcnt;
}

/**
 * set the timer callback function of the specified timer
 * @param ptimer: the timer descriptor
 * @param func: the callback function
 * @return: void
 */
void mx_timer_function (mx_timer_pt ptimer, mx_timer_func_t func)
{
    ptimer->func = func;
}

/**
 * control the timer with specified mode
 * @param ptimer: the timer descriptor
 * @param mode: control mode
 * @param parg: argument
 * @return: void
 */
void mx_timer_control (mx_timer_pt ptimer, mx_timer_control_t mode, mx_void_pt parg)
{
    switch (mode)
    {
    case MX_TIMER_CONTROL_INTERVAL:
        if ((mx_usize_t)parg == mx_true)
        {
            CLSMSK(ptimer->ctrl, TIMER_CTRL_ONESHOOT_MASK);
        }
        else
        {
            SETMSK(ptimer->ctrl, TIMER_CTRL_ONESHOOT_MASK);
        }
        break;
    case MX_TIMER_CONTROL_BEGCNT:
        ptimer->begcnt = (mx_usize_t)parg;
        break;
    case MX_TIMER_CONTROL_CURCNT:
        ptimer->curcnt = (mx_usize_t)parg;
        break;
    case MX_TIMER_CONTROL_CALLBACK:
        ptimer->func = (mx_timer_func_t)parg;
        break;
    }
}

/**
 * timer driver function
 * @note: call this funciton in the timer interrupt
 * @param: void
 * @return: void
 */
void mx_timer_tick ()
{
    mx_timer_pt pnext;

    for (pnext = pbase; pnext != mx_null; pnext = pnext->next)
    {
        if (pnext->status == MX_TIMER_STATUS_ENABLE)
        {
            pnext->curcnt ++;
            if (pnext->curcnt >= pnext->begcnt)
            {
                if (GETMSK(pnext->ctrl, TIMER_CTRL_ONESHOOT_MASK))
                {
                    pnext->status = MX_TIMER_STATUS_TIMEOUT;
                }
                else
                {
                    pnext->curcnt = 0;
                }
                if (pnext->func != mx_null)
                {
                    ((mx_timer_func_t)(pnext->func))(pnext);
                }
            }
        }
    }
}
