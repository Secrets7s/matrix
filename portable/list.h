#pragma once
#include "matrix.h"

/* double list definition */
typedef struct mx_list
{
    struct mx_list* prev;
    struct mx_list* next;
} mx_list_t, *mx_list_pt;

/* link list init */
void mx_list_init (mx_list_pt l);
/* insert the node before the specified list node */
void mx_list_insert_before (mx_list_pt tl, mx_list_pt l);
/* insert the node after the specified list node */
void mx_list_insert_after (mx_list_pt tl, mx_list_pt l);
/* remove the specified list node */
void mx_list_remove (mx_list_pt l);
