/**
 * the following commands are shell related
 */

#include "terminal.h"

mx_size_t cmd_echo_entry (mx_usize_t argc, char** argv)
{
    mx_string_pt fmt = "%s ";
    mx_usize_t lastidx = argc - 1;
    for (mx_usize_t i = 1; i < argc; i++)
    {
        if (i == lastidx)
            fmt = "%s"ENDL;
        mx_terminal_write(fmt, argv[i]);
    }
    return MX_TERMINAL_EXECRET_OK;
}
MX_TERMINAL_EXPORT("echo", cmd_echo_entry);
