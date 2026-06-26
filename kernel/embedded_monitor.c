#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/fs.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>

#define DRIVER_NAME "embedded_monitor"
#define DEVICE_NAME "embedded_monitor"
#define CLASS_NAME "embedded_monitor_class"

static dev_t device_number;
static struct cdev embedded_monitor_cdev;
static struct class *embedded_monitor_class;
static struct device *embedded_monitor_device;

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


static ssize_t embedded_monitor_read(struct file *file,
                                     char __user *user_buffer,
                                     size_t count,
                                     loff_t *offset)
{
    static const char telemetry[] =
        "temperature=42 voltage=3.31 current=0.52 status=OK\n";

    return simple_read_from_buffer(user_buffer,
                                   count,
                                   offset,
                                   telemetry,
                                   sizeof(telemetry) - 1);
}

static const struct file_operations embedded_monitor_fops = {
    .owner = THIS_MODULE,
    .open = embedded_monitor_open,
    .read = embedded_monitor_read,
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

    embedded_monitor_class = class_create(CLASS_NAME);
    if (IS_ERR(embedded_monitor_class)) {
        cdev_del(&embedded_monitor_cdev);
        unregister_chrdev_region(device_number, 1);
        pr_err("%s: failed to create device class\n", DRIVER_NAME);
        return PTR_ERR(embedded_monitor_class);
    }

    embedded_monitor_device = device_create(
        embedded_monitor_class,
        NULL,
        device_number,
        NULL,
        DEVICE_NAME
    );

    if (IS_ERR(embedded_monitor_device)) {
        class_destroy(embedded_monitor_class);
        cdev_del(&embedded_monitor_cdev);
        unregister_chrdev_region(device_number, 1);
        pr_err("%s: failed to create device\n", DRIVER_NAME);
        return PTR_ERR(embedded_monitor_device);
    }

    pr_info("%s: module loaded\n", DRIVER_NAME);
    pr_info("%s: created /dev/%s major=%d minor=%d\n",
            DRIVER_NAME,
            DEVICE_NAME,
            MAJOR(device_number),
            MINOR(device_number));

    return 0;
}

static void __exit embedded_monitor_exit(void)
{
    device_destroy(embedded_monitor_class, device_number);
    class_destroy(embedded_monitor_class);
    cdev_del(&embedded_monitor_cdev);
    unregister_chrdev_region(device_number, 1);

    pr_info("%s: removed /dev/%s\n", DRIVER_NAME, DEVICE_NAME);
    pr_info("%s: module unloaded\n", DRIVER_NAME);
}

module_init(embedded_monitor_init);
module_exit(embedded_monitor_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("William Popkov");
MODULE_DESCRIPTION("Simulated Embedded Linux device monitor kernel module");
MODULE_VERSION("0.5");
