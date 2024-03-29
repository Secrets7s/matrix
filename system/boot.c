#include "console.h"
#include "thread.h"
#include "general.h"
#include "interrupt.h"

typedef void (*auto_init_t) (void);

/* main thread */
static mx_thread_t main_thread;
static mx_uint8_t main_stack[MX_DEFAULT_STACK_SIZE];
extern mx_int32_t main (void);
static mx_int32_t main_thread_entry (mx_void_pt param)
{
    /* execute application init automatically */
    symbol_execute_auto(SYMBOL_CLUSTER_APPINIT, auto_init_t);
    /* goto main */
    return main();
}

/* idle thread */
static mx_thread_t idle_thread;
static mx_uint8_t idle_stack[MX_DEFAULT_STACK_SIZE];
extern mx_int32_t idle (void);
static mx_int32_t idle_thread_entry (mx_void_pt param)
{
    return idle();
}

mx_inline static void mxlogo ()
{
    console("Welcom to MatrixOS (Latest CT: %s %s)\r\n\r\n", __DATE__, __TIME__);
    console("  ███╗   ███╗ █████╗ ████████╗██████╗ ██╗██╗  ██╗ \r\n");
    console("  ████╗ ████║██╔══██╗╚══██╔══╝██╔══██╗██║╚██╗██╔╝ \r\n");
    console("  ██╔████╔██║███████║   ██║   ██████╔╝██║ ╚███╔╝  \r\n");
    console("  ██║╚██╔╝██║██╔══██║   ██║   ██╔══██╗██║ ██╔██╗  \r\n");
    console("  ██║ ╚═╝ ██║██║  ██║   ██║   ██║  ██║██║██╔╝ ██╗ \r\n");
    console("  ╚═╝     ╚═╝╚═╝  ╚═╝   ╚═╝   ╚═╝  ╚═╝╚═╝╚═╝  ╚═╝ \r\n\r\n");
    console("System initialization succeeded.\r\n");
}

void mxboot (void)
{
    /* disable global interrupt */
    mx_interrupt_disable();

    /* initialize symbol export */
    //symbol_execute_auto(SYMBOL_CLUSTER_BOARDINIT, auto_init_t);

    {
        extern mx_addr_t Image$$mxboardinit$$Base;
        extern mx_addr_t Image$$mxboardinit$$Limit;
        for (mx_addr_pt next = (mx_addr_pt)&Image$$mxboardinit$$Base; next < (mx_addr_pt)&Image$$mxboardinit$$Limit; next++)
        {
            ((auto_init_t)*next)();
        }
    }

    /* console initialization */
    console_init(CONSOLE_DEV_NAME, CONSOLE_BUF_SIZE);

    /* system logo */
    mxlogo();

    /* main thread initialize */
    mx_thread_mount(&main_thread, "main", MX_DEFAULT_PRIORITY, MX_DEFAULT_TICK,
                    main_stack, len(mx_uint8_t, main_stack), main_thread_entry, mx_null);
    mx_thread_start(&main_thread);

    /* idle thread initialize */
    mx_thread_mount(&idle_thread, "idle", MX_PRIORITY_MIN, MX_DEFAULT_TICK,
                    idle_stack, len(mx_uint8_t, idle_stack), idle_thread_entry, mx_null);
    mx_thread_start(&idle_thread);

    /* enable global interrupt */
    mx_interrupt_enable();

    /* starting thread state machine */
    mx_thread_schedule();

    /* never be here */
    return;
}