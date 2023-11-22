#include "mxsetup.h"

SRCDIRS		+= $(PROJPATH)/memory
INCDIRS		+= $(PROJPATH)/memory

IGNORES     += $(PROJPATH)/memory/config.mk.meta.S

#ifndef MX_USE_MMU
IGNORES     += $(PROJPATH)/memory/svma.c
#endif
#ifndef ENABLE_MMALIGN
IGNORES     += $(PROJPATH)/memory/mmalign.c
#endif
#ifndef ENABLE_MMBLOCK
IGNORES     += $(PROJPATH)/memory/mmblock.c
#endif
#ifndef ENABLE_MMFLAT
IGNORES     += $(PROJPATH)/memory/mmflat.c
#endif
