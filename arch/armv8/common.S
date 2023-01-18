#define MPIDR_EL1_AFF1_LSB  8
#define MPIDR_EL1_AFF0_LSB  0
#define MPIDR_EL1_AFF_WIDTH 8

    .global GetCPUID
    .type GetCPUID, "function"
    .cfi_startproc
GetCPUID:

    mrs x0, MIDR_EL1
    ubfx    x0, x0, #4, #12 // extract PartNum
    cmp x0, #0xD0F          // AEMv8-A FVP
    b.eq Others    
    cmp x0, #0xD05          // Cortex-A55
    b.eq DynamIQ
    cmp x0, #0xD06          // Cortex-A65
    b.eq DynamIQ
    cmp x0, #0xD0A          // Cortex-A75 or higher
    b.pl DynamIQ
    b Others
DynamIQ:
    mrs x0, MPIDR_EL1
    ubfx    x0, x0, #MPIDR_EL1_AFF1_LSB, #MPIDR_EL1_AFF_WIDTH
    ret

Others:
    mrs x0, MPIDR_EL1
    ubfx    x1, x0, #MPIDR_EL1_AFF0_LSB, #MPIDR_EL1_AFF_WIDTH
    ubfx    x2, x0, #MPIDR_EL1_AFF1_LSB, #MPIDR_EL1_AFF_WIDTH
    add     x0, x1, x2, LSL #2
    ret
    .cfi_endproc

    .global GetAffinity
    .type GetAffinity, "function"
    .cfi_startproc
GetAffinity:

    mrs x0, MPIDR_EL1
    ubfx x1, x0, #32, #8
    bfi  w0, w1, #24, #8
    ret
    .cfi_endproc