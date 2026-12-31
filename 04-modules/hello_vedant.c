#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>

static char *name = "world";
module_param(name, charp, 0644);
MODULE_PARM_DESC(name, "Name to greet");

static int __init hello_vedant_init(void)
{
    pr_info("hello_vedant: Hello, %s!\n", name);
    return 0;
}

static void __exit hello_vedant_exit(void)
{
    pr_info("hello_vedant: Goodbye, %s!\n", name);
}

module_init(hello_vedant_init);
module_exit(hello_vedant_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Vedant Jadhav");
MODULE_DESCRIPTION("Lecture 04 greeting module with name parameter");

