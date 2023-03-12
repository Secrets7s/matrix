#include "matrix.h"
#include "GICv3.h"
#include "interrupt.h"
#include "console.h"
#include "gtimer.h"
#include "timer.h"
#include "thread.h"

#define GTIMER_INTR_ID 27

extern mx_uint32_t GetAffinity();

mx_uint64_t increase_val;

static inline void vtimer_set_clr(mx_uint64_t increase_val)
{
    __asm__ volatile("msr CNTV_TVAL_EL0, %0"::"r"(increase_val));
}

static void gtimer_intr_handler (mx_void_pt param)
{
    /* system soft timer */
    mx_timer_tick();
    /* clear the gtimer interrupt flag and reload tick */
    vtimer_set_clr(increase_val);
    /* check if need to switch thread */
    mx_thread_timer_check();
}

static void gtimer_init ()
{
    mx_uint64_t val;

    __asm__ volatile("mrs %0, CNTFRQ_EL0":"=r"(val));
    increase_val = val / MX_TIMER_PERIOD;

    mx_uint32_t gicr = GetGICR(GetAffinity());
    SetPrivateIntPriority(gicr, GTIMER_INTR_ID, 0);
    SetPrivateIntSecurity(gicr, GTIMER_INTR_ID, gicigroupr_G1NS);
    EnablePrivateInt(gicr, GTIMER_INTR_ID);
    
    mx_interrupt_register("gtimer-int27", GTIMER_INTR_ID, gtimer_intr_handler, mx_null);
    
    vtimer_set_clr(increase_val);
    setEL1VirtualTimerCtrl(CNTV_CTL_ENABLE);
}
MX_BOARDINIT_EXPORT(gtimer_init, 1);
