#include "mxsetup.h"

SRCDIRS     += $(PROJPATH)/task
INCDIRS     += $(PROJPATH)/task

IGNORES     += $(PROJPATH)/task/config.mk.meta.S

#ifndef CONDUCTOR_DEFAULT
IGNORES     += $(PROJPATH)/task/conductor_default.c
#endif
