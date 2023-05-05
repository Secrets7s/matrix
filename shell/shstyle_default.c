#include "shstyle.h"
#include "console.h"
#include "ansi.h"

#define ROUNDF "●"
#define ROUNDN "○"
#define APART  ">"

static struct
{
    struct
    {
        mx_string_pt style;
    } input;
    struct
    {
        mx_string_pt content;
        mx_string_pt style;
    } prefix;
} shell = {
    .input = {
        .style = fcolor4(Magenta)
    },
    .prefix = {
        .content = "matrix",
        .style = fcolor4(Blue)
    }
};

// void mx_shstyle_prefix (mx_size_t style)
// {
//     static mx_bool_t isfirst = mx_true;
//     if (isfirst)
//     {
//         console("%s%s " SCP ROUNDN APART SGR(0), shell.prefix.style, shell.prefix.content);
//         isfirst = mx_false;
//     }
//     else
//     {
//         switch (style)
//         {
//         case 0:
//             console(RCP fcolor4(Green) ROUNDF "%s" APART SGR(0), shell.prefix.style);
//             break;
//         case -1:
//             console(RCP fcolor4(Red) ROUNDN "%s" APART SGR(0), shell.prefix.style);
//             break;
//         case 127:
//             break;
        
//         default:
//             console(RCP fcolor4(Black) ROUNDN "%s" APART SGR(0), shell.prefix.style);
//             break;
//         }
//         console("\033[999f");
//         console("%s%s " SCP ROUNDN "" APART SGR(0), shell.prefix.style, shell.prefix.content);
//     }
// }

void mx_shstyle_prefix (mx_size_t style)
{
    static mx_bool_t isfirst = mx_true;
    if (isfirst)
    {
        console("%s%s " SCP ROUNDN APART SGR(0), shell.prefix.style, shell.prefix.content);
        isfirst = mx_false;
    }
    else
    {
        switch (style)
        {
        case 0:
            console(RCP fcolor4(Green) ROUNDF "%s" APART SGR(0), shell.prefix.style);
            break;
        case -1:
            console(RCP fcolor4(Red) ROUNDF "%s" APART SGR(0), shell.prefix.style);
            break;
        case 127:
            break;
        
        default:
            console(RCP fcolor4(Black) ROUNDF "%s" APART SGR(0), shell.prefix.style);
            break;
        }
        console("\033[999f");
        console("%s%s " SCP ROUNDF "" APART SGR(0), shell.prefix.style, shell.prefix.content);
    }
}

mx_usize_t mx_shstyle_prefix_length ()
{
    return 9;
}

void mx_shstyle_input (mx_bool_t state)
{
    if (state)
    {
        console("%s", shell.input.style);
    }
    else
    {
        console(SGR(0));
    }
}
