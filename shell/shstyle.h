#ifndef __SHSTYLE_H
#define __SHSTYLE_H
#include "matrix.h"
#include "mxsetup.h"

// void mx_shstyle_prefix (mx_size_t style);
// mx_usize_t mx_shstyle_prefix_length (void);
// void mx_shstyle_input (mx_bool_t state);

/**
 * HEAD basic format:
 *      [logo][info][div]xxx
 * sample:
 *      matrix ●>
 *      `````` ``
 *      logo  info div
 */

#define MX_SHSTYLE_HEAD(logo, info, div) (#logo#info#div)
#define MX_SHSTYLE_LOGG SHSTYLE_LOGO

typedef enum
{
    MX_SHSTYLE_MODE_NONE,
    MX_SHSTYLE_MODE_LOGO,
    MX_SHSTYLE_MODE_INFO,
    MX_SHSTYLE_MODE_DIV,
    MX_SHSTYLE_MODE_CONTENT,
    MX_SHSTYLE_MODE_WARN
} mx_shstyle_mode;

typedef struct
{
    struct
    {
        mx_string_pt logo;
        mx_string_pt info;
        mx_string_pt div;
        mx_usize_t length;      // length = strlen(logo + info + div)
    } head;

    struct
    {
        mx_string_pt logo;
        mx_string_pt info;
        mx_string_pt div;
        mx_string_pt content;
        mx_string_pt warn;
        mx_string_pt current;   // current style
    } style;
} mx_shstyle_t, *mx_shstyle_pt;

void mx_shstyle_drawhead (void);
void mx_shstyle_change (mx_shstyle_mode mode);

#endif
