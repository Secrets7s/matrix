               PRESERVE8      ; fix the L6306W waring
               AREA |.text|, CODE, READONLY
/**
 * initialize the specified atom
 * @prototype: void mx_atom_init (mx_atom_pt patom);
 */
mx_atom_init\
                PROC
                EXPORT mx_atom_init
                push {r2}
                ldrex r2, [r0]      ; the value of [r0] is useless
                mov r2, #0
                str r2, [r0, #4]
                pop {r2}
                mov pc, lr
                ENDP

/**
 * lock the specified atomic lock
 * @prototype: mx_bool_t mx_atom_lock (mx_atom_pt patom, mx_void_pt owner);
 */
mx_atom_lock\
                PROC
                EXPORT mx_atom_lock
                push {r2}
                /* try to write r1(any value all ok) to [r0] */
                strex r2, r1, [r0]  ; the value of [r0] is useless
                /* check whether the operation is success, if success means that get lock */
                cmp r2, #1          ; r1 == 1, means write operation failed
                beq lock_fail
                /* set owner */
                str r1, [r0, #4]
                mov r0, #1
                b lock_exit
lock_fail
                mov r0, #0
lock_exit
                pop {r2}
                mov pc, lr
                ENDP

/**
 * unlock the specified atomic lock
 * @prototype: void mx_atom_unlock (mx_atom_pt patom, mx_void_pt owner);
 */
mx_atom_unlock\
                PROC
                EXPORT mx_atom_unlock
                push {r2}
                /* check owner */
                ldr r2, [r0, #4]
                cmp r2, r1
                bne unlock_exit
                /* do unlock */
                ldrex r2, [r0]      ; the value of [r0] is useless
unlock_exit                
                pop {r2}
                mov pc, lr
                ENDP

                END
