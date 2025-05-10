#include "matrix.h"
#include "terminal.h"
#include "console.h"
#include "thread.h"
#include "spinlock.h"

/**
 * TODO: 在单核情况下能测试的内容很有限，等到支持多核时再进行补充
 */

static mx_spinlock_t spinlock1;
static mx_spinlock_t spinlock2;

static mx_int32_t thread1_entry (mx_void_pt param)
{
    consoleline("thread1: spinlock1-> get lock");
    mx_spinlock_lock(&spinlock1);
    mx_delay(0x4fffffff);
    mx_spinlock_unlock(&spinlock1);
    consoleline("thread1: spinlock1-> unlocked");
    /* nest */
    consoleline("thread1: spinlock1-> get lock");
    mx_spinlock_lock(&spinlock1);
    mx_delay(0x4fffffff);
    mx_spinlock_lock(&spinlock2);
    consoleline("thread1: spinlock2-> get lock");
    mx_delay(0x4fffffff);
    mx_spinlock_unlock(&spinlock2);
    consoleline("thread1: spinlock2-> unlocked");
    mx_delay(0x4fffffff);
    mx_spinlock_unlock(&spinlock1);
    consoleline("thread1: spinlock1-> unlocked");
    return 0;
}

static mx_int32_t thread2_entry (mx_void_pt param)
{
    consoleline("thread2: spinlock1-> get lock");
    mx_spinlock_lock(&spinlock1);
    mx_delay(0x4fffffff);
    consoleline("thread2: spinlock1-> unlocked");
    mx_spinlock_unlock(&spinlock1);
    return 0;
}

mx_size_t spinlocktest_entry (mx_usize_t argc, char** argv)
{
    mx_terminal_writel("spinlocktest init");
    mx_spinlock_init(&spinlock1);
    mx_spinlock_init(&spinlock2);
    mx_thread_pt thread1 = mx_thread_register("thread1", MX_DEFAULT_PRIORITY,
                                              MX_DEFAULT_TICK, MX_DEFAULT_STACK_SIZE, thread1_entry, mx_null);
    mx_thread_start(thread1);
    mx_thread_pt thread2 = mx_thread_register("thread2", MX_DEFAULT_PRIORITY,
                                              MX_DEFAULT_TICK, MX_DEFAULT_STACK_SIZE, thread2_entry, mx_null);
    mx_thread_start(thread2);
}
MX_TERMINAL_EXPORT("spinlocktest", spinlocktest_entry);

/**
 * spinlocktest init
 * thread2: spinlock1-> get lock
 * thread2: spinlock1-> unlocked
 * thread1: spinlock1-> get lock
 * thread1: spinlock1-> unlocked
 * thread1: spinlock1-> get lock
 * thread1: spinlock2-> get lock
 * thread1: spinlock2-> unlocked
 * thread1: spinlock1-> unlocked
 */
