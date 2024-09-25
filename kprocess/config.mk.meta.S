#include "mxsetup.h"

#ifdef USE_KPROCESS
SRCDIRS		+= $(ROOTPATH)/kprocess
INCDIRS		+= $(ROOTPATH)/kprocess

#ifndef ELFLOADER_REL
IGNORES		+= $(ROOTPATH)/kprocess/elfloader_rel32.c
IGNORES		+= $(ROOTPATH)/kprocess/elfloader_rel64.c
#endif

#endif

IGNORES		+= $(ROOTPATH)/kprocess/config.mk.meta.S
IGNORES		+= $(ROOTPATH)/kprocess/link.lds.meta.S
