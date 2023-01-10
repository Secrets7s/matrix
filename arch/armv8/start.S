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
    /* 清零 bss 节 */
    // TODO

    bl mxboot
    b .
