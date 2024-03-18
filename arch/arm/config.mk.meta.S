#include "mxsetup.h"

SRCDIRS		+= $(ROOTPATH)/arch/arm/armv8   \
               $(ROOTPATH)/arch/arm/gicv3

INCDIRS     += $(ROOTPATH)/arch/arm/armv8   \
               $(ROOTPATH)/arch/arm/gicv3

#ifdef MX_USE_MMU
SRCDIRS		+= $(ROOTPATH)/arch/arm/armv8/vmsav8-64
INCDIRS		+= $(ROOTPATH)/arch/arm/armv8/vmsav8-64
#endif

IGNORES		+= $(ROOTPATH)/arch/arm/config.mk.meta.S
