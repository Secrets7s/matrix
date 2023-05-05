#include "mcurses.h"
#include "console.h"
#include "ansi.h"

/**
 * get terminal window size
 * @param: void
 * @return: void
 * @note: terminal return the size information, format is \033[<lines>;<column>R
 *        sample: \033[20;199R
 */
void mx_mcurses_windsize ()
{
    /* save position, move max, get position, restore position */
    console("%s", SCP CUP(999, 999) DSR RCP);
}

void mx_mcurses_insertmode (mx_bool_t state)
{
    if (state)
    {
        console(IME);
    }
    else
    {
        console(IMD);
    }
}

void mx_mcurses_cursor (mcurses_cursor state, mx_usize_t count)
{
    switch (state)
    {
    case MCURSES_CURSOR_UP:
        if (count > 1) { console(CUU(%u), count); } else { console(CUU()); }
        break;
    case MCURSES_CURSOR_DOWN:
        if (count > 1) { console(CUD(%u), count); } else { console(CUD()); }
        break;
    case MCURSES_CURSOR_LEFT:
        if (count > 1) { console(CUB(%u), count); } else { console(CUB()); }
        break;
    case MCURSES_CURSOR_RIGHT:
        if (count > 1) { console(CUF(%u), count); } else { console(CUF()); }
        break;
    case MCURSES_CURSOR_INDEX:
        /* (/r) (->) (clear end) */
        console(_CR CUF(%u) EL(), count);
        break;
    case MCURSES_CURSOR_HOME:
        console(_CR);
        break;
    case MCURSES_CURSOR_END:
        break;
    }
}