#ifndef __ASSERT_H
#define __ASSERT_H
#include "console.h"
#include "mxsetup.h"
#include "ansi.h"

#ifdef USE_ASSERT
#define assert_true(cond) { \
    if (!(cond)) {    \
        consoleline(fcolor4b(BrightBlack)"[ASSERTED] in file: %s:%d", __FILE__, __LINE__);    \
        consoleline("           "#cond SGR(0));     \
        while (mx_true) { /* block here */ }    \
    }   \
}
#define assert_false(cond) { \
    if ((cond)) {    \
        consoleline(fcolor4b(BrightBlack)"[ASSERTED] in file: %s:%d", __FILE__, __LINE__);    \
        consoleline("           "#cond SGR(0));     \
        while (mx_true) { /* block here */ }    \
    }   \
}
#else
#define assert_true(cond) { /* do nothing */ }
#define assert_false(cond) { /* do nothing */ }
#endif

#define assert(cond) assert_false(cond)

#endif
