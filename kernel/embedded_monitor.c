#include <linux/cdev.h>
#include <linux/fs.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>

#define DRIVER_NAME "embedded_monitor"
#define DEVICE_NAME "embedded_monitor"

static dev_t device_number;
static struct cdev embedded_monitor_cdev;

static int embedded_monitor_open(struct inode *inode, struct file *file)
{
    pr_info("%s: device opened\n", DRIVER_NAME);
    return 0;
}

static int embedded_monitor_release(struct inode *inode, struct file *file)
{
    pr_info("%s: device closed\n", DRIVER_NAME);
    return 0;
}

static const struct file_operations embedded_monitor_fops = {
    .owner = THIS_MODULE,
    .open = embedded_monitor_open,
    .release = embedded_monitor_release,
};

static int __init embedded_monitor_init(void)
{
    int result;

    result = alloc_chrdev_region(&device_number, 0, 1, DEVICE_NAME);
    if (result < 0) {
        pr_err("%s: failed to allocate character device number\n", DRIVER_NAME);
        return result;
    }

    cdev_init(&embedded_monitor_cdev, &embedded_monitor_fops);
    embedded_monitor_cdev.owner = THIS_MODULE;

    result = cdev_add(&embedded_monitor_cdev, device_number, 1);
    if (result < 0) {
        unregister_chrdev_region(device_number, 1);
        pr_err("%s: failed to add cdev\n", DRIVER_NAME);
        return result;
    }

    pr_info("%s: module loaded\n", DRIVER_NAME);
    pr_info("%s: registered cdev major=%d minor=%d\n",
            DRIVER_NAME,
            MAJOR(device_number),
            MINOR(device_number));

    return 0;
}

static void __exit embedded_monitor_exit(void)
{
    cdev_del(&embedded_monitor_cdev);
    unregister_chrdev_region(device_number, 1);

    pr_info("%s: cdev removed\n", DRIVER_NAME);
    pr_info("%s: module unloaded\n", DRIVER_NAME);
}

module_init(embedded_monitor_init);
module_exit(embedded_monitor_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("William Popkov");
MODULE_DESCRIPTION("Simulated Embedded Linux device monitor kernel module");
MODULE_VERSION("0.3");
