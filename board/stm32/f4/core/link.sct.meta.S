#include "mxsetup.h"
#include "symbol.h"

LR_IROM1 0x08000000 0x00100000  {       ; load region size_region
    ER_IROM1 0x08000000 0x00100000  {   ; load address = execution address
        *.o (RESET, +First)
        ; *(InRoot$Sections)
        .ANY (+RO)
        .ANY (+XO)
    }

    /* mxboardinit symbol array */
    symbol_section_build(mxboardinit, +0)

    /* mxappinit symbol array */
    symbol_section_build(mxappinit, +0)

    /* terminal symbol array */
    symbol_section_build(terminal, +0)
    
    RW_IRAM2 0x24000000 0x00080000  {   ; RW data
        .ANY (+RW +ZI)
    }
}
