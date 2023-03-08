#ifndef __ASSERT_H
#define __ASSERT_H
#include "matrix.h"
#include "console.h"

#ifdef USE_ASSERT

#define assert_true(cond) { \
    if (!(cond)) {    \
        console("asserted, line: %d, "#cond" failed\r\n", __LINE__);    \
        while (mx_true) { /* block here */ }    \
    }   \
}

#define assert_false(cond) { \
    if ((cond)) {    \
        console("asserted, line: %d, "#cond" failed\r\n", __LINE__);    \
        while (mx_true) { /* block here */ }    \
    }   \
}

#else

#define assert_true(cond) { /* do nothing */ }
#define assert_false(cond) { /* do nothing */ }

#endif

#endif
