#define LOCKED 1
#define UNLOCK 0

               PRESERVE8      ; fix the L6306W waring
               AREA |.text|, CODE, READONLY
/**
 * lock the specified atomic lock
 * @prototype: mx_bool_t mx_atom_lock (mx_atom_pt patom, mx_void_pt owner);
 */
mx_atom_lock\
                PROC
                EXPORT mx_atom_lock
                IMPORT mx_interrupt_disable
                IMPORT mx_interrupt_enable
                push {lr, r4, r3, r2, r1}
                mov r4, r0                  ; move the `patom` to r4
                bl mx_interrupt_disable     ; this function return `isen` to r0
                pop {r1}                    ; r1 is modify in `mx_interrupt_disable`, ISSUE: why `mx_interrupt_disable` is not save r1 if this function use it ?
                /* check whether the atom is locked */
                ldrex r2, [r4]
                cbnz r2, lock_fail          ; if r2 != 0 than return mx_false
                /* try get lock */
                mov r2, #LOCKED
                strex r3, r2, [r4]          ; mark locked, if r3 != 0 than return mx_false
                cbnz r3, lock_fail
                str r1, [r4, #4]            ; set owner
                mov r2, #1                  ; return mx_true
                b lock_exit
lock_fail
                mov r2, #0                  ; return mx_false
lock_exit
                bl mx_interrupt_enable      ; r0 is `isen`
                mov r0, r2                  ; restore the return value
                pop {r4, r3, r2}
                pop {pc}
                ENDP

/**
 * unlock the specified atomic lock
 * @prototype: void mx_atom_unlock (mx_atom_pt patom, mx_void_pt owner);
 */
mx_atom_unlock\
                PROC
                EXPORT mx_atom_unlock
                IMPORT mx_interrupt_disable
                IMPORT mx_interrupt_enable
                push {lr, r4, r3, r2, r1}
                mov r4, r0                  ; move the `patom` to r4
                bl mx_interrupt_disable     ; this function return `isen` to r0, this function also modify r1
                pop {r1}
                /* check whether the atom is locked */
                ldrex r2, [r4]
                cbz r2, unlock_exit         ; if r2 == 0 than return
                /* check owner */
                ldr r3, [r4, #4]            ; mov owner to r3
                cmp r3, r1                  ; if owner != atom.owner than return else unlock
                bne unlock_exit
                /* unlock */
                mov r2, #UNLOCK
                strex r3, r2, [r4]
unlock_exit
                bl mx_interrupt_enable      ; r0 is `isen`
                pop {r4, r3, r2}
                pop {pc}
                ENDP

                END

/**
 * note: ldrex and strex instructions can ensure that mutually exclusive access variable between THREAD and HANDLER mode of CPU,
 *       we needn't care about `mx_thread_switch` because function can't be split in such a non-interrupt context switch scenario.
 *       Please see `questions.md` for more information about ldrex and strex instructions.
 */
