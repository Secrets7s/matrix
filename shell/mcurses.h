#ifndef __MCURSES_H
#define __MCURSES_H
#include "matrix.h"

typedef enum
{
    MCURSES_CURSOR_UP,
    MCURSES_CURSOR_DOWN,
    MCURSES_CURSOR_LEFT,
    MCURSES_CURSOR_RIGHT,
    MCURSES_CURSOR_INDEX,
    MCURSES_CURSOR_HOME,
    MCURSES_CURSOR_END
} mcurses_cursor;

void mx_mcurses_windsize (void);
void mx_mcurses_insertmode (mx_bool_t state);
void mx_mcurses_cursor (mcurses_cursor state, mx_usize_t count);

#endif
