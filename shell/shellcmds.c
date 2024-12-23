/**
 * the following commands are shell related
 */

#include "terminal.h"
#include "command.h"
#include "mstring.h"
#include "array.h"

static mx_size_t cmd_echo_entry (mx_usize_t argc, char** argv)
{
    mx_string_pt fmt = "%s ";
    mx_usize_t lastidx = argc - 1;
    for (mx_usize_t i = 1; i < argc; i++)
    {
        if (i == lastidx)
            fmt = "%s" ENDL;
        mx_terminal_write(fmt, argv[i]);
    }
    return MX_TERMINAL_EXECRET_OK;
}
MX_TERMINAL_EXPORT("echo", cmd_echo_entry);

static mx_size_t cmd_test_entry (mx_usize_t argc, char** argv)
{
    mx_command_help("Usage: test <arg1> <expr> <arg2>");
    mx_command_ckargc(argc != 4);

    mx_size_t ret = MX_TERMINAL_EXECRET_ERR;

    /* string compare */
    if (mx_strcmp(argv[2], "=") == 0)
    {
        if (mx_strcmp(argv[1], argv[3]) == 0)
            ret = MX_TERMINAL_EXECRET_OK;
    }
    else if (mx_strcmp(argv[2], "!=") == 0)
    {
        if (mx_strcmp(argv[1], argv[3]) != 0)
            ret = MX_TERMINAL_EXECRET_OK;
    }
    /* number compare */
    else if (mx_strcmp(argv[2], "-eq") == 0)
    {
        if (mx_strisdigit(argv[1]) && mx_strisdigit(argv[3]) &&
            mx_strtoi(argv[1]) == mx_strtoi(argv[3]))
            ret = MX_TERMINAL_EXECRET_OK;
    }
    else if (mx_strcmp(argv[2], "-ne") == 0)
    {
        if (mx_strisdigit(argv[1]) && mx_strisdigit(argv[3]) &&
            mx_strtoi(argv[1]) != mx_strtoi(argv[3]))
            ret = MX_TERMINAL_EXECRET_OK;
    }
    else if (mx_strcmp(argv[2], "-gt") == 0)
    {
        if (mx_strisdigit(argv[1]) && mx_strisdigit(argv[3]) &&
            mx_strtoi(argv[1]) > mx_strtoi(argv[3]))
            ret = MX_TERMINAL_EXECRET_OK;
    }
    else if (mx_strcmp(argv[2], "-lt") == 0)
    {
        if (mx_strisdigit(argv[1]) && mx_strisdigit(argv[3]) &&
            mx_strtoi(argv[1]) < mx_strtoi(argv[3]))
            ret = MX_TERMINAL_EXECRET_OK;
    }
    else if (mx_strcmp(argv[2], "-ge") == 0)
    {
        if (mx_strisdigit(argv[1]) && mx_strisdigit(argv[3]) &&
            mx_strtoi(argv[1]) >= mx_strtoi(argv[3]))
            ret = MX_TERMINAL_EXECRET_OK;
    }
    else if (mx_strcmp(argv[2], "-le") == 0)
    {
        if (mx_strisdigit(argv[1]) && mx_strisdigit(argv[3]) &&
            mx_strtoi(argv[1]) <= mx_strtoi(argv[3]))
            ret = MX_TERMINAL_EXECRET_OK;
    }
    else
    {
        mx_command_perror("unknown expression");
        ret = MX_TERMINAL_EXECRET_ERR_USAGE;
    }
    return ret;
}
MX_TERMINAL_EXPORT("test", cmd_test_entry);

/* compare string from start-index to the str's end-index, and return the end index (ignore spaces). */
static mx_size_t strcmpcs_igspace (mx_string_pt str, mx_string_pt cs)
{
    mx_size_t ret = -1;
    mx_str_foreachi(cs, pc, i, {
        if (*pc != ' ')
        {
            mx_size_t j = 0;
            mx_str_foreachi(str, ipc, ii, {
                j = ii;
                if (*ipc != pc[ii])
                    return -1;
            });
            ret = i + j + 1;
            break;
        }
    });
    return ret;
}

/* if <cmd>; then <cmd>; [else <cmd>;] fi */
static mx_size_t cmd_if_entry (mx_usize_t argc, char** argv)
{
    mx_command_ckargc(argc == 1);
    /* recover command */
    mx_string_pt cmd = mx_command_argvs2str();
    /* find the `; then` */
    mx_size_t idx = -1;
    mx_size_t idxet;    // index of "then `string"
    mx_str_foreachi(cmd, pc, i, {
        if (*pc == ';')
        {
            idxet = strcmpcs_igspace("then ", pc + 1);
            if (idxet != -1)
            {
                idx = i;
                idxet = i + idxet + 1;
                break;
            }
        }
    });
    if (idx == -1)
    {
        mx_command_perror("operator expected `; then`");
        return MX_TERMINAL_EXECRET_ERR_USAGE;
    }
    /* get the condstr command */
    cmd[idx] = '\0';
    mx_string_pt condstr = &argv[1][0];
    /* get the condstr=true command */
    mx_string_pt cond1str = &cmd[idxet];

    /* find the `; else` */
    idx = -1;
    mx_str_foreachi(cond1str, pc, i, {
        if (*pc == ';')
        {
            idxet = strcmpcs_igspace("else ", pc + 1);
            if (idxet != -1)
            {
                idx = i;
                idxet = i + idxet + 1;
                break;
            }
        }
    });
    mx_string_pt cond0str = mx_null;
    if (idx != -1)
    {
        cond1str[idx] = '\0'; // terminate the condstr=true command
        cond0str = &cond1str[idxet];
    }

    /* find the `; fi` */
    mx_string_pt start = cond0str == mx_null ? cond1str : cond0str;
    idx = -1;
    mx_str_foreachi(start, pc, i, {
        if (*pc == ';')
        {
            idxet = strcmpcs_igspace("fi", pc + 1);
            if (idxet != -1)
            {
                idx = i;
                idxet = i + idxet + 1;
                break;
            }
        }
    });
    if (idx != -1)
    {
        start[idx] = '\0';  // terminate command
    }
    else
    {
        mx_command_perror("operator expected `; fi`");
        return MX_TERMINAL_EXECRET_ERR_USAGE;
    }

    /* support ! */
    mx_bool_t cond = mx_true;
    mx_bool_t isnot = mx_false;
    if (condstr[0] == '!')
    {
        condstr++;
        isnot = mx_true;
    }

    /* execute condition command */
    mx_usize_t cnt = mx_strsplitc(condstr, ';', mx_null);
    mx_string_pt condstr_cmds[cnt];
    mx_strsplitc(condstr, ';', condstr_cmds);
    mx_array_foreach(condstr_cmds, command, {
        mx_size_t res = mx_terminal_run(*command);
        if (res == MX_TERMINAL_EXECRET_OK)
            cond = mx_true;
        else
            cond = mx_false;
    });
    /* execute target command */
    mx_size_t ret = MX_TERMINAL_EXECRET_OK;
    if (isnot)
        cond = !cond;
    if (cond)
    {
        cnt = mx_strsplitc(cond1str, ';', mx_null);
        mx_string_pt cond1str_cmds[cnt];
        mx_strsplitc(cond1str, ';', cond1str_cmds);
        mx_array_foreach(cond1str_cmds, command, {
            ret = mx_terminal_run(*command);
        });
    }
    else
    {
        if (cond0str != mx_null)
        {
            cnt = mx_strsplitc(cond0str, ';', mx_null);
            mx_string_pt cond0str_cmds[cnt];
            mx_strsplitc(cond0str, ';', cond0str_cmds);
            mx_array_foreach(cond0str_cmds, command, {
                ret = mx_terminal_run(*command);
            });
        }
    }
    return ret;
}
MX_TERMINAL_EXPORT("if", cmd_if_entry);
