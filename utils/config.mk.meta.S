#include "mxsetup.h"

SRCDIRS		+= $(ROOTPATH)/utils
INCDIRS		+= $(ROOTPATH)/utils

IGNORES		+= $(ROOTPATH)/utils/config.mk.meta.S

#ifndef MXSETUP_USE_BITMAP
IGNORES		+= $(ROOTPATH)/utils/bitmap.c
#endif  /* MXSETUP_USE_BITMAP */
