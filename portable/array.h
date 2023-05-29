#ifndef __ARRAY_H
#define __ARRAY_H
#include "stdtype.h"

/**
 * get the length of array
 * @prototype: mx_usize_t mx_array_len(array);
 * @note: make sure that the array symbol is in context
 */
#define mx_array_len(array) (sizeof(array) / sizeof(array[0]))

/**
 * iterate the specified array
 * @prototype: void mx_array_foreach (mx_carray_pt, <node>, {...});
 * @note: make sure that the array symbol is in context
 */
#define mx_array_foreach(array, elm, ...) { \
    for (mx_size_t i = 0; i < mx_array_len(array); i++) {   \
        typeof(array[0])* elm = array[i];    \
        __VA_ARGS__ \
    }   \
}

/**
 * iterate the specified array, descending order
 * @prototype: void mx_array_foreach_desc (mx_carray_pt, <node>, {...});
 * @note: make sure that the array symbol is in context
 */
#define mx_array_foreach_desc(array, elm, ...) { \
    for (mx_size_t i = mx_array_len(array) - 1; i > -1; i--) {   \
        typeof(array[0])* elm = array[i];    \
        __VA_ARGS__ \
    }   \
}

#endif
