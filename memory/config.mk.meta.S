#include "mxsetup.h"

SRCDIRS		+= $(ROOTPATH)/memory
INCDIRS		+= $(ROOTPATH)/memory

IGNORES		+= $(ROOTPATH)/memory/config.mk.meta.S

#ifndef MX_USE_MMU
IGNORES		+= $(ROOTPATH)/memory/svma.c
#endif
#ifndef ENABLE_MMALIGN
IGNORES		+= $(ROOTPATH)/memory/mmalign.c
#endif
#ifndef ENABLE_MMBLOCK
IGNORES		+= $(ROOTPATH)/memory/mmblock.c
#endif
#ifndef ENABLE_MMFLAT
IGNORES		+= $(ROOTPATH)/memory/mmflat.c
#endif
