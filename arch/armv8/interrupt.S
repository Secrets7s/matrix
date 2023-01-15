.section .text, "ax"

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
