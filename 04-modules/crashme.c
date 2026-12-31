#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>

static int __init crashme_init(void)
{
    volatile int *bad_ptr = NULL;
    pr_info("crashme: about to dereference NULL pointer...\n");
    *bad_ptr = 42;
    return 0;
}

static void __exit crashme_exit(void)
{
    pr_info("crashme: unloaded\n");
}

module_init(crashme_init);
module_exit(crashme_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Vedant Jadhav");
MODULE_DESCRIPTION("Lecture 04 intentional NULL dereference oops module");
