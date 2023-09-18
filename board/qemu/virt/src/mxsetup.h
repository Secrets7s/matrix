#define MX_USE_MMU 1

/* kernel memory space */
#define MX_KERNEL_VPOFF (0x0001000000000000UL + 0x40000000) /* va+, pa- */

/* SVMA */
#define MX_SVMA_MS_START_PA 0x40000000UL
#define MX_SVMA_MS_SIZE     0x80000
