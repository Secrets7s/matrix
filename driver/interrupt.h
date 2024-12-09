#ifndef __INTERRUPT_H
#define __INTERRUPT_H
#include "matrix.h"
#include "mxsetup.h"

/* the number of interrupts the system can support */
#define MX_INTERRUPT_NUM INTERRUPT_NUM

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

/**
 * function [ mx_interrupt_disable_nest ] implementation
 * @prototype: mx_usize_t mx_interrupt_disable_nest (void);
 *      @param: void
 *      @return: the interrupt state before closing the interrupt
 * @desc: disable all of the interrupts and return the interrupt state before closing the interrupt
 */
extern mx_usize_t mx_interrupt_disable_nest (void);

/**
 * function [ mx_interrupt_enable_nest ] implementation
 * @prototype: void mx_interrupt_enable_nest (mx_usize_t state);
 *      @param state: the interrupt state that the mx_interrupt_disable return
 *      @return: void
 * @desc: recover the interrupt state that before called mx_interrupt_disable
 */
extern void mx_interrupt_enable_nest (mx_usize_t state);



/**
 * interrupt handler definition
 */
typedef void (*mx_interrupt_handler_t) (mx_void_pt param);

/**
 * interrupt struct definition
 */
typedef struct
{
    char* name;
    mx_void_pt param;
    mx_interrupt_handler_t handler;
} mx_interrupt_t, *mx_interrupt_pt;

/* mark the interrupt already entried */
void mx_interrupt_enter (mx_void_pt context);
/* mark the interrupt already left, clear all flags */
void mx_interrupt_leave (void);
/* get the thread's context which has been interrupted */
mx_void_pt mx_interrupt_getcontext (void);
/* check if it is currently interrupted */
mx_bool_t mx_interrupt_isentered (void);
/* register the interrupt handler to system */
void mx_interrupt_register (char* name, mx_usize_t intno, mx_interrupt_handler_t handler, mx_void_pt param);
/* handle the interrupt by interrupt number */
void mx_interrupt_handle (mx_usize_t intno);

#endif
