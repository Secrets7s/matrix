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
#include "ansi.h"

#define CMDLEN TERMINAL_CMDLEN
#define HISLEN TERMINAL_HISLEN
#define SHELL_STACK_SIZE TERMINAL_STACK_SIZE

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

static struct
{
    mx_oarray_t cmds;
    volatile mx_terminal_state_t state;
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

void mx_terminal_write (const mx_string_pt fmt, ...)
{
    va_list args;
    char outbuf[MX_DEFAULT_CONSOLE_BUFSIZE];
    /* generate format string, the (bufsize - 1) is for '\0' */
    va_start(args, fmt);
    mx_vsnprintf(outbuf, MX_DEFAULT_CONSOLE_BUFSIZE, fmt, args);
    va_end(args);
    if (terminal.state != MX_TERMINAL_STATE_WRITING)
    {
        terminal.state = MX_TERMINAL_STATE_WRITING;
        mx_mcurses_newline();
        mx_shstyle_change(MX_SHSTYLE_MODE_NONE);
    }
    console_puts(outbuf);
}

void mx_terminal_writel (const mx_string_pt fmt, ...)
{
    va_list args;
    char outbuf[MX_DEFAULT_CONSOLE_BUFSIZE + 2];    // index(bufsize-1) = '\0', it can be write to '\r', and need append '\0' at last
    /* generate format string, the (bufsize - 1) is for '\0' */
    va_start(args, fmt);
    mx_usize_t len = mx_vsnprintf(outbuf, MX_DEFAULT_CONSOLE_BUFSIZE, fmt, args);
    va_end(args);
    /* avoid overflow */
    mx_usize_t vbufsize = MX_DEFAULT_CONSOLE_BUFSIZE - 1;
    if (len > vbufsize)
    {
        len = vbufsize;
    }
#ifdef CONSOLE_NEWLINE_SPECIAL
    outbuf[len++] = '\r';
    outbuf[len++] = '\n';
    outbuf[len++] = '\0';
#else
    outbuf[len++] = '\n';
    outbuf[len++] = '\0';
#endif
    if (terminal.state != MX_TERMINAL_STATE_WRITING)
    {
        terminal.state = MX_TERMINAL_STATE_WRITING;
        mx_mcurses_newline();
        mx_shstyle_change(MX_SHSTYLE_MODE_NONE);
    }
    console_puts(outbuf);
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

static mx_size_t cmd_exec (mx_string_pt cmdstr)
{
    mx_size_t ret = 127;
    if (cmdstr != mx_null)
    {
        cmdstr = mx_strtrim(cmdstr);
        if (mx_strisempt(cmdstr) == mx_false)
        {
            mx_bool_t notmatch = mx_true;
            mx_size_t arrlen = mx_strsplitc(cmdstr, ' ', mx_null);
            mx_size_t argc = 0;
            char* argv[arrlen];
            char* _argv[arrlen];
            mx_strsplitc(cmdstr, ' ', _argv);
            /* remove empty characters */
            for (mx_size_t i = 0; i < arrlen; i++)
            {
                if (_argv[i][0] != '\0')
                {
                    argv[argc++] = _argv[i];
                }
            }
            /* match the command */
            mx_oarray_foreach(&terminal.cmds, onode, {
                mx_terminal_cmd_pt cmd = container(onode, mx_terminal_cmd_t, onode);
                if (mx_strcmp(cmd->name, argv[0]) == 0)
                {
                    notmatch = mx_false;
                    ret = ((mx_terminal_callback_t)cmd->func)(argc, argv);
                }
            });
            if (notmatch)
            {
                ret = -1;
            }
        }
    }
    return ret;
}

static void error_dispose (mx_size_t code)
{
    switch (code)
    {
    case -1:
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
    char cmdstr[CMDLEN + 1];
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
           the mx_strsplitc will change the src-string so copy from history_buffer to cmdstr */
        cmd = input_string_fetch_record();
        if (cmd != mx_null)
        {
            mx_strcpy(cmdstr, cmd);
            input_string_clear();
        }
        /* reset history pointer */
        history_reset();
        mx_mcurses_newline();
        mx_shstyle_change(MX_SHSTYLE_MODE_NONE);
        /* do command */
        res = cmd_exec(cmd == mx_null ? mx_null : cmdstr);
        error_dispose(res);
        terminal.state = MX_TERMINAL_STATE_INPUTING;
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
    /* commands auto register */
    symbol_foreach(MX_TERMINAL_SYMBOL_CLUSTER, sym, {
        mx_terminal_cmd_pt cmd = (mx_terminal_cmd_pt)sym;
        mx_terminal_cmdadd(cmd, cmd->name, cmd->func);
    });

    /* shell thread initialization */
    mx_thread_mount(&shelltd, "shell", MX_DEFAULT_PRIORITY - 1, MX_DEFAULT_TICK, shellstk,
                    SHELL_STACK_SIZE, shell_thread_entry, mx_null);
    mx_thread_start(&shelltd);
}
MX_BOARDINIT_EXPORT(terminal_init, 2);
