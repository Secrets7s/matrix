#include "mxsetup.h"

#ifdef USE_SHELL

SRCDIRS     += $(ROOTPATH)/shell
INCDIRS     += $(ROOTPATH)/shell

IGNORES		+= $(ROOTPATH)/shell/config.mk.meta.S

#ifndef SHSTYLE_DEFAULT
IGNORES		+= $(ROOTPATH)/shell/shstyle_default.c
#endif

#ifndef MCURSES_DEFAULT
IGNORES		+= $(ROOTPATH)/shell/mcurses_default.c
#endif

#endif
