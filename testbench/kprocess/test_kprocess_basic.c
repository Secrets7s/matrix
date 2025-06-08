#include "terminal.h"
#include "kprocess.h"
#include "app/output.h"

/**
 * test load kapp and execute it
 */
mx_size_t kprocess_loader_entry (mx_usize_t argc, char** argv)
{
    char* msg[1] = { "YYDS" };
    mx_size_t res = mx_kprocess_exec(kapp, 1, msg);
    consoleline("kprocess res = %d", res);
}
MX_TERMINAL_EXPORT("kapp", kprocess_loader_entry);
