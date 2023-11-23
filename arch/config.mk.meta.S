#include "mxsetup.h"

SRCDIRS		+= $(ROOTPATH)/arch/armv8

#ifdef MX_USE_MMU
SRCDIRS		+= $(ROOTPATH)/arch/armv8/vmsav8-64
INCDIRS		+= $(ROOTPATH)/arch/armv8/vmsav8-64
#endif

IGNORES		+= $(ROOTPATH)/arch/config.mk.meta.S
