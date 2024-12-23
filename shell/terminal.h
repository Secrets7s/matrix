#ifndef __TERMINAL_H
#define __TERMINAL_H
#include "matrix.h"
#include "console.h"
#include "oarray.h"
#include "symbol.h"

/* the symbol cluster of terminal */
#define MX_TERMINAL_SYMBOL_CLUSTER terminal

/* terminal exit code */
#define MX_TERMINAL_EXECRET_OK 0
#define MX_TERMINAL_EXECRET_ERR 1               // unknown error
#define MX_TERMINAL_EXECRET_ERR_USAGE 2         // command usage error
#define MX_TERMINAL_EXECRET_ERR_SYNTAX 3        // shell command syntax error
#define MX_TERMINAL_EXECRET_NOVAR 126           // no memory space for variable
#define MX_TERMINAL_EXECRET_CMDNOTFOUND 127     // command not found

/**
 * register a cmd without the descriptor
 * @prototype: void mx_terminal_register (mx_string_pt, mx_terminal_callback_t);
 * @note: it's a package for `mx_terminal_cmdadd`
 */
#define mx_terminal_register(name, func) {  \
    static mx_terminal_cmd_t _i_tcmd;    \
    mx_terminal_cmdadd(&_i_tcmd, name, func); \
}

/* export a cmd */
#define MX_TERMINAL_EXPORT(cmdname, cmdfunc)  \
    static mx_terminal_cmd_t var##_##cmdfunc = {  \
        .name = cmdname,   \
        .func = cmdfunc    \
    };  \
    SYMBOL_OBJECT_EXPORT(MX_TERMINAL_SYMBOL_CLUSTER, var##_##cmdfunc, 1);

/* terminal command callback */
typedef mx_size_t (*mx_terminal_callback_t) (mx_usize_t argc, char** argv);

/* terminal code operation callback */
typedef void (*mx_terminal_code_handler_t) (mx_uint8_t ch);
typedef void (*mx_terminal_csi_handler_t) (mx_uint8_pt pch, mx_uint8_t len);

/* the descriptor of terminal cmd definition */
typedef struct
{
    char* name;
    mx_terminal_callback_t func;
    mx_oarray_node_t onode;
} mx_terminal_cmd_t, *mx_terminal_cmd_pt;

typedef struct
{
    mx_terminal_code_handler_t ptable_code_handler;
    mx_terminal_code_handler_t ctrl_code_handler;
    mx_terminal_csi_handler_t csi_code_handler;
} mx_terminal_ops_t, *mx_terminal_ops_pt;

void mx_terminal_cmdadd (mx_terminal_cmd_pt pcmd, mx_string_pt name, mx_terminal_callback_t func);
void mx_terminal_cmdremove (mx_terminal_cmd_pt pcmd);
void mx_terminal_setsilent (mx_bool_t issilent);
void mx_terminal_write (const mx_string_pt fmt, ...);
void mx_terminal_writel (const mx_string_pt fmt, ...);
mx_size_t mx_terminal_run (mx_string_pt str);

#endif
