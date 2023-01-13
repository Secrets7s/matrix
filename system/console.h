#ifndef __CONSOLE_H
#define __CONSOLE_H
#include "matrix.h"
#include "slist.h"

/* color */
#define CNONE        "\e[0m"    // close all attributes
#define CBLACK       "\e[0;30m"
#define CL_BLACK     "\e[1;30m"
#define CRED         "\e[0;31m"
#define CL_RED       "\e[1;31m" 
#define CGREEN       "\e[0;32m"
#define CL_GREEN     "\e[1;32m"
#define CBROWN       "\e[0;33m" 
#define CYELLOW      "\e[1;33m"
#define CBLUE        "\e[0;34m"
#define CL_BLUE      "\e[1;34m"
#define CPURPLE      "\e[0;35m"
#define CL_PURPLE    "\e[1;35m"
#define CCYAN        "\e[0;36m"
#define CL_CYAN      "\e[1;36m"
#define CGRAY        "\e[0;37m"
#define CWHITE       "\e[1;37m"
/* style */
#define CBOLD        "\e[1m"
#define CUNDERLINE   "\e[4m"
#define CBLINK       "\e[5m"
#define CREVERSE     "\e[7m"
#define CHIDE        "\e[8m"
#define CCLEAR       "\e[2J"
#define CCLRLINE     "\r\e[K" //or "\e[1K\r"
#define SCLEAR       "\033c"

/**
 * console color string
 * @prototype: char* ccolor (color, char*);
 */
#define ccolor(color, str) color str CNONE

/**
 * console style string
 * @prototype: char* cstyle (style, color, char*);
 */
#define cstyle(style, color, str) style color str CNONE

/* console callback */
typedef void (*console_putc_t) (char c);

/* console struct definition */
typedef struct
{
    const char* name;
    mx_slist_t slist;
    console_putc_t putc;
} console_t, *console_pt;

/* add a console port */
void console_add (console_pt pconsole, const char* name, console_putc_t putc);
/* add a console port and use it */
void console_addau (console_pt pconsole, char* name, console_putc_t putc);
/* get a console by name */
console_pt console_get (char* name);
/* choose a console */
mx_bool_t console_choose (char* name);
/* console log */
void console(const char *fmt, ...);

#endif
