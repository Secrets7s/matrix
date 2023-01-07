.section .text, "ax"

/**
 * thread cut-in implementation
 * @prototype: void mx_thread_switch (mx_void_pt from, mx_void_pt to);
 */
.global mx_thread_switch
.type mx_thread_switch, %function
mx_thread_switch:
    /* save context */
    stp x1, x0, [x0, #-8]
    sub x0, x0, #8
    stp x3, x2, [x0, #-16]!
    stp x5, x4, [x0, #-16]!
    stp x7, x6, [x0, #-16]!
    stp x9, x8, [x0, #-16]!
    stp x11, x10, [x0, #-16]!
    stp x13, x12, [x0, #-16]!
    stp x15, x14, [x0, #-16]!
    stp x17, x16, [x0, #-16]!
    stp x19, x18, [x0, #-16]!
    stp x21, x20, [x0, #-16]!
    stp x23, x22, [x0, #-16]!
    stp x25, x24, [x0, #-16]!
    stp x27, x26, [x0, #-16]!
    stp x29, x28, [x0, #-16]!
    mov x2, sp
    stp x2, x30, [x0, #-16]!
    mrs x2, nzcv
    mrs x3, daif
    orr x2, x2, x3
    mrs x3, currentel
    orr x2, x2, x3
    mrs x3, spsel
    orr x2, x2, x3
    str x2, [x0, #-8]
    /* restore context */
    ldr x0, [x1]
    sub x1, x1, #8
    ldp x3, x2, [x1, #-16]!
    ldp x5, x4, [x1, #-16]!
    ldp x7, x6, [x1, #-16]!
    ldp x9, x8, [x1, #-16]!
    ldp x11, x10, [x1, #-16]!
    ldp x13, x12, [x1, #-16]!
    ldp x15, x14, [x1, #-16]!
    ldp x17, x16, [x1, #-16]!
    ldp x19, x18, [x1, #-16]!
    ldp x21, x20, [x1, #-16]!
    ldp x23, x22, [x1, #-16]!
    ldp x25, x24, [x1, #-16]!
    ldp x27, x26, [x1, #-16]!
    ldp x29, x28, [x1, #-16]!
    ldr x30, [x1, #-24]
    msr nzcv, x30
    msr daif, x30
    msr spsel, x30
    ldr x30, [x1, #-16]
    mov sp, x30
    ldr x30, [x1, #-8]
    ret
