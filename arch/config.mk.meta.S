#include "mxsetup.h"

SRCDIRS		+= $(PROJPATH)/arch/armv8

#ifdef MX_USE_MMU
SRCDIRS		+= $(PROJPATH)/arch/armv8/vmsav8-64
INCDIRS		+= $(PROJPATH)/arch/armv8/vmsav8-64
#endif

IGNORES     += $(PROJPATH)/arch/config.mk.meta.S
