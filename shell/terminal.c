#include "terminal.h"
#include "general.h"
#include "mmblock.h"
#include "mstring.h"
#include "thread.h"
#include "device.h"
#include "assert.h"
#include "array.h"
#include "ansi.h"

#define CMDLEN  10
#define HISLEN  32
#define SHELL_STACK_SIZE    8192
#define ROUNDF "●"
#define ROUNDN "○"
#define APART  ">"

typedef struct
{
    mx_uint8_t c;
    mx_array_node_t node;
} ch_t, *ch_pt;

static struct
{
    mx_oarray_t cmds;
    mx_terminal_ops_pt ops;
    struct
    {
        mx_string_pt content;
        mx_string_pt style;
    } prefix;
    struct
    {
        mx_array_t cs;              // char(s)
        mx_mmblock_t pool;          // free char(s) memory pool
        mx_array_node_pt cursor;    // the cursor position
        mx_string_pt style;
        ch_t buf[CMDLEN];
    } input;
    struct
    {
        
        mx_string_pt style;
    } history;
} terminal;

/* shell thread */
static mx_thread_t shelltd;
static mx_uint8_t shellstk[SHELL_STACK_SIZE];

/* ansi csi capture */
static struct
{
#define CSI_BUF_SIZE 16     // csi receive buffer size
#define CSI_CAP_TIMEOUT 10  // csi capture timeout (ms)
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

/* get the size of terminal window */
mx_inline static void ansi_terminal_size ()
{
    /* save position, move max, get position, restore position */
    console("%s", SCP CUP(999, 999) DSR RCP);
}

mx_inline static void terminal_prefix (mx_size_t result)
{
    static mx_bool_t isfirst = mx_true;
    if (isfirst)
    {
        console("%s%s " SCP ROUNDN APART SGR(0), terminal.prefix.style, terminal.prefix.content);
        isfirst = mx_false;
    }
    else
    {
        switch (result)
        {
        case 0:
            console(RCP fcolor4(Green) ROUNDF "%s" APART SGR(0), terminal.prefix.style);
            break;
        case -1:
            console(RCP fcolor4(Red) ROUNDN "%s" APART SGR(0), terminal.prefix.style);
            break;
        case 127:
            break;
        
        default:
            console(RCP fcolor4(Black) ROUNDN "%s" APART SGR(0), terminal.prefix.style);
            break;
        }
        console("\033[999f");
        console("%s%s " SCP ROUNDN "" APART SGR(0), terminal.prefix.style, terminal.prefix.content);
    }
}

mx_inline static mx_string_pt get_input_string ()
{
    static mx_uint8_t strbuf[CMDLEN + 1];
    strbuf[0] = '\0';
    if (mx_array_count(&terminal.input.cs) > 0)
    {
        ch_pt chr;
        mx_uint8_t i = 0;
        mx_array_foreach(&terminal.input.cs, chnode, {
            chr = container(chnode, ch_t, node);
            strbuf[i++] = chr->c;
        });
        strbuf[i] = '\0';
    }
    return strbuf;
}

mx_inline static mx_bool_t cursor_moveleft ()
{
    mx_bool_t ret = mx_false;
    if (terminal.input.cursor != mx_null)
    {
        if (mx_array_node_isfirst(terminal.input.cursor))
        {
            terminal.input.cursor = mx_null;
        }
        else
        {
            terminal.input.cursor = mx_array_node_prev(terminal.input.cursor);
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
        terminal.input.cursor = mx_array_firstnode(&terminal.input.cs);
        ret = mx_true;
    }
    else
    {
        if (!mx_array_node_islast(terminal.input.cursor))
        {
            terminal.input.cursor = mx_array_node_next(terminal.input.cursor);
            ret = mx_true;
        }
    }
    return ret;
}

static mx_size_t cmd_exec (mx_string_pt cmdstr)
{
    mx_size_t ret = 127;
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
    return ret;
}

/* printable code handler */
static void ptable_code_handler (mx_uint8_t ch)
{
    /* get a store block for input char from the free memory pool */
    ch_pt chnode = mx_mmblock_alloc(&terminal.input.pool);
    if (chnode != mx_null)
    {
        console("%s%c%s", terminal.input.style, ch, SGR(0));    // NOTE: every char mark with CSI code, it can be improve
        mx_array_node_init(&chnode->node);
        chnode->c = ch;
        if (terminal.input.cursor == mx_null)
        {
            mx_array_preppend(&terminal.input.cs, &chnode->node);
        }
        else
        {
            mx_array_node_insert_after(terminal.input.cursor, &chnode->node);
        }
        terminal.input.cursor = &chnode->node;
    }
}

/* contorl code handler */
static void ctrl_code_handler (mx_uint8_t ch)
{
    char* cmdstr;
    mx_size_t res;
    switch (ch)
    {
    case ETX:   // '^C, ctrl c'
        consoleline("ctrl c");
        break;
    case BS:    // '\b, backspace'
        consoleline("backspace");
        break;
    case CR:    // '\r, new line'
        /* get input string from oarray */
        cmdstr = get_input_string();
        /* reset all of input buffer */
        mx_array_init(&terminal.input.cs);
        terminal.input.cursor = mx_null;
        mx_mmblock_freeall(&terminal.input.pool);
        /* do command */
        consoleline(IMD);
        res = cmd_exec(cmdstr);
        terminal_prefix(res);
        break;
    case ESC:   // '^E, esc'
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
        console(DCH(3));
        break;
    case 'B':  // cursor down (↓)
        console("%c", 0);
        break;
    case 'C':  // cursor forward (→)
        if (cursor_moveright())
        {
            console(CUF() IME);
        }
        break;
    case 'D':  // cursor back (←)
        if (cursor_moveleft())
        {
            console(CUB() IME);
        }
        break;
    
    default:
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
    if (ch == CSI[0] &&  csicap.isesc == mx_false)
    {
        csicap.buf[csicap.wpointer] = CSI[0];
        csicap.isesc = mx_true;
        csicap.wpointer = 1;
        mx_device_ctrl(cdev, 1, (mx_void_pt)MX_TIMER_MS(CSI_CAP_TIMEOUT)); // uart read wait for 10ms
        if (mx_device_read(cdev, &ch, 1) == 1 && ch == CSI[1])
        {
            csicap.buf[csicap.wpointer] = CSI[1];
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
    mx_device_pt cdev = console_device();
    mx_uint8_t ch;
    mx_size_t rlen;
    mx_bool_t iscatch;
    mx_uint8_t csiidx;

    terminal_prefix(127);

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
                csicap.wpointer = 0;
            }
        }
    }
}

static void terminal_init ()
{
    /* operation init */
    terminal.ops = &ops;
    /* cmd */
    mx_oarray_init(&terminal.cmds, MX_OARRAY_SORT_ASCE);
    /* prefix */
    terminal.prefix.content = "matrix";
    terminal.prefix.style = fcolor4(Blue);
    /* input */
    mx_array_init(&terminal.input.cs);
    mx_mmblock_init(&terminal.input.pool, terminal.input.buf, sizeof(terminal.input.buf), sizeof(ch_t));
    terminal.input.style = fcolor4(Yellow);
    terminal.input.cursor = mx_null;
    /* history */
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
