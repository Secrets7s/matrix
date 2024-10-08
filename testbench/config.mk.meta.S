#include "mxsetup.h"

#ifdef USE_TESTBENCH

#ifdef USE_KPROCESS_TB
SRCDIRS     += $(ROOTPATH)/testbench/kprocess
INCDIRS     += $(ROOTPATH)/testbench/kprocess
#endif

#ifdef USE_MUTEX_TB
SRCDIRS     += $(ROOTPATH)/testbench/mutex
INCDIRS     += $(ROOTPATH)/testbench/mutex
#endif

#endif

IGNORES		+= $(ROOTPATH)/shell/config.mk.meta.S
