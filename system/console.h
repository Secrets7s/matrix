#ifndef __CONSOLE_H
#define __CONSOLE_H
#include "matrix.h"
#include "device.h"
#include "mxsetup.h"

/**
 * console configuration:
 *  MXSETUP_CONSOLE_NEWLINE_SPECIAL - (bool) choose `\r\n` or `\n` for new line, default is `\n`
 *  MXSETUP_CONSOLE_USE_LONGLONG - (bool) use `long long` or not
 */

/* ENDL (end with line) definition */
#ifdef MXSETUP_CONSOLE_NEWLINE_SPECIAL
# define CONSOLE_NEWLINE_SPECIAL
# define ENDL "\r\n"
#else
# define ENDL "\n"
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
