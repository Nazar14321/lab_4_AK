#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/moduleparam.h>

#include "hello1.h"

MODULE_LICENSE("GPL");
MODULE_AUTHOR("N K");
MODULE_DESCRIPTION("hello2: front-end module calling hello1::print_hello()");
MODULE_VERSION("1.0");
MODULE_INFO(depends, "hello1");

static unsigned int count = 1;
module_param(count, uint, 0644);
MODULE_PARM_DESC(count,
	"How many times to call print_hello() (default 1)");

static int __init hello2_init(void)
{
	int ret;

	pr_info("hello2: init, count=%u\n", count);

	ret = print_hello(count);
	if (ret)
		pr_err("hello2: print_hello(%u) failed, ret=%d\n", count, ret);

	return ret;
}

static void __exit hello2_exit(void)
{
	pr_info("hello2: exit\n");
}

module_init(hello2_init);
module_exit(hello2_exit);

