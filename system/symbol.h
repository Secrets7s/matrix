#ifndef __SYMBOL_H
#define __SYMBOL_H
#include "matrix.h"

/**
 * link script:
 * 
 * .symbol :
 *  {
 *      . = ALIGN(8);
 *      symbol_start = .;
 *      KEEP(*(SORT(.symbol_*)));
 *      symbol_end = .;
 *  } > xxx
 */

#define SYMBOL_CLUSTER ".symbol"

#define SYMBOL_EXPORT(symbol, level)    \
            __attribute((section(SYMBOL_CLUSTER"_"#symbol"_"#level))) static mx_void_pt var_symbol##_##level = symbol;

typedef void (*symbol_func_t) (void);

void symbol_excute (void);

#endif
