#ifndef __MATRIX_H
#define __MATRIX_H
#include "stdtype.h"
#include "symbol.h"

/* platform */
#define PLATFORM_BIT_WIDTH 8    // sizeof(void)
#define PLATFORM_BIT_WIDTH_MASK (PLATFORM_BIT_WIDTH - 1)
#if (PLATFORM_BIT_WIDTH == 4)
#define PLATFORM_BIT_WIDTH_NUM  2
#elif (PLATFORM_BIT_WIDTH == 8)
#define PLATFORM_BIT_WIDTH_NUM  3
#else
#define PLATFORM_BIT_WIDTH_NUM  3
#endif

#define BYTE_WIDTH  8
#define BYTE_WIDTH_NUM  3
#define BYTE_WIDTH_MASK (BYTE_WIDTH - 1)

/* use assert */
#define USE_ASSERT

/* symbol auto execute */
#define SYMBOL_CLUSTER_BOARDINIT mxboardinit
#define SYMBOL_CLUSTER_APPINIT mxappinit

#define MX_BOARDINIT_EXPORT(symbol, level) SYMBOL_POINTER_EXPORT(SYMBOL_CLUSTER_BOARDINIT, symbol, level)
#define MX_APPINIT_EXPORT(symbol, level) SYMBOL_POINTER_EXPORT(SYMBOL_CLUSTER_APPINIT, symbol, level)

#endif
