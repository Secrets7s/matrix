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
typedef void (*mx_conductor_insert_t) (mx_thread_pt thread);
/**
 * remove a thread callback definition
 * @param thread: the descriptor of thread to be remove
 * @return: void
 * @note: called when the system remove a thread
 */
typedef void (*mx_conductor_remove_t) (mx_thread_pt thread);
/**
 * change the status of the specified thread
 * @param thread: the descriptor of thread to be insert
 * @param status: the target status to be convert
 * @return: void
 * @note: called when the system change the status of thread
 */
typedef void (*mx_conductor_chstat_t) (mx_thread_pt thread, mx_thread_status_t status);
/**
 * get the highest ready thread
 * @param: the active thread in system
 * @return: the descriptor of active thread
 * @note: scheduling algorithm need to deal with the situation that there have multi-same
 *        priority thread
 */
typedef mx_thread_pt (*mx_conductor_highest_t) (mx_thread_pt activetd);

/* the scheduling conductor definition */
typedef struct
{
    mx_conductor_insert_t insert;   // insert a thread
    mx_conductor_remove_t remove;   // remove a thread
    mx_conductor_chstat_t chstat;   // change the thread status
    mx_conductor_highest_t highest; // highest ready thread
} mx_conductor_t, *mx_conductor_pt;

extern mx_conductor_t mx_conductor;

#endif
