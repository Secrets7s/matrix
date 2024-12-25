#ifndef __TIMER_H
#define __TIMER_H
#include "stdtype.h"

/* period of timer (Hz), 
   depends on the hardware timer call period, default 200 */
#define MX_TIMER_PERIOD TIMER_PERIOD

/* calculate the count */
#define MX_TIMER_S(second) (MX_TIMER_PERIOD * second)
#define MX_TIMER_MS(millisecond) ((millisecond % (1000 / MX_TIMER_PERIOD)) == 0 ?   \
                                  (millisecond / (1000 / MX_TIMER_PERIOD)) : (millisecond / (1000 / MX_TIMER_PERIOD) + 1))

/* timer status */
typedef enum
{
    MX_TIMER_STATUS_DISABLE = 0U,
    MX_TIMER_STATUS_ENABLE,
    MX_TIMER_STATUS_TIMEOUT,
    MX_TIMER_STATUS_PAUSE
} mx_timer_status_t;

/* timer function control */
typedef enum
{
    MX_TIMER_CONTROL_INTERVAL = 0U,
    MX_TIMER_CONTROL_BEGCNT,
    MX_TIMER_CONTROL_CURCNT,
    MX_TIMER_CONTROL_CALLBACK
} mx_timer_control_t;

typedef struct mx_timer mx_timer_t, *mx_timer_pt;

/* prototype of timer callback function */
typedef void (* mx_timer_func_t) (mx_timer_pt timer);

/* timer object definition */
struct mx_timer
{
    mx_uint8_t status;
    mx_uint8_t ctrl;
    mx_usize_t begcnt;
    mx_usize_t curcnt;
    mx_timer_func_t func;
    struct mx_timer* next;
};

/* mount a timer to system */
void mx_timer_mount (mx_timer_pt ptimer);
/* umount a timer from system */
void mx_timer_umount (mx_timer_pt ptimer);
/* init the spcified timer */
void mx_timer_init (mx_timer_pt ptimer, mx_usize_t count);
/* reset the spcified timer and stop it */
void mx_timer_reset (mx_timer_pt ptimer);
/* clear and replace the timer configuration and stop it */
void mx_timer_clear (mx_timer_pt ptimer, mx_usize_t count);
/* reset the current tick of timer and start it */
void mx_timer_restart (mx_timer_pt ptimer);
/* start the timer when the 'begin tick' not qeual to 0 */
void mx_timer_start (mx_timer_pt ptimer);
/* pause the timer while it is runing */
void mx_timer_pause (mx_timer_pt ptimer);
/* stop the timer while it is runing */
void mx_timer_stop (mx_timer_pt ptimer);
/* start the timer with new configuration */
void mx_timer_launch (mx_timer_pt ptimer, mx_usize_t count);
/* bind a call back function to the timer */
void mx_timer_attach (mx_timer_pt ptimer, mx_timer_func_t func);
/* get the status of timer */
mx_timer_status_t mx_timer_status (mx_timer_pt ptimer);
/* check whether the timer is timeout */
mx_bool_t mx_timer_istimeout (mx_timer_pt ptimer);
/* check whether the timer is enable */
mx_bool_t mx_timer_isenable (mx_timer_pt ptimer);
/* check whether the timer is disable */
mx_bool_t mx_timer_isdisable (mx_timer_pt ptimer);
/* check whether the timer is paused */
mx_bool_t mx_timer_ispause (mx_timer_pt ptimer);
/* get current count of the specified timer */
mx_usize_t mx_timer_current (mx_timer_pt ptimer);
/* set the timer callback function of the specified timer */
void mx_timer_function (mx_timer_pt ptimer, mx_timer_func_t func);
/* control the timer with specified mode */
void mx_timer_control (mx_timer_pt ptimer, mx_timer_control_t mode, mx_void_pt parg);
/* timer driver function */
void mx_timer_tick (void);

#endif
