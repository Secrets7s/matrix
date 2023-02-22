#define LOCKED 0xDF
#define UNLOCK 0x00

.section .text, "ax"

/**
 * initialize the specified atom
 * @prototype: void mx_atom_init (mx_atom_pt patom);
 */
.global mx_atom_init
.type mx_atom_init, "function"
mx_atom_init:
    stp xzr, xzr, [x0]
    ret

/**
 * lock the specified atomic lock
 * @prototype: mx_bool_t mx_atom_lock (mx_atom_pt patom, mx_void_pt owner);
 */
.global mx_atom_lock
.type mx_atom_lock, "function"
mx_atom_lock:
    stp x3, x2, [sp, #-16]!
    stp x5, x4, [sp, #-16]!

    mov x3, #LOCKED
    swp x3, x2, [x0]
    cbnz x2, 1f
    /* set owner */
    str x1, [x0, #8]
    mov x0, #0x01
    b 2f
1:
    mov x0, #0x00
2:
    ldp x5, x4, [sp], #16
    ldp x3, x2, [sp], #16
    ret

/**
 * unlock the specified atomic lock
 * @prototype: void mx_atom_unlock (mx_atom_pt patom, mx_void_pt owner);
 */
.global mx_atom_unlock
.type mx_atom_unlock, "function"
mx_atom_unlock:
    stp x3, x2, [sp, #-16]!

    mov x3, #LOCKED
    swp x3, x2, [x0]
    cbz x2, 1f
    /* check owner */
    ldr x3, [x0, #8]
    cmp x1, x3
    beq 1f
    b 2f
1:
    /* set atom.flag = 0 */
    str xzr, [x0]
2:
    ldp x3, x2, [sp], #16
    ret
