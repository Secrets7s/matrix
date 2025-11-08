#include "mxsetup.h"

SRCDIRS		+= $(ROOTPATH)/memory
INCDIRS		+= $(ROOTPATH)/memory

IGNORES		+= $(ROOTPATH)/memory/config.mk.meta.S

#ifndef MX_USE_MMU
IGNORES		+= $(ROOTPATH)/memory/svma.c
#endif  /* MX_USE_MMU */

#ifndef MXSETUP_USE_DEFSLOT
IGNORES		+= $(ROOTPATH)/memory/defslot.c
#endif  /* MXSETUP_USE_DEFSLOT */
