#define EXCEPTION_LR    0xFFFFFFE9
                AREA |.text|, CODE, READONLY
/**
 * thread cut-in implementation
 * @prototype: void mx_thread_switch (mx_void_pt from, mx_void_pt to);
 * FIXME: not implement the floating-point mode
 */
mx_thread_switch\
                PROC
            EXPORT mx_thread_switch
                /* save context of `from thread`, r0 and r1 need not to save */
                // self-definition region, save to stack bottom
                str r4, [r0, #-4]       ; r4
                str r5, [r0, #-8]       ; r5
                str r6, [r0, #-12]      ; r6
                str r7, [r0, #-16]      ; r7
                str r8, [r0, #-20]      ; r8
                str r9, [r0, #-24]      ; r9
                str r10, [r0, #-28]     ; r10
                str r11, [r0, #-32]     ; r11
                sub r4, sp, #32         ; reserved space for r0~r3/r12/lr/pc/xpsr (8*4=32)
                str r4, [r0, #-36]      ; sp
                mrs r4, PRIMASK
                str r4, [r0, #-40]      ; PRIMASK
                mrs r4, FAULTMASK
                str r4, [r0, #-44]      ; FAULTMASK
                mrs r4, BASEPRI
                str r4, [r0, #-48]      ; BASEPRI
                mrs r4, CONTROL
                str r4, [r0, #-52]      ; CONTROL
                // hardware auto save region, save to stack top
                mrs r4, psr
                ldr r5, =EXCEPTION_LR
                push {r4}               ; ISSUE: push {r4, lr, r5, r12} is wrong sequence, i don't know why !!
                push {lr}               ; ISSUE: push {r4, lr, r5, r12} is wrong sequence, i don't know why !!
                push {r5}               ; ISSUE: push {r4, lr, r5, r12} is wrong sequence, i don't know why !!
                push {r12}              ; ISSUE: push {r4, lr, r5, r12} is wrong sequence, i don't know why !!
                push {r3, r2, r1, r0}

                /* restore context of target thread */
                // self-definition region, from stack bottom
                ldr r4, [r1, #-4]       ; r4
                ldr r5, [r1, #-8]       ; r5
                ldr r6, [r1, #-12]      ; r6
                ldr r7, [r1, #-16]      ; r7
                ldr r8, [r1, #-20]      ; r8
                ldr r9, [r1, #-24]      ; r9
                ldr r10, [r1, #-28]     ; r10
                ldr r11, [r1, #-32]     ; r11
                ldr sp, [r1, #-36]      ; sp
                ldr r4, [r1, #-40]      ; PRIMASK
                msr PRIMASK, r4
                ldr r4, [r1, #-44]      ; FAULTMASK
                msr FAULTMASK, r4
                ldr r4, [r1, #-48]      ; BASEPRI
                msr BASEPRI, r4
                ldr r4, [r1, #-52]      ; CONTROL
                msr CONTROL, r4
                // hardware auto save region, from stack top
                ldr r3, [sp, #28]       ; xpsr
                msr psr, r3
                pop {lr, r12, r3, r2, r1, r0}   ; in practice lr need not pop
                add sp, sp, #8          ; move sp to exclude hardware auto save region
                ldr pc, [sp, #-8]
                ENDP

/**
 * thread switch in interrupt environment
 * @prototype: void mx_thread_switch_interrupt (mx_void_pt fromcontext, mx_void_pt from, mx_void_pt to);
 * FIXME: not implement the floating-point mode
 */
mx_thread_switch_interrupt\
                PROC
            EXPORT mx_thread_switch_interrupt
                /* save context of `from thread`, this part saved when interrupt entry */
                ENDP

                END
