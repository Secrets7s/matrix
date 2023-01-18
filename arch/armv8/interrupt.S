.section .text, "ax"

/* synchronous exception for EL1 */
.global vector_exception
vector_exception:
    b .

/* IRQ for EL1 */
.global vector_irq
vector_irq:
    /* save context */ /* note: don't save elr_el1/spsr_el1 because interrupt nesting never be happend */
    stp x1, x0, [sp, #-16]!
    stp x3, x2, [sp, #-16]!
    stp x5, x4, [sp, #-16]!
    stp x7, x6, [sp, #-16]!
    stp x9, x8, [sp, #-16]!
    stp x11, x10, [sp, #-16]!
    stp x13, x12, [sp, #-16]!
    stp x15, x14, [sp, #-16]!
    stp x17, x16, [sp, #-16]!
    stp x19, x18, [sp, #-16]!
    stp x21, x20, [sp, #-16]!
    stp x23, x22, [sp, #-16]!
    stp x25, x24, [sp, #-16]!
    stp x27, x26, [sp, #-16]!
    stp x29, x28, [sp, #-16]!
    str x30, [sp, #-8]!

    /* handler interrupt */
    // bl mx_interrupt_disable  // ARMv8 进入中断后，自动会将 DAIF 置 1，即关闭全局中断。

    /* ack gicv3 */
    bl getICC_IAR1              // 这个函数不能多次调用，否则会导致不触发中断
    mov x28, x0
    bl setICC_EOIR1

    /* invoke interrupt distributor */
    mov x0, x28
    add x1, sp, #(30 * 8)       // the start address of context
    bl mx_interrupt_handle
    /* maybe not back if do schedule in interrupt handler */

    // bl mx_interrupt_enable   // 当前不用启动全局中断，因为 spsr_el1 中的中断掩码必然是 0, 因此当执行 eret 后，全局中断自动会打开
                                // 如果在这里打开了全局中断，会导致下面在恢复上下文时，可能被其他中断打断，造成重大事故
    /* restore context */
    ldr x30, [sp], #8
    ldp x29, x28, [sp], #16
    ldp x27, x26, [sp], #16
    ldp x25, x24, [sp], #16
    ldp x23, x22, [sp], #16
    ldp x21, x20, [sp], #16
    ldp x19, x18, [sp], #16
    ldp x17, x16, [sp], #16
    ldp x15, x14, [sp], #16
    ldp x13, x12, [sp], #16
    ldp x11, x10, [sp], #16
    ldp x9, x8, [sp], #16
    ldp x7, x6, [sp], #16
    ldp x5, x4, [sp], #16
    ldp x3, x2, [sp], #16
    ldp x1, x0, [sp], #16

    eret
/* FIQ for EL1 */
.global vector_fiq
vector_fiq:
    b .

/* disable global interrupt of cpu */
.global mx_interrupt_enable
.type mx_interrupt_enable, %function
mx_interrupt_enable:
    msr DAIFClr, #0x0F
    ret

/* enable global interrupt of cpu */
.global mx_interrupt_disable
.type mx_interrupt_disable, %function
mx_interrupt_disable:
    msr DAIFSet, #0x0F
    ret

/* irq interrupt distributer */
.global irq_trap
.type irq_trap, %function
irq_trap:
    stp x8, x30, [sp, #-16]!
    bl getICC_IAR1
    mov x8, x0
    bl mx_interrupt_handle
    mov x0, x8
    bl setICC_EOIR1
    ldp x8, x30, [sp]
    add sp, sp, #16
    ret
