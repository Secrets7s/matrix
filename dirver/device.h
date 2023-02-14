#ifndef __DEVICE_H
#define __DEVICE_H
#include "matrix.h"
#include "list.h"
#include "general.h"

/* get the device descriptor by attribute */
#define mx_device_container(addr, attribute) container(addr, mx_device_t, attribute);
/* get the next device */
#define mx_device_next(device) container(device->list.next, mx_device_t, list)
/* get the previous device */
#define mx_device_prev(device) container(device->list.prev, mx_device_t, list)

typedef union
{
    
} mx_device_ctrl_t;

typedef struct
{
    char* name;
    mx_void_pt data;
    mx_size_t seek;
    mx_void_pt ops;
    mx_list_t list;
} mx_device_t, *mx_device_pt;

typedef mx_bool_t (*mx_device_open_t) (mx_device_pt pdev);
typedef mx_bool_t (*mx_device_close_t) (mx_device_pt pdev);
typedef mx_size_t (*mx_device_read_t) (mx_device_pt pdev, mx_void_pt buf, mx_size_t size);
typedef mx_size_t (*mx_device_write_t) (mx_device_pt pdev, mx_void_pt buf, mx_size_t size);
typedef void (*mx_device_ctrl_t) (mx_device_pt pdev, mx_device_ctrl_t ctrl, mx_void_pt arg);

typedef struct
{
    mx_device_open_t open;
    mx_device_close_t close;
    mx_device_read_t read;
    mx_device_write_t write;
    mx_device_ctrl_t ctrl;
} mx_device_ops_t, *mx_device_ops_pt;

void mx_device_mount (mx_device_pt pdev, char* name, mx_device_ops_pt ops, mx_void_pt data);
void mx_device_umount (mx_device_pt pdev);
mx_bool_t mx_device_open (mx_device_pt pdev);
mx_bool_t mx_device_close (mx_device_pt pdev);
mx_size_t mx_device_read (mx_device_pt pdev, mx_void_pt buf, mx_size_t size);
mx_size_t mx_device_write (mx_device_pt pdev, mx_void_pt buf, mx_size_t size);
mx_size_t mx_device_ctrl (mx_device_pt pdev, mx_device_ctrl_t ctrl, mx_void_pt arg);

#endif
