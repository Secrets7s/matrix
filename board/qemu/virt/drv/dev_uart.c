#include "matrix.h"
#include "device.h"
#include "uart.h"
#include "GICv3.h"
#include "interrupt.h"
#include "bit.h"
#include "console.h"

typedef enum
{
    UART_BAUD_9600,
    UART_BAUD_115200,
} uart_baud_t;

typedef struct
{
    uart_baud_t baudrate;
    mx_uint8_t irqnum;
    struct
    {
        mx_uint16_pt cr;
        mx_uint16_pt imsc;
    } uart;
    
} uart_config_t;

uart_config_t uart0config = {
    .baudrate = UART_BAUD_115200,
    .irqnum = PL011_UART0_IRQNUM,
    .uart = {
        .cr = (mx_uint16_pt)PL011_UARTCR, 
        .imsc = (mx_uint16_pt)PL011_UARTIMSC
    }
};

static mx_device_t dev_uart0;

static mx_bool_t uart0_open (mx_device_pt pdev)
{
    uart_config_t* ucfg = (uart_config_t*)pdev->data;
    /* enable gic interrupt */
    EnableSPI(ucfg->irqnum);
    /* enable uart interrupt */
    SETBIT(*ucfg->uart.imsc, 4);
    /* enable uart */
    SETBIT(*ucfg->uart.cr, 0);

    return mx_true;
}

static mx_bool_t uart0_close (mx_device_pt pdev)
{
    uart_config_t* ucfg = (uart_config_t*)pdev->data;
    /* disable uart interrupt */
    CLSBIT(*ucfg->uart.imsc, 4);
    /* disable gic interrupt */
    DisableSPI(ucfg->irqnum);
    /* disable uart */
    CLSBIT(*ucfg->uart.cr, 0);

    return mx_true;
}

static mx_size_t uart0_read (mx_device_pt pdev, mx_void_pt buf, mx_size_t size)
{
    
}

static mx_size_t uart0_write ()
{

}

static mx_device_ops_t ops = {
    .open = uart0_open,
    .close = uart0_close,
    .read = uart0_read,
    .write = uart0_write,
};

/* uart interrupt handler */
static void uart0_handler ()
{
    console("%c\r\n", get_char());
}

void device_uart_init ()
{
    /* uart spi interrupt configuration */
    SetSPIRoute(uart0config.irqnum, 0, gicdirouter_ModeSpecific);   // Route INTID 33 to 0.0.0.0 (this core)
    SetSPIPriority(uart0config.irqnum, 0);                          // Set INTID 33 to priority to 0
    ConfigureSPI(uart0config.irqnum, gicdicfgr_Level);              // Set INTID 33 as level-sensitive

    /* register uart interrupt handler to system */
    mx_interrupt_register(PL011_UART0_IRQNUM, uart0_handler);

    mx_device_mount(&dev_uart0, "uart0", &ops, (mx_void_pt)&uart0config);
}
