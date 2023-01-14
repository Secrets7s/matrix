#ifndef __SYMBOL_H
#define __SYMBOL_H
#include "matrix.h"

#define SYMBOL_CLUSTER ".symbol"

/**
 * export the symbol to ".#cluster" section
 * @cluster: the section contain in target elf, need describe in link script
 * @symbol: the symbol need to export, it can be function or variable
 * @level: the layout level in target elf, descending order
 * @example: SYMBOL_EXPORT(init, system_init, 1) ;
 * @desc: you can execute the functions in cluster automatically, use following:
 *        symbol_auto_execute(init);
 * @note: describe in link script (just for above example):
 *        .xxxx :                             .init :                     
 *        {                                   {
 *            . = ALIGN(8);                       . = ALIGN(8);
 *            xxxx_start = .;          ---->      init_start = .;
 *            KEEP(*(SORT(.xxxx_*)));             KEEP(*(SORT(.init_*)));
 *            xxxx_end = .;                       init_end = .;
 *        } > ????                            } > ????
 */
#define _SYMBOL_EXPORT(cluster, symbol, level) \
            __attribute((section("."#cluster"_"#level))) static mx_void_pt cluster##_##symbol##_##level = symbol
#define SYMBOL_EXPORT(cluster, symbol, level) _SYMBOL_EXPORT(cluster, symbol, level)

/**
 * execute functions automatically by specified #cluster
 * @prototype: void _symbol_auto_execute (cluster);
 * @param cluster: the specified cluster section
 * @note: the symbol in the specified cluster section must be funciton type
 */
#define _symbol_auto_execute(cluster) {  \
    extern mx_addr_t cluster##_start;   \
    extern mx_addr_t cluster##_end;     \
    for (mx_addr_pt next = (mx_addr_pt)&cluster##_start;    \
         next < (mx_addr_pt)&cluster##_end; next++) {  \
        ((symbol_func_t)*next)();   \
    }   \
}
/* resolve macro not expanding problem */
#define symbol_auto_execute(cluster) _symbol_auto_execute(cluster)

#define _symbol_foreach(cluster, var, ...) { \
    extern mx_addr_t cluster##_start;   \
    extern mx_addr_t cluster##_end; \
    for (mx_addr_pt next = (mx_addr_pt)&cluster##_start;    \
         next < (mx_addr_pt)&cluster##_end; next++) {   \
        mx_void_pt var = (mx_void_pt)*next; \
        __VA_ARGS__ \
    }   \
}
#define symbol_foreach(cluster, var, ...) _symbol_foreach(cluster, var, __VA_ARGS__);

typedef void (*symbol_func_t) (void);

#endif
