#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/ktime.h>
#include <linux/list.h>
#include <linux/slab.h>
#include <linux/errno.h>

#include "hello1.h"

MODULE_AUTHOR("Lisovskiy Nazar");
MODULE_DESCRIPTION("Hello, world! (Provider Module)");
MODULE_LICENSE("Dual BSD/GPL");

struct hello_event {
	struct list_head list;
	ktime_t start_time;
	ktime_t end_time;
};

static LIST_HEAD(event_list_head);


int print_hello(void)
{
	struct hello_event *new_event;

	new_event = kmalloc(sizeof(*new_event), GFP_KERNEL);
	if (!new_event) {
		pr_err("Не вдалося виділити пам'ять для hello_event\n");
		return -ENOMEM;
	}

	new_event->start_time = ktime_get();
	
	pr_info("Hello, world!\n"); 
	
	new_event->end_time = ktime_get();

	list_add_tail(&new_event->list, &event_list_head);

	return 0;
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
	pr_info("Модуль hello1 завантажено.\n");
	return 0;
}

static void __exit hello1_exit(void)
{
	struct hello_event *entry, *tmp;
	s64 duration;

	pr_info("Вивантаження модуля hello1. Друк тривалості викликів:\n");

	list_for_each_entry_safe(entry, tmp, &event_list_head, list) {
		duration = ktime_to_ns(entry->end_time) - ktime_to_ns(entry->start_time);
		
		pr_info("  Тривалість виклику: %lld ns\n", duration);
		list_del(&entry->list);
		kfree(entry);
	}

	pr_info("Модуль hello1 вивантажено.\n");
}

module_init(hello1_init);
module_exit(hello1_exit);
