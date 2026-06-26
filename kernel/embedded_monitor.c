#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/fs.h>

#define DRIVER_NAME "embedded_monitor"
#define DEVICE_NAME "embedded_monitor"

static dev_t device_number;

static int __init embedded_monitor_init(void)
{
    int result;

    result = alloc_chrdev_region(&device_number, 0, 1, DEVICE_NAME);
    if (result < 0) {
        pr_err("%s: failed to allocate character device number\n", DRIVER_NAME);
        return result;
    }

    pr_info("%s: module loaded\n", DRIVER_NAME);
    pr_info("%s: registered device number major=%d minor=%d\n",
            DRIVER_NAME,
            MAJOR(device_number),
            MINOR(device_number));

    return 0;
}

static void __exit embedded_monitor_exit(void)
{
    unregister_chrdev_region(device_number, 1);

    pr_info("%s: unregistered device number\n", DRIVER_NAME);
    pr_info("%s: module unloaded\n", DRIVER_NAME);
}

module_init(embedded_monitor_init);
module_exit(embedded_monitor_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("William Popkov");
MODULE_DESCRIPTION("Simulated Embedded Linux device monitor kernel module");
MODULE_VERSION("0.2");
