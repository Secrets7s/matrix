#include "mxsetup.h"

#ifdef USE_SHELL

SRCDIRS     += $(PROJPATH)/shell
INCDIRS     += $(PROJPATH)/shell

IGNORES     += $(PROJPATH)/shell/config.mk.meta.S

#ifndef SHSTYLE_DEFAULT
IGNORES     += $(PROJPATH)/shell/shstyle_default.c
#endif

#ifndef MCURSES_DEFAULT
IGNORES     += $(PROJPATH)/shell/mcurses_default.c
#endif

#endif
