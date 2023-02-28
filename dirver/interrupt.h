#ifndef __INTERRUPT_H
#define __INTERRUPT_H
#include "matrix.h"

/* the number of interrupts the system can support */
#define MX_INTERRUPT_NUM 128

/**
 * interrupt handler definition
 * @return: void
 */
typedef void (*mx_interrupt_handler_t) (void);

/**
 * function [ mx_interrupt_disable ] implementation
 * @prototype: void mx_interrupt_disable (void);
 *      @param: void
 *      @return: void
 * @desc: disable all of the interrupts
 */
extern void mx_interrupt_disable (void);

/**
 * function [ mx_interrupt_enable ] implementation
 * @prototype: void mx_interrupt_enable (void);
 *      @param: void
 *      @return: void
 * @desc: enable all of the interrupts
 */
extern void mx_interrupt_enable (void);

/* mark the interrupt already entried */
void mx_interrupt_enter (mx_void_pt context);
/* mark the interrupt already left, clear all flags */
void mx_interrupt_leave (void);
/* get the thread's context which has been interrupted */
mx_void_pt mx_interrupt_getcontext ();
mx_bool_t mx_interrupt_isentered ();
/* register the interrupt handler to system */
void mx_interrupt_register (mx_usize_t intno, mx_interrupt_handler_t handler);
/* handle the interrupt by interrupt number */
void mx_interrupt_handle (mx_usize_t intno);

#endif
