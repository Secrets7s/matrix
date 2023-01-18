.section .text.entrypoint, "ax"
.global __start
.type __start, %function
__start:
    /* 设置中断向量表 */
    ldr x0, =system_vectors
    msr vbar_el1, x0
    /* 设置栈指针 */
    msr spsel, #1
    ldr x0, =_stack_base
    mov sp, x0
    /* 清零 bss 节 */   /* FIXME: 8 字节对齐写入，效率较低 */
    ldr x0, =_bss_start
    ldr x1, =_bss_end
clean_bss_start:
    cmp x0, x1
    blt clean_bss
    b clean_bss_end
clean_bss:
    str xzr, [x0], #8
    b clean_bss_start
clean_bss_end:
    bl mxboot
    b .
