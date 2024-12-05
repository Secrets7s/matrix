#include "mxsetup.h"

/* arm/armv8 */
#ifdef MX_ARCH_ARM_ARMV8

SRCDIRS		+= $(ROOTPATH)/arch/arm/armv8   \
               $(ROOTPATH)/arch/arm/gicv3
INCDIRS     += $(ROOTPATH)/arch/arm/armv8   \
               $(ROOTPATH)/arch/arm/gicv3

#ifdef MX_USE_MMU
SRCDIRS		+= $(ROOTPATH)/arch/arm/armv8/vmsav8-64
INCDIRS		+= $(ROOTPATH)/arch/arm/armv8/vmsav8-64
#endif

#ifdef USE_KPROCESS
SRCDIRS		+= $(ROOTPATH)/arch/arm/armv8/abi
#endif

#endif /* MX_ARCH_ARM_ARMV8 */

/* arm/cortex-m4 */
#ifdef MX_ARCH_ARM_CORTEXM4

SRCDIRS     += $(ROOTPATH)/arch/arm/cortex-m4
INCDIRS     += $(ROOTPATH)/arch/arm/cortex-m4

#endif /* MX_ARCH_ARM_CORTEXM4 */

IGNORES		+= $(ROOTPATH)/arch/arm/config.mk.meta.S
