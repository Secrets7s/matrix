#ifndef __INTERRUPT_H
#define __INTERRUPT_H
#include "matrix.h"

/* the number of interrupts the system can support  */
#define MX_INTERRUPT_NUM 128

/**
 * interrupt handler definition
 * @param context: the context before being interrupt, design for schedule in interrupt
 * @return: void
 */
typedef void (*mx_interrupt_handler_t) (mx_void_pt context);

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

/* register the interrupt handler to system */
void mx_interrupt_register (mx_size_t intno, mx_interrupt_handler_t handler);

/* handle the interrupt by interrupt number */
void mx_interrupt_handle (mx_size_t intno, mx_void_pt context);

#endif
