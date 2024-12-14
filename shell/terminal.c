#include <stdarg.h>
#include "terminal.h"
#include "general.h"
#include "mmblock.h"
#include "mstring.h"
#include "shstyle.h"
#include "mcurses.h"
#include "thread.h"
#include "device.h"
#include "assert.h"
#include "carray.h"
#include "mxsetup.h"
#include "conductor.h"
#include "ansi.h"

#define CMDLEN TERMINAL_CMDLEN
#define HISLEN TERMINAL_HISLEN
#define SHELL_STACK_SIZE TERMINAL_STACK_SIZE

#define VAR_NAMELEN 10
#define VAR_VALUELEN 128
#define VAR_COUNT 16

typedef enum
{
    MX_TERMINAL_STATE_INPUTING = 0, // wating for key input
    MX_TERMINAL_STATE_WRITING,      // printing to the terminal
    MX_TERMINAL_STATE_READING       // called the terminal_read() and wait key input
} mx_terminal_state_t;

typedef struct
{
    mx_uint8_t c;
    mx_carray_node_t node;
} ch_t, *ch_pt;

typedef struct
{
    char cmd[CMDLEN + 1];
    mx_carray_node_t node;
} his_cmd_t, *his_cmd_pt;

typedef struct
{
    char name[VAR_NAMELEN];  // >= 2
    mx_uint8_t value[VAR_VALUELEN]; // >= 4
    mx_carray_node_t node;
} var_t, *var_pt;

static struct
{
    mx_oarray_t cmds;
    volatile mx_terminal_state_t state; // the state of terminal for print
    mx_terminal_ops_pt ops;
    struct
    {
        mx_carray_t cs;             // char(s)
        mx_mmblock_t pool;          // free char(s) memory pool
        mx_carray_node_pt cursor;   // the cursor position, if it is `mx_null` means that in first
        ch_t buf[CMDLEN];
    } input;
    struct
    {
        mx_carray_t cmds;
        mx_carray_node_pt pointer;  // current history entry
        mx_mmblock_t pool;          // free history command string pool
        his_cmd_t buf[HISLEN];
    } history;
    struct
    {
        mx_carray_t vars;
        mx_mmblock_t pool;
        var_t buf[VAR_COUNT];
    } variable;
    struct
    {
        mx_bool_t silent;           // mx_true means that don't print on terminal but save the data to buffer
        mx_bool_t lastcwl;          // record whether called mx_terminal_writel or end with `ENDL` last time in shell thread
        mx_usize_t wp;              // buffer write pointer
        char buf[MX_DEFAULT_CONSOLE_BUFSIZE];   // stdout buffer for record terminal output in shell thread
    } stdout;
} terminal;

/* shell thread */
static mx_thread_t shelltd;
static mx_align_cpu mx_uint8_t shellstk[SHELL_STACK_SIZE];

/* cmd string buffer for internal use, it's a temporary */
static mx_uint8_t cmd_strbuf[CMDLEN + 1];

/* function declear */
static void ptable_code_handler (mx_uint8_t ch);

/* ansi csi capture */
static struct
{
#define CSI_BUF_SIZE 16     // csi receive buffer size
#define CSI_CAP_TIMEOUT 18  // csi capture timeout (ms)
    mx_bool_t isesc;        // is esc code, '\e'
    mx_bool_t iscsi;        // is csi code, '['
    mx_uint8_t wpointer;    // the write pointer of buffer
    mx_uint8_t buf[CSI_BUF_SIZE];
} csicap = {
    .isesc = mx_false,
    .iscsi = mx_false,
    .wpointer = 0
};

void mx_terminal_cmdadd (mx_terminal_cmd_pt pcmd, mx_string_pt name, mx_terminal_callback_t func)
{
    assert_true(pcmd != mx_null);
    assert_true(name != mx_null && name[0] != '\0');
    assert_true(func != mx_null);
    pcmd->name = name;
    pcmd->func = func;
    mx_oarray_node_init(&pcmd->onode, name[0]);
    mx_oarray_add(&terminal.cmds, &pcmd->onode);
}

void mx_terminal_cmdremove (mx_terminal_cmd_pt pcmd)
{
    assert_true(pcmd != mx_null);
    mx_oarray_remove(&pcmd->onode);
}

/**
 * @note: this function only effect terminal_write(l) which called in shell thread
 */
void mx_terminal_setsilent (mx_bool_t issilent)
{
    terminal.stdout.silent = issilent;
}

mx_inline static void stdout_reset ()
{
    terminal.stdout.wp = 0;
    terminal.stdout.lastcwl = mx_false;
}

/* @note: this function will preappend ' ' if last write with 'newline' end automatically,
          and the `ENDL` which is not in the start or end of the string, we use ' ' replace */
mx_inline static void stdout_buf_append (mx_string_pt str)
{
    /* preappend ' ' automatically */
    if (terminal.stdout.lastcwl)
    {
        if (terminal.stdout.wp < MX_DEFAULT_CONSOLE_BUFSIZE - 1)
        {
            terminal.stdout.buf[terminal.stdout.wp++] = ' ';
        }
        else
        {
            terminal.stdout.buf[MX_DEFAULT_CONSOLE_BUFSIZE - 1] = '\0';
            return;
        }
    }
    /* delete spaces */
    mx_str_foreachi(str, pc, i, {
        if (terminal.stdout.wp < MX_DEFAULT_CONSOLE_BUFSIZE - 1)
        {
            if (str[i] == '\r' && str[i + 1] == '\n')
            {
                if (str[i + 2] != '\0')
                {
                    terminal.stdout.buf[terminal.stdout.wp++] = ' ';
                    i ++;
                }
                else
                {
                    terminal.stdout.buf[terminal.stdout.wp] = '\0'; // terminal.stdout.wp needn't increase
                    /* mark contain `ENDL` last time */
                    terminal.stdout.lastcwl = mx_true;
                    return;
                }
            }
            else if (str[i] == '\n')
            {
                if (str[i + 1] != '\0')
                {
                    terminal.stdout.buf[terminal.stdout.wp++] = ' ';
                }
                else
                {
                    terminal.stdout.buf[terminal.stdout.wp] = '\0'; // terminal.stdout.wp needn't increase
                    /* mark contain `ENDL` last time */
                    terminal.stdout.lastcwl = mx_true;
                    return;
                }
            }
            else
            {
                terminal.stdout.buf[terminal.stdout.wp++] = str[i];
            }
        }
        else
        {
            break;
        }
    });
    terminal.stdout.buf[terminal.stdout.wp] = '\0'; // terminal.stdout.wp needn't increase
    /* mark no `ENDL` in the end */
    terminal.stdout.lastcwl = mx_false;
}

void mx_terminal_write (const mx_string_pt fmt, ...)
{
    va_list args;
    char outbuf[MX_DEFAULT_CONSOLE_BUFSIZE];
    /* generate format string, the (bufsize - 1) is for '\0' */
    va_start(args, fmt);
    mx_vsnprintf(outbuf, MX_DEFAULT_CONSOLE_BUFSIZE, fmt, args);
    va_end(args);
    /* copy data to stdout when current thread is shell */
    if (mx_conductor_active() == &shelltd && terminal.stdout.silent == mx_true)
    {
        stdout_buf_append(outbuf);
    }
    else
    {
        /* do print */
        if (terminal.state != MX_TERMINAL_STATE_WRITING)
        {
            terminal.state = MX_TERMINAL_STATE_WRITING;
            mx_mcurses_newline();
            mx_shstyle_change(MX_SHSTYLE_MODE_NONE);
        }
        console_puts(outbuf);
    }
}

void mx_terminal_writel (const mx_string_pt fmt, ...)
{
    va_list args;
    char outbuf[MX_DEFAULT_CONSOLE_BUFSIZE];    // index(bufsize-1) = '\0', it can be write to '\r', and need append '\0' at last
    /* generate format string, the (bufsize - 1) is for '\0' */
    va_start(args, fmt);
#ifdef CONSOLE_NEWLINE_SPECIAL
    mx_usize_t len = mx_vsnprintf(outbuf, MX_DEFAULT_CONSOLE_BUFSIZE - 2, fmt, args);
#else
    mx_usize_t len = mx_vsnprintf(outbuf, MX_DEFAULT_CONSOLE_BUFSIZE - 1, fmt, args);
#endif
    va_end(args);
    /* add new line */
#ifdef CONSOLE_NEWLINE_SPECIAL
        if (len > MX_DEFAULT_CONSOLE_BUFSIZE - 3)   // outbuf[len] = '\0'
        {
            len = MX_DEFAULT_CONSOLE_BUFSIZE - 3;
        }
        outbuf[len++] = '\r';
        outbuf[len++] = '\n';
        outbuf[len++] = '\0';
#else
        if (len > MX_DEFAULT_CONSOLE_BUFSIZE - 2)   // outbuf[len] = '\0'
        {
            len = MX_DEFAULT_CONSOLE_BUFSIZE - 2;
        }
        outbuf[len++] = '\n';
        outbuf[len++] = '\0';
#endif
    /* copy data to stdout when current thread is shell */
    if (mx_conductor_active() == &shelltd && terminal.stdout.silent == mx_true)
    {
        stdout_buf_append(outbuf);
    }
    else
    {
        if (terminal.state != MX_TERMINAL_STATE_WRITING)
        {
            terminal.state = MX_TERMINAL_STATE_WRITING;
            mx_mcurses_newline();
            mx_shstyle_change(MX_SHSTYLE_MODE_NONE);
        }
        console_puts(outbuf);
    }
}

mx_inline static void input_string_clear ()
{
    /* the node needn't be initialize, because of it will be init when printable char insert */
    mx_carray_init(&terminal.input.cs);
    terminal.input.cursor = mx_null;
    mx_mmblock_freeall(&terminal.input.pool);
}

/* get the input string from `cs` */
mx_inline static mx_string_pt input_string_fetch ()
{
    mx_uint8_t i = 0;
    cmd_strbuf[0] = '\0';
    mx_carray_foreach(&terminal.input.cs, chnode, {
        ch_pt chr = container(chnode, ch_t, node);
        cmd_strbuf[i++] = chr->c;
    });
    cmd_strbuf[i] = '\0';
    return cmd_strbuf;
}

/* get the input string from `cs`, then put it to history buffer
   attention that this function return a string address which is in the history buffer */
mx_inline static mx_string_pt input_string_fetch_record ()
{
    mx_string_pt ret = mx_null;

    /* check whether the input buffer has data */
    if (mx_carray_count(&terminal.input.cs) > 0)
    {
        /* allocate a history buffer */
        his_cmd_pt hiscmd = (his_cmd_pt)mx_mmblock_alloc(&terminal.history.pool);
        if (hiscmd == mx_null)
        {
            mx_carray_node_pt lastnode = mx_carray_lastnode(&terminal.history.cmds);
            mx_carray_remove(lastnode);
            hiscmd = container(lastnode, his_cmd_t, node);
        }
        hiscmd->cmd[0] = '\0';
        /* copy data to history buffer */
        ch_pt chr;
        mx_uint8_t i = 0;
        mx_carray_foreach(&terminal.input.cs, chnode, {
            chr = container(chnode, ch_t, node);
            hiscmd->cmd[i++] = chr->c;
        });
        hiscmd->cmd[i] = '\0';
        mx_carray_preppend(&terminal.history.cmds, &hiscmd->node);
        /* deduplication */
        mx_carray_node_pt nhiscmd_node = mx_carray_node_next(&hiscmd->node);
        if (&hiscmd->node != nhiscmd_node)
        {
            his_cmd_pt nhiscmd = container(nhiscmd_node, his_cmd_t, node);
            if (mx_strcmp(hiscmd->cmd, nhiscmd->cmd) == 0)
            {
                mx_carray_remove(nhiscmd_node);
                mx_mmblock_free(&terminal.history.pool, nhiscmd);
            }
        }
        ret = hiscmd->cmd;
    }
    return ret;
}

/* get all of string after cursor */
mx_inline static mx_string_pt input_string_after_cursor ()
{
    cmd_strbuf[0] = '\0';
    if (mx_carray_count(&terminal.input.cs) > 0)
    {
        mx_carray_node_pt next;
        if (terminal.input.cursor == mx_null)
        {
            next = mx_carray_firstnode(&terminal.input.cs);
        }
        else
        {
            next = mx_carray_node_islast(terminal.input.cursor) ? mx_null : mx_carray_node_next(terminal.input.cursor);
        }
        if (next != mx_null)
        {
            mx_usize_t i;
            for (i = 0; !mx_carray_node_islast(next); i++)
            {
                ch_pt chr = container(next, ch_t, node);
                cmd_strbuf[i] = chr->c;
                next = mx_carray_node_next(next);
            }
            cmd_strbuf[i] = container(next, ch_t, node)->c;
            cmd_strbuf[i + 1] = '\0';
        }
    }
    return cmd_strbuf;
}

mx_inline static void history_view (mx_bool_t isup)
{
    mx_bool_t isaval = mx_false;
    if (mx_carray_count(&terminal.history.cmds) != 0)
    {
        if (terminal.history.pointer == mx_null)
        {
            if (isup)
            {
                terminal.history.pointer = mx_carray_firstnode(&terminal.history.cmds);
                isaval = mx_true;
            }
        }
        else
        {
            if (isup && mx_carray_node_islast(terminal.history.pointer) == mx_false)
            {
                terminal.history.pointer = mx_carray_node_next(terminal.history.pointer);
                isaval = mx_true;
            }
            else if (isup == mx_false && mx_carray_node_isfirst(terminal.history.pointer) == mx_false)
            {
                terminal.history.pointer = mx_carray_node_prev(terminal.history.pointer);
                isaval = mx_true;
            }
        }
        /* check whether a history entry has been selected */
        if (isaval)
        {
            his_cmd_pt cmd = container(terminal.history.pointer, his_cmd_t, node);
            /* clear the input buffer of terminal */
            mx_mcurses_clearline();
            mx_shstyle_drawhead();
            /* clear input string and put new string */
            input_string_clear();
            for (mx_size_t i = 0; i < mx_strlen(cmd->cmd); i++)
            {
                ptable_code_handler((mx_uint8_t)cmd->cmd[i]);
            }
        }
    }
}

mx_inline static void history_reset ()
{
    terminal.history.pointer = mx_null;
}

mx_inline static mx_bool_t cursor_moveleft ()
{
    mx_bool_t ret = mx_false;
    if (terminal.input.cursor != mx_null)
    {
        if (mx_carray_node_isfirst(terminal.input.cursor))
        {
            terminal.input.cursor = mx_null;
        }
        else
        {
            terminal.input.cursor = mx_carray_node_prev(terminal.input.cursor);
        }
        ret = mx_true;
    }
    return ret;
}

mx_inline static mx_bool_t cursor_moveright ()
{
    mx_bool_t ret = mx_false;
    if (terminal.input.cursor == mx_null)
    {
        if (mx_carray_count(&terminal.input.cs) == 0)
        {
            ret = mx_false;
        }
        else
        {
            terminal.input.cursor = mx_carray_firstnode(&terminal.input.cs);
            ret = mx_true;
        }
    }
    else
    {
        if (!mx_carray_node_islast(terminal.input.cursor))
        {
            terminal.input.cursor = mx_carray_node_next(terminal.input.cursor);
            ret = mx_true;
        }
    }
    return ret;
}

/* 0 S 1 S 2 S 3 */
mx_inline static mx_size_t cursor_index ()
{
    mx_size_t ret = 0;
    if (terminal.input.cursor != mx_null)
    {
        ret = mx_carray_index(terminal.input.cursor) + 1;
    }
    return ret;
}

mx_inline static mx_bool_t cursor_backspace ()
{
    mx_bool_t ret = mx_false;
    if (terminal.input.cursor != mx_null)
    {
        mx_carray_node_pt tmp = terminal.input.cursor;
        terminal.input.cursor = mx_carray_node_isfirst(terminal.input.cursor) ? mx_null : mx_carray_node_prev(terminal.input.cursor);
        mx_carray_remove(tmp);
        ret = mx_true;
    }
    return ret;
}

mx_inline static void input_reset ()
{
    mx_carray_init(&terminal.input.cs);
    terminal.input.cursor = mx_null;
    mx_mmblock_freeall(&terminal.input.pool);
}

/* resume the interrupted state if need */
mx_inline static void input_mode_resume ()
{
    if (terminal.state !=  MX_TERMINAL_STATE_INPUTING)
    {
        /* update state */
        terminal.state = MX_TERMINAL_STATE_INPUTING;
        /* resume */
        mx_mcurses_newline();
        mx_shstyle_drawhead();
        mx_string_pt istr = input_string_fetch();
        if (!mx_strisempt(istr))
        {
            mx_shstyle_change(MX_SHSTYLE_MODE_CONTENT);
            console_puts(istr);
            /* recover the position of cursor */
            mx_mcurses_move(MX_MCURSES_DIRECTION_LEFT,
                            mx_carray_count(&terminal.input.cs) - cursor_index());
        }
    }
}

static mx_bool_t cmd_syntax_isvar (mx_string_pt str)
{
    mx_bool_t ret = mx_false;
    if (ISALPHA(str[0]) || str[0] == '_')   // first [A-Za-z_]
    {
        ret = mx_true;
        mx_str_foreach(str, pc, {
            if (!ISALPHA(*pc) && *pc != '_' && !ISNUMBER(*pc))    // others [A-Za-z0-9_]*
            {
                ret = mx_false;
                break;
            }
        });
    }
    return ret;
}

mx_size_t mx_terminal_run (mx_string_pt str)
{
    mx_size_t ret = MX_TERMINAL_EXECRET_CMDNOTFOUND;
    /* split the command */
    mx_size_t argc = mx_strsplitc(str, ' ', mx_null);
    char* argv[argc];
    mx_strsplitc(str, ' ', argv);
    /* match the command */
    mx_oarray_foreach(&terminal.cmds, onode, {
        mx_terminal_cmd_pt cmd = container(onode, mx_terminal_cmd_t, onode);
        if (mx_strcmp(cmd->name, argv[0]) == 0)
        {
            ret = ((mx_terminal_callback_t)cmd->func)(argc, argv);
            break;
        }
    });
    return ret;
}

static mx_uint8_pt variable_search (mx_string_pt name)
{
    mx_uint8_pt ret = mx_null;
    mx_carray_foreach(&terminal.variable.vars, varnode, {
        var_pt var = container(varnode, var_t, node);
        if (mx_strcmp(var->name, name) == 0)
        {
            ret = var->value;
            break;
        }
    });
    return ret;
}

typedef struct
{
    mx_int16_t first;
    mx_int16_t last;
} str_idx_t;

/* null 为错误，空字符串是正确的 */
static mx_string_pt paraser (mx_string_pt str, char* strbuf, mx_size_t len)
{
    mx_size_t i;
    mx_size_t bufidx = 0;
    char nextbuf[len];

    strbuf[(len - 1)] = '\0';
    for (i = 0; str[i] != '\0'; i++)
    {
        if (str[i] == '\"')
        {
            mx_size_t nextci = i + 1;
            mx_size_t lastidx = mx_strcib(&str[nextci], '\"');
            if (lastidx != -1)
            {
                i = nextci + lastidx;    // 外面的大循环直接跳过 "" 内部的内容
                str[nextci + lastidx] = '\0';
                mx_string_pt ostr = paraser(&str[nextci], nextbuf, len);  // 解析嵌套内容
                if (ostr != mx_null)
                {
                    /* 将输出的字符串复制到 strbuf 中 */
                    mx_str_foreach(ostr, pc, {
                        if (bufidx < (len - 1))   // 最后一个留给 \0
                        {
                            strbuf[bufidx++] = *pc;
                        } else { break; }   // 这里不 return 是为了执行后续可能存在的命令，而命令结果报不保存无所谓
                    });
                } else { return mx_null; }  // syntax error
            } else { return mx_null; }      // syntax error
        }
        else if (str[i] == '\'')
        {
            mx_size_t nextci = i + 1;
            mx_size_t lastidx = mx_strcib(&str[nextci], '\'');
            if (lastidx != -1)
            {
                i = nextci + lastidx;    // 外面的大循环直接跳过 '' 内部的内容
                str[nextci + lastidx] = '\0';
                mx_str_foreach(&str[nextci], pc, {
                    if (bufidx < (len - 1))   // 最后一个留给 \0
                    {
                        strbuf[bufidx++] = *pc;
                    } else { break; }   // 这里不 return 是为了执行后续可能存在的命令，而命令结果报不保存无所谓
                });
            } else { return mx_null; }      // syntax error
        }
        else if (str[i] == '$')
        {
            mx_size_t nextci = i + 1;
            if (str[nextci] == '{') // ${var}
            {
                mx_size_t next2ci = nextci + 1;
                mx_size_t lastidx = mx_strci(&str[next2ci], '}');   // 由于 {} 中间不会包含语句块，因此这样做是没问题的，但是 $() 就不能这样做了
                if (lastidx != -1)
                {
                    i = next2ci + lastidx;    // 外面的大循环直接跳过 ${} 内部的内容
                    str[next2ci + lastidx] = '\0';
                    /* 验证 {} 内的是否为变量格式 */
                    if (cmd_syntax_isvar(&str[next2ci]))
                    {
                        mx_uint8_pt value = variable_search(&str[next2ci]);
                        if (value != mx_null)
                        {
                            mx_str_foreach(value, pc, {
                                if (bufidx < (len - 1))   // 最后一个留给 \0
                                {
                                    strbuf[bufidx++] = *pc;
                                } else { break; }   // 这里不 return 是为了执行后续可能存在的命令，而命令结果报不保存无所谓
                            });
                        }   // 变量不能存在也没关系，当它为空字符
                    } else { return mx_null; }      // syntax error
                } else { return mx_null; }      // syntax error
            }
            else if (str[nextci] == '?')    // $?
            {
                i = nextci;     // 外面的大循环直接跳过 $? 的部分
                mx_uint8_pt value = variable_search("?");
                mx_str_foreach(value, pc, {
                    if (bufidx < (len - 1))   // 最后一个留给 \0
                    {
                        strbuf[bufidx++] = *pc;
                    } else { break; }   // 这里不 return 是为了执行后续可能存在的命令，而命令结果报不保存无所谓
                });
            }
            else if (ISALPHA(str[nextci]) || str[nextci] == '_')    // $var
            {
                /* 查找 空格 $ ' " )，处理 $var$var $(echo $var) $var"$var" 等情况，顺序嵌套 */
                // mx_size_t lastidx = mx_strci(&str[nextci], ' ');
                mx_size_t lastidx = -1;
                char bct;   // break char temp
                mx_str_foreachi(&str[nextci + 1], pc, j, {
                    if (*pc == ' ' ||
                        *pc == '$' ||
                        *pc == ')' ||
                        *pc == '\'' ||
                        *pc == '\"')
                    {
                        bct = *pc;
                        lastidx = j + 1;
                        break;
                    }
                });
                if (lastidx == -1)  // 直到 str 字符串结束，都没有找到空格，这种情况是存在的
                {
                    if (cmd_syntax_isvar(&str[nextci]))
                    {
                        mx_uint8_pt value = variable_search(&str[nextci]);
                        if (value != mx_null)
                        {
                            mx_str_foreach(value, pc, {
                                if (bufidx < (len - 1))   // 最后一个留给 \0
                                {
                                    strbuf[bufidx++] = *pc;
                                } else { break; }   // 这里不 return 是为了执行后续可能存在的命令，而命令结果报不保存无所谓
                            });
                        }   // 变量不能存在也没关系，当它为空字符
                    } else { return mx_null; }      // syntax error
                    break;  // 没有可解析的字符串了，直接退出循环（函数）
                }
                else    // 存在 空格 $ ' " )
                {
                    i = nextci + lastidx - 1;    // 外面的大循环直接跳过 $var 内部的内容，这里 -1 的原因是因为空格需要被打印而不仅仅是当做分割符
                    str[nextci + lastidx] = '\0';    // 暂时将（空格 $ ' " )）替换为 \0，后面需要替换回来
                    if (cmd_syntax_isvar(&str[nextci]))
                    {
                        mx_uint8_pt value = variable_search(&str[nextci]);
                        if (value != mx_null)
                        {
                            mx_str_foreach(value, pc, {
                                if (bufidx < (len - 1))   // 最后一个留给 \0
                                {
                                    strbuf[bufidx++] = *pc;
                                } else { break; }   // 这里不 return 是为了执行后续可能存在的命令，而命令结果报不保存无所谓
                            });
                        }   // 变量不能存在也没关系，当它为空字符
                    } else { return mx_null; }      // syntax error
                    str[nextci + lastidx] = bct;     // 恢复成（空格 $ ' " )）
                }
            }
            else if (str[nextci] == '(')
            {
                mx_size_t bufidx_bak = bufidx;  // 记录遇到 $( 时 bufidx 的值，方便递归完成之后执行其中的命令
                mx_size_t next2ci = nextci + 1;
                // mx_size_t lastidx = mx_strcib(&str[next2ci], ')');
                mx_size_t lastidx = -1;
                mx_size_t nc = 0;   // nest count
                mx_str_foreachi(&str[next2ci], pc, j, { // 顺序嵌套查找
                    mx_size_t ci = next2ci + j;
                    if (str[ci] == ')')
                    {
                        if (nc == 0)
                        {
                            lastidx = j;
                            break;
                        }
                        else
                        {
                            nc --;
                        }
                    }
                    else if (str[ci] == '$' && str[ci + 1] == '(')
                    {
                        nc ++;
                    }
                });
                if (lastidx != -1)
                {
                    i = next2ci + lastidx;    // 外面的大循环直接跳过 $() 内部的内容
                    str[next2ci + lastidx] = '\0';
                    mx_string_pt ostr = paraser(&str[next2ci], nextbuf, len);  // 解析嵌套内容
                    if (ostr != mx_null)
                    {
                        /* 将输出的字符串复制到 strbuf 中 */
                        mx_str_foreach(ostr, pc, {
                            if (bufidx_bak < (len - 1))   // 最后一个留给 \0
                            {
                                strbuf[bufidx_bak++] = *pc;
                            } else { return mx_null; }   // 这里直接 return 是因为这里拼接的是命令，没有足够的 buffer 导致命令拼接不完整
                        });
                        /* 执行命令 */
                        strbuf[bufidx_bak] = '\0';    // 设置一个结束符
                        mx_terminal_setsilent(mx_true); // 关闭 shell 线程的终端输出
                        stdout_reset(); /* reset stdout buffer's write pointer (wp), and `ENDL` mark */
                        if (mx_terminal_run(&strbuf[bufidx]) == MX_TERMINAL_EXECRET_OK)
                        {
                            // 将命令的标准输出复制到 buffer
                            mx_str_foreach(terminal.stdout.buf, pc, {
                                if (bufidx < (len - 1))   // 最后一个留给 \0
                                {
                                    strbuf[bufidx++] = *pc;
                                } else { break; }   // 这里不 return 是为了执行后续可能存在的命令，而命令结果报不保存无所谓
                            });
                        }   // 命令执行失败没关系，就当它是空字符
                        mx_terminal_setsilent(mx_false); // 打开 shell 线程的终端输出
                    } else { return mx_null; }  // syntax error
                } else { return mx_null; }      // syntax error
            }
            else
            {
                /* TODO 诸如 $11sdfsdf 这类没有处理 */
            }
        }
        else
        {
            if (bufidx < (len - 1))   // 最后一个留给 \0
            {
                strbuf[bufidx++] = str[i];
            } else { break; }
        }
    }
    strbuf[bufidx] = '\0';
    return strbuf;
}

/* the str never be null */
static mx_size_t cmd_exec (mx_string_pt str)
{
    mx_size_t ret = MX_TERMINAL_EXECRET_OK;
    char nextbuf[CMDLEN + 1];   // it is used as a buffer inside paraser
    if (!mx_strisempt(str))
    {
        mx_size_t len = mx_strlen(str);

        /* shell syntax (=): var=value */
        mx_size_t eqidx = mx_strci(str, '=');
        if (eqidx != -1)
        {
            if (eqidx > 0 && eqidx < (len - 1))
            {
                if (str[eqidx - 1] != ' ' && str[eqidx + 1] != ' ')
                {
                    str[eqidx] = '\0';
                    /* check whether the left of `=` is shell variable format or not*/
                    if (cmd_syntax_isvar(str = mx_strtrim(str)))
                    {
                        /* check whether the right of `=` is value or command, or explain ${} $() */
                        mx_string_pt res = paraser(&str[eqidx + 1], nextbuf, CMDLEN + 1);
                        /* search variable */
                        mx_uint8_pt value = variable_search(str);
                        if (value == mx_null)
                        {
                            var_pt var = mx_mmblock_alloc(&terminal.variable.pool);
                            if (var != mx_null)
                            {
                                mx_strncpy(var->name, str, VAR_NAMELEN - 1);
                                value = var->value;
                                mx_carray_append(&terminal.variable.vars, &var->node);
                                // mx_terminal_writel("name=%s", var->name);
                            } else { ret = MX_TERMINAL_EXECRET_NOVAR; }
                        }
                        /* copy value */
                        mx_strncpy(value, res, VAR_VALUELEN - 1);
                        // mx_terminal_writel("value=%s", value);
                    } else { ret = MX_TERMINAL_EXECRET_ERR_SYNTAX; }
                } else { ret = MX_TERMINAL_EXECRET_ERR_SYNTAX; }
            } else { ret = MX_TERMINAL_EXECRET_ERR_SYNTAX; }
        }
        /* ordinary command execution */
        else
        {
            ret = mx_terminal_run(paraser(str, nextbuf, CMDLEN + 1));
        }
    }
    return ret;
}

static void error_dispose (mx_size_t code)
{
    switch (code)
    {
    case MX_TERMINAL_EXECRET_ERR:
        mx_shstyle_change(MX_SHSTYLE_MODE_WARN);
        console_puts("unknown error" ENDL);
        break;
    case MX_TERMINAL_EXECRET_ERR_SYNTAX:
        mx_shstyle_change(MX_SHSTYLE_MODE_WARN);
        console_puts("shell syntax error" ENDL);
        break;
    case MX_TERMINAL_EXECRET_CMDNOTFOUND:
        mx_shstyle_change(MX_SHSTYLE_MODE_WARN);
        console_puts("undefined command" ENDL);
        break;
    default:
        break;
    }
}

/* printable code handler */
static void ptable_code_handler (mx_uint8_t ch)
{
    /* get a store block for input char from the free memory pool */
    ch_pt chnode = mx_mmblock_alloc(&terminal.input.pool);
    if (chnode != mx_null)
    {
        input_mode_resume();
        /* print on terminal */
        mx_shstyle_change(MX_SHSTYLE_MODE_CONTENT);
        /* point to first and not input anything yet */
        if ((terminal.input.cursor == mx_null && mx_carray_count(&terminal.input.cs) == 0) ||   // point to first and no input yet
            (terminal.input.cursor != mx_null && mx_carray_node_islast(terminal.input.cursor))) // point to last
        {
            console_putc(ch);
        }
        else
        {
            mx_mcurses_insertc(ch, input_string_after_cursor());
        }
        /* write to buffer */
        mx_carray_node_init(&chnode->node);
        chnode->c = ch;
        if (terminal.input.cursor == mx_null)
        {
            /* insert to first */
            mx_carray_preppend(&terminal.input.cs, &chnode->node);
        }
        else
        {
            /* insert to next of cursor */
            mx_carray_node_insert_after(terminal.input.cursor, &chnode->node);
        }
        /* update cursor */
        terminal.input.cursor = &chnode->node;
    }
}

/* contorl code handler */
static void ctrl_code_handler (mx_uint8_t ch)
{
    mx_size_t res;
    mx_string_pt cmd;
    switch (ch)
    {
    case ETX:   // '^C, ctrl c'
        terminal.state = MX_TERMINAL_STATE_INPUTING;
        mx_mcurses_newline();
        history_reset();
        input_string_clear();
        mx_shstyle_drawhead();
        break;
    case BS:    // '\b, backspace'
    case DEL:
        input_mode_resume();
        if (cursor_backspace())
        {
            mx_mcurses_delete(MX_MCURSES_DIRECTION_LEFT, 1);
        }
        break;
    case CR:    // '\r, new line'
        /* get input string from oarray and clear it, and then put it to history buffer,
           the mx_strsplitc will change the src-string so copy from history_buffer to cmd_strbuf */
        cmd = input_string_fetch_record();
        if (cmd == mx_null)
        {
            cmd_strbuf[0] = '\0';
        }
        else
        {
            mx_strcpy(cmd_strbuf, cmd);
            input_string_clear();
        }
        /* reset history pointer */
        history_reset();
        mx_mcurses_newline();
        mx_shstyle_change(MX_SHSTYLE_MODE_NONE);
        /* do command */
        terminal.state = MX_TERMINAL_STATE_INPUTING;
        res = cmd_exec(cmd_strbuf);
        error_dispose(res);
        mx_shstyle_drawhead();
        break;
    case ESC:   // '^E, esc'    // FIXME: ESC 和 DEL 按键现在是一样的（实际上是不一样的）
        consoleline("esc");
        break;
    default:
        break;
    }
}

/* csi code handler */
static void csi_code_handler (mx_uint8_pt pch, mx_uint8_t len)
{
    // NOTE: not check the format of CSI code
    switch (pch[len - 1])
    {
    case 'A':  // cursor up (↑)
        history_view(mx_true);
        break;
    case 'B':  // cursor down (↓)
        history_view(mx_false);
        break;
    case 'C':  // cursor forward (→)
        input_mode_resume();
        if (cursor_moveright())
        {
            mx_mcurses_move(MX_MCURSES_DIRECTION_RIGHT, 1);
        }
        break;
    case 'D':  // cursor back (←)
        input_mode_resume();
        if (cursor_moveleft())
        {
            mx_mcurses_move(MX_MCURSES_DIRECTION_LEFT, 1);
        }
        break;
    }
}

static mx_terminal_ops_t ops = {
    .ptable_code_handler = ptable_code_handler,
    .ctrl_code_handler = ctrl_code_handler,
    .csi_code_handler = csi_code_handler
};

mx_inline static mx_bool_t ansi_csi_code_capture (mx_device_pt cdev, mx_uint8_t ch)
{
    mx_bool_t ret = mx_false;
    if (ch == CSI[0] && csicap.isesc == mx_false)
    {
        csicap.buf[0] = CSI[0];
        csicap.isesc = mx_true;
        mx_device_ctrl(cdev, 1, (mx_void_pt)MX_TIMER_MS(CSI_CAP_TIMEOUT)); // uart read wait for 10ms
        if (mx_device_read(cdev, &ch, 1) == 1 && ch == CSI[1])
        {
            csicap.buf[1] = CSI[1];
            csicap.wpointer = 2;
            /* collect function and arguments, the charactor can only be number or ';' or alphabet
               and the alpahbet means that CSI code is over */
            while (mx_device_read(cdev, &ch, 1) == 1 && csicap.wpointer < CSI_BUF_SIZE)
            {
                csicap.buf[csicap.wpointer++] = ch;
                if (ISALPHA(ch))
                {
                    csicap.iscsi = mx_true;
                    ret = mx_true;
                    break;
                }
                if (!ISNUMBER(ch) && ch != ';')
                {
                    csicap.iscsi = mx_false;
                    break;
                }
            }
            if (csicap.iscsi)
            {
                terminal.ops->csi_code_handler(csicap.buf, csicap.wpointer);
                csicap.wpointer = 0;
            }
        }
    }
    /* reset flags */
    csicap.isesc = mx_false;
    csicap.iscsi = mx_false;
    return ret;
}

/* the entry point of shell thread */
static mx_int32_t shell_thread_entry (mx_void_pt param)
{
    /* data recevie */
    mx_uint8_t ch;
    mx_size_t rlen;
    mx_bool_t iscatch;
    mx_uint8_t csiidx;
    mx_device_pt cdev = console_device();

    mx_shstyle_drawhead();

    while (mx_true)
    {
        mx_device_ctrl(cdev, 1, 0); // uart read wait forever
        rlen = mx_device_read(cdev, &ch, 1);
        if (rlen != 0)
        {
            iscatch = ansi_csi_code_capture(cdev, ch);
            if (!iscatch)
            {
                csiidx = 0;
                do
                {
                    if (csiidx < csicap.wpointer)
                    {
                        /* deal with the char within caicap buffer */
                        ch = csicap.buf[csiidx++];
                    }
                    if (ISCHAR(ch))         // printable code
                    {
                        terminal.ops->ptable_code_handler(ch);
                    }
                    else if (ISCTRL0(ch))   // control code
                    {
                        terminal.ops->ctrl_code_handler(ch);
                    }
                } while (csiidx < csicap.wpointer);
            }
        }
    }
}

static void terminal_init ()
{
    terminal.state = MX_TERMINAL_STATE_INPUTING;
    terminal.ops = &ops;
    mx_oarray_init(&terminal.cmds, MX_OARRAY_SORT_ASCE);
    /* input */
    mx_carray_init(&terminal.input.cs);
    mx_mmblock_init(&terminal.input.pool, terminal.input.buf, sizeof(terminal.input.buf), sizeof(ch_t));
    terminal.input.cursor = mx_null;
    /* history */
    terminal.history.pointer = mx_null;
    mx_carray_init(&terminal.history.cmds);
    mx_mmblock_init(&terminal.history.pool, terminal.history.buf, sizeof(terminal.history.buf), sizeof(his_cmd_t));
    /* variable */
    mx_carray_init(&terminal.variable.vars);
    mx_mmblock_init(&terminal.variable.pool, terminal.variable.buf, sizeof(terminal.variable.buf), sizeof(var_t));
    var_pt var = mx_mmblock_alloc(&terminal.variable.pool);
    assert(var == mx_null);
    var->name[0] = '?'; var->name[1] = '\0';    // first node is $?
    var->value[0] = '0'; var->value[1] = '\0';
    mx_carray_preppend(&terminal.variable.vars, &var->node);
    /* commands auto register */
    symbol_foreach(MX_TERMINAL_SYMBOL_CLUSTER, sym, {
        mx_terminal_cmd_pt cmd = (mx_terminal_cmd_pt)sym;
        mx_terminal_cmdadd(cmd, cmd->name, cmd->func);
    });
    /* stdout */
    terminal.stdout.silent = mx_false;
    terminal.stdout.lastcwl = mx_false;
    terminal.stdout.wp = 0;
    /* shell thread initialization */
    mx_thread_mount(&shelltd, "shell", MX_DEFAULT_PRIORITY - 1, MX_DEFAULT_TICK, shellstk,
                    SHELL_STACK_SIZE, shell_thread_entry, mx_null);
    mx_thread_start(&shelltd);
}
MX_BOARDINIT_EXPORT(terminal_init, 2);
