#include "shstyle.h"
#include "console.h"
#include "mcurses.h"
#include "mstring.h"
#include "ansi.h"

static mx_shstyle_t shstyle = {
    .head = { MX_SHSTYLE_LOGG, " ", "●>", 0 },
    .style = { fcolor4(Blue), "", fcolor4(Blue), fcolor4(Magenta), fcolor4(Yellow) }
};

void mx_shstyle_drawhead ()
{
    shstyle.head.length = mx_strlen(shstyle.head.logo) +
                          mx_strlen(shstyle.head.info) +
                          mx_strlen(shstyle.head.div);
    console("%s%s%s%s%s%s",
            shstyle.style.logo, shstyle.head.logo,
            shstyle.style.info, shstyle.head.info,
            shstyle.style.div, shstyle.head.div);
    shstyle.style.current = shstyle.style.div;
}

void mx_shstyle_change (mx_shstyle_mode mode)
{
    mx_string_pt style;
    switch (mode)
    {
    case MX_SHSTYLE_MODE_NONE:
        style = SGR(0);
        break;
    case MX_SHSTYLE_MODE_LOGO:
        style = shstyle.style.logo;
        break;
    case MX_SHSTYLE_MODE_INFO:
        style = shstyle.style.info;
        break;
    case MX_SHSTYLE_MODE_DIV:
        style = shstyle.style.div;
        break;
    case MX_SHSTYLE_MODE_CONTENT:
        style = shstyle.style.content;
        break;
    case MX_SHSTYLE_MODE_WARN:
        style = shstyle.style.warn;
        break;
    }
    if (shstyle.style.current != style && style != mx_null && !mx_strisempt(style))
    {
        shstyle.style.current = style;
        console("%s", style);
    }
}
