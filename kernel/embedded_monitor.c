#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>

#define DRIVER_NAME "embedded_monitor"

static int __init embedded_monitor_init(void)
{
    pr_info("%s: module loaded\n", DRIVER_NAME);
    return 0;
}

static void __exit embedded_monitor_exit(void)
{
    pr_info("%s: module unloaded\n", DRIVER_NAME);
}

module_init(embedded_monitor_init);
module_exit(embedded_monitor_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("William Popkov");
MODULE_DESCRIPTION("Simulated Embedded Linux device monitor kernel module");
MODULE_VERSION("0.1");
