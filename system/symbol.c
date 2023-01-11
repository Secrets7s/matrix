#include "symbol.h"

extern mx_addr_t symbol_start;
extern mx_addr_t symbol_end;

void symbol_excute ()
{
    if (&symbol_start != &symbol_end)
    {
        for (mx_addr_pt next = (mx_addr_pt)&symbol_start;
            next != (mx_addr_pt)&symbol_end; next++)
        {
            ((symbol_func_t)(*next))();
        }
    }
}
