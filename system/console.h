#ifndef __CONSOLE_H
#define __CONSOLE_H
#include "matrix.h"
#include "device.h"

#define CONSOLE_DEV_NAME "uart0"    // default device name for console
#define CONSOLE_USE_PRECISION       // NOTE: ???
#define CONSOLE_BUF_SIZE 256        // default size of console buffer
#define CONSOLE_NEWLINE_SPECIAL     // choose \r\n or \n for new line
// #define CONSOLE_USE_LONGLONG     // use longlong or not

/* ENDL(end line) definition */
#ifdef CONSOLE_NEWLINE_SPECIAL
#define ENDL "\r\n"
#else
#define ENDL "\n"
#endif

/* initialize console */
void console_init (char* devname, mx_usize_t bufsize);
/* get the device of console */
mx_device_pt console_device (void);
/* print a string on console */
void console (const char *fmt, ...);
/* print a string on console with new line */
void consoleline (const char *fmt, ...);

#endif
