#include "terminal.h"
#include "kprocess.h"
#include "app/output.h"

/**
 * test load kapp and execute it
 */
mx_size_t kprocess_loader_entry (mx_usize_t argc, char** argv)
{
    mx_kprocess_exec(kapp);
}
MX_TERMINAL_EXPORT("kapp", kprocess_loader_entry);
