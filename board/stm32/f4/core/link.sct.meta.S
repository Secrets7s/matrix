#include "mxsetup.h"
#include "symbol.h"

LR_IROM1 0x08000000 0x00100000  {       /* load region size_region */
    ER_IROM1 0x08000000 0x00100000  {   /* load address = execution address */
        *.o (RESET, +First)
        .ANY (+RO)
        .ANY (+XO)
    }

    /* mxboardinit symbol array */
    symbol_section_build(mxboardinit, +0)

    /* mxappinit symbol array */
    symbol_section_build(mxappinit, +0)

    /* terminal symbol array */
    symbol_section_build(terminal, +0)
    
    RW_IRAM1 0x20000000 0x00020000  {   /* RW data, load address != execution address */
        .ANY (+RW +ZI)
    }

    /* The purpose of placing it separately is to facilitate copying.data data into RAM
       Otherwise STACK will get mixed up with .data, and can't separate them by Image$$RW_IRAM1$$RW$$Base and Image$$RW_IRAM1$$RW$$Limit */
    RW_IRAM2 +0 {                       /* STACK, load address != execution address */
        .ANY (STACK, +First)
    }
}
