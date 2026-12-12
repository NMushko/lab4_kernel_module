// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/ktime.h>
#include <linux/list.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/slab.h>

static unsigned int count = 1;
module_param(count, uint, 0644);
MODULE_PARM_DESC(count, "Number of times to print Hello, world! (default: 1)");

struct hello_entry {
	struct list_head list;
	ktime_t timestamp;
};

static LIST_HEAD(hello_list);

static int __init hello_init(void)
{
	unsigned int i;
	struct hello_entry *entry;

	if (count > 10) {
		pr_err("count=%u exceeds maximum allowed value of 10\n", count);
		return -EINVAL;
	}

	if (count == 0 || (count >= 5 && count <= 10))
		pr_warn("Unusual count parameter value: %u\n", count);

	for (i = 0; i < count; i++) {
		entry = kmalloc(sizeof(*entry), GFP_KERNEL);
		if (!entry)
			return -ENOMEM;

		entry->timestamp = ktime_get();
		list_add_tail(&entry->list, &hello_list);
		pr_info("Hello, world!\n");
	}

	return 0;
}

static void __exit hello_exit(void)
{
	struct hello_entry *entry, *tmp;

	list_for_each_entry_safe(entry, tmp, &hello_list, list) {
		pr_info("Hello timestamp: %lld ns\n",
			(long long)ktime_to_ns(entry->timestamp));
		list_del(&entry->list);
		kfree(entry);
	}

	pr_info("Goodbye, world!\n");
}

module_init(hello_init);
module_exit(hello_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Myshko Nataliia");
MODULE_DESCRIPTION("Hello module with count parameter and ktime list");
