#ifndef __CONDUCTOR_H
#define __CONDUCTOR_H
#include "matrix.h"
#include "thread.h"

/**
 * insert a thread callback definition
 * @param thread: the descriptor of thread to be insert
 * @return: void
 * @note: called when the system inster a thread
 */
void mx_conductor_insert (mx_thread_pt thread);
/**
 * remove a thread callback definition
 * @param thread: the descriptor of thread to be remove
 * @return: void
 * @note: called when the system remove a thread
 */
void mx_conductor_remove (mx_thread_pt thread);
/**
 * change the status of the specified thread
 * @param thread: the descriptor of thread
 * @param action: the action of change status
 * @param status: the target status to be convert
 * @param param: self-defining data
 * @return: void
 * @note: called when the system change the status of thread
 */
void mx_conductor_chstat (mx_thread_pt thread, mx_thread_action_t action, mx_thread_status_t status, mx_void_pt param);
/**
 * get the highest ready thread
 * @param: the active thread in system
 * @return: the descriptor of active thread
 * @note: scheduling algorithm need to deal with the situation that there have multi-same
 *        priority thread
 */
mx_thread_pt mx_conductor_highest (void);

mx_thread_pt mx_conductor_active (void);
void mx_conductor_chactive (mx_thread_pt newtd);

#endif
