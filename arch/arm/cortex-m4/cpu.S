                PRESERVE8      ; fix the L6306W waring
                AREA |.text|, CODE, READONLY
/**
 * function [ mx_cpu_getid ] implementation
 * @prototype: mx_usize_t mx_cpu_getid (void)
 * @note: cortex-m4 only supprt one core
 */
mx_cpu_getid    \
                PROC
                EXPORT mx_cpu_getid
                mov r0, #0
                mov pc, lr
                ENDP

                END
