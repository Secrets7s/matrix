#include "console.h"

static void mxlog ()
{
    console("Welcom to MatrixOS (Latest CT: %s %s)\r\n\r\n", __DATE__, __TIME__);
    console("  ███╗   ███╗ █████╗ ████████╗██████╗ ██╗██╗  ██╗ \r\n");
    console("  ████╗ ████║██╔══██╗╚══██╔══╝██╔══██╗██║╚██╗██╔╝ \r\n");
    console("  ██╔████╔██║███████║   ██║   ██████╔╝██║ ╚███╔╝  \r\n");
    console("  ██║╚██╔╝██║██╔══██║   ██║   ██╔══██╗██║ ██╔██╗  \r\n");
    console("  ██║ ╚═╝ ██║██║  ██║   ██║   ██║  ██║██║██╔╝ ██╗ \r\n");
    console("  ╚═╝     ╚═╝╚═╝  ╚═╝   ╚═╝   ╚═╝  ╚═╝╚═╝╚═╝  ╚═╝ \r\n\r\n");
    console("System initialization succeeded.\r\n");
}

void mxboot (void)
{
    mxlog();
}