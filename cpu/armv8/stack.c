#include "matrix.h"
#include "thread.h"

#define DEFAULT_PSTATE  0

mx_void_pt mx_thread_stack_init (mx_void_pt stack, mx_size_t size, mx_thread_entry_t entry,
                                 mx_thread_exit_t exit, mx_void_pt param)
{
    mx_uint64_pt sp = (mx_uint64_pt)((mx_size_t)stack + size);

    *(sp--) = (mx_uint64_t)param;           // X0
    *(sp--) = (mx_uint64_t)0;               // X1
    *(sp--) = (mx_uint64_t)0;               // X2
    *(sp--) = (mx_uint64_t)0;               // X3
    *(sp--) = (mx_uint64_t)0;               // X4
    *(sp--) = (mx_uint64_t)0;               // X5
    *(sp--) = (mx_uint64_t)0;               // X6
    *(sp--) = (mx_uint64_t)0;               // X7
    *(sp--) = (mx_uint64_t)0;               // X8
    *(sp--) = (mx_uint64_t)0;               // X9
    *(sp--) = (mx_uint64_t)0;               // X10
    *(sp--) = (mx_uint64_t)0;               // X11
    *(sp--) = (mx_uint64_t)0;               // X12
    *(sp--) = (mx_uint64_t)0;               // X13
    *(sp--) = (mx_uint64_t)0;               // X14
    *(sp--) = (mx_uint64_t)0;               // X15
    *(sp--) = (mx_uint64_t)0;               // X16
    *(sp--) = (mx_uint64_t)0;               // X17
    *(sp--) = (mx_uint64_t)0;               // X18
    *(sp--) = (mx_uint64_t)0;               // X19
    *(sp--) = (mx_uint64_t)0;               // X20
    *(sp--) = (mx_uint64_t)0;               // X21
    *(sp--) = (mx_uint64_t)0;               // X22
    *(sp--) = (mx_uint64_t)0;               // X23
    *(sp--) = (mx_uint64_t)0;               // X24
    *(sp--) = (mx_uint64_t)0;               // X25
    *(sp--) = (mx_uint64_t)0;               // X26
    *(sp--) = (mx_uint64_t)0;               // X27
    *(sp--) = (mx_uint64_t)0;               // X28
    *(sp--) = (mx_uint64_t)0;               // X29  FP
    *(sp--) = (mx_uint64_t)exit;            // X30  LR
    *(sp--) = (mx_uint64_t)DEFAULT_PSTATE;  // PSTATE
    /* sp need be align */
    return (mx_void_pt)sp;
}
