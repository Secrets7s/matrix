#include "mxsetup.h"

SRCDIRS     += $(ROOTPATH)/task
INCDIRS     += $(ROOTPATH)/task

IGNORES		+= $(ROOTPATH)/task/config.mk.meta.S

#ifndef CONDUCTOR_DEFAULT
IGNORES		+= $(ROOTPATH)/task/conductor_default.c
#endif
