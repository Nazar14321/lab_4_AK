#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/list.h>
#include <linux/ktime.h>
#include <linux/errno.h>

#include "hello1.h"

MODULE_LICENSE("GPL");
MODULE_AUTHOR("N K");
MODULE_DESCRIPTION("hello1: list & timing backend for hello2");
MODULE_VERSION("1.0");


static LIST_HEAD(hello_list);

int print_hello(unsigned int count)
{
	unsigned int i;

	if (count == 0 || (count >= 5 && count <= 10))
		pr_warn("hello1: count=%u unusual (0 or 5..10); continuing\n",
			count);

	if (count > 10) {
		pr_err("hello1: count=%u > 10, returning -EINVAL\n", count);
		return -EINVAL;
	}

	for (i = 0; i < count; i++) {
		struct hello_event *ev = kmalloc(sizeof(*ev), GFP_KERNEL);

		if (!ev) {
			pr_err("hello1: kmalloc failed on %u/%u\n", i + 1, count);
			return -ENOMEM;
		}


		ev->t_before = ktime_get();
		pr_info("Hello, world! (%u/%u)\n", i + 1, count);
		ev->t_after = ktime_get();

		list_add_tail(&ev->list, &hello_list);
	}

	return 0;
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
	pr_info("hello1: loaded\n");
	return 0;
}

static void __exit hello1_exit(void)
{
	struct hello_event *pos, *n;

	pr_info("hello1: dumping timestamps and freeing list...\n");

	list_for_each_entry_safe(pos, n, &hello_list, list) {
		s64 delta = ktime_to_ns(ktime_sub(pos->t_after, pos->t_before));

		pr_info("hello1: print duration: %lld ns\n", (long long)delta);

		list_del(&pos->list);
		kfree(pos);
	}

	pr_info("hello1: unloaded\n");
}

module_init(hello1_init);
module_exit(hello1_exit);

