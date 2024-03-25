#ifndef __COMPILER_H
#define __COMPILER_H

/* conpiler types */

// ARM compiler 6
#if defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)
#define MX_COMPILER_TYPE_AC6
// GCC
#elif defined(__GNUC__)
#define MX_COMPILER_TYPE_GCC
// Unknown Compiler
#else
#error Please choose a compiler tool chain.
#endif

#endif
