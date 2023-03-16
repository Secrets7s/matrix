#include "device.h"
#include "mstring.h"

/* base device pointer */
volatile static mx_device_pt devbase = mx_null;

/**
 * mount the specified device to system
 * @param pdev: the descriptor of device
 * @param name: the name of device
 * @param ops: the operations of device
 * @return: void
 */
void mx_device_mount (mx_device_pt pdev, char* name, mx_device_ops_pt ops, mx_void_pt data)
{
    pdev->name = name;
    pdev->data = data;
    pdev->ops = (mx_void_pt)ops;
    pdev->seek = 0;

    if (devbase == mx_null)
    {
        mx_dlist_init(&pdev->dlist);
        devbase = pdev;
    }
    else
    {
        mx_dlist_insert_before(&devbase->dlist, &pdev->dlist);
    }
}

void mx_device_umount (mx_device_pt pdev)
{
    if (devbase == pdev)
    {
        devbase = mx_null;
    }
    mx_dlist_remove(&pdev->dlist);
}

mx_device_pt mx_device_get (char* name)
{
    mx_device_pt ret = mx_null;
    if (devbase != mx_null)
    {
        mx_device_pt dev;
        mx_dlist_foreach(&devbase->dlist, dl, {
            dev = mx_device_container(dl, dlist);
            if (mx_strcmp(dev->name, name) == 0)
            {
                ret = dev;
            }
        });
    }
    return ret;
}

mx_bool_t mx_device_open (mx_device_pt pdev)
{
    mx_device_ops_pt ops = (mx_device_ops_pt)pdev->ops;
    return ops->open(pdev);
}

mx_bool_t mx_device_close (mx_device_pt pdev)
{
    mx_device_ops_pt ops = (mx_device_ops_pt)pdev->ops;
    return ops->close(pdev);
}

mx_size_t mx_device_read (mx_device_pt pdev, mx_void_pt buf, mx_size_t size)
{
    mx_device_ops_pt ops = (mx_device_ops_pt)pdev->ops;
    return ops->read(pdev, buf, size);
}

mx_size_t mx_device_write (mx_device_pt pdev, mx_void_pt buf, mx_size_t size)
{
    mx_device_ops_pt ops = (mx_device_ops_pt)pdev->ops;
    return ops->write(pdev, buf, size);
}

mx_size_t mx_device_ctrl (mx_device_pt pdev, mx_size_t ctrl, mx_void_pt arg)
{
    mx_device_ops_pt ops = (mx_device_ops_pt)pdev->ops;
    return ops->ctrl(pdev, ctrl, arg);
}
