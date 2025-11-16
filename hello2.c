#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/moduleparam.h>
#include <linux/errno.h>

#include "hello1.h"

MODULE_AUTHOR("Lisovskiy Nazar");
MODULE_DESCRIPTION("Hello, world! (Consumer Module)");
MODULE_LICENSE("Dual BSD/GPL");

static uint count = 1;
module_param(count, uint, S_IRUGO);
MODULE_PARM_DESC(count, "Кількість разів для виклику print_hello()");

static int __init hello2_init(void)
{
	int i, ret;
	pr_info("Модуль hello2 завантажено.\n");

	if (count > 10) {
		pr_err("Помилка: Значення count (%u) > 10. Модуль не завантажено.\n", count);
		return -EINVAL;
	}

	if (count == 0 || (count >= 5 && count <= 10)) {
		pr_warn("Попередження: Значення count = %u.\n", count);
	}

	for (i = 0; i < count; i++) {
		ret = print_hello(); 
		if (ret != 0) {
			pr_err("Помилка виклику print_hello() на ітерації %d (код: %d)\n", i, ret);
			return ret;
		}
	}

	pr_info("hello2: Завершено %u викликів print_hello().\n", count);
	return 0;
}

static void __exit hello2_exit(void)
{
	pr_info("Модуль hello2 вивантажено.\n");
}

module_init(hello2_init);
module_exit(hello2_exit);
