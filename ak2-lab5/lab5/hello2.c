#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include "hello1.h"  

static unsigned int count = 1;
module_param(count, uint, 0644);
MODULE_PARM_DESC(count, "Кількість викликів print_hello (1-10, 0=warning)");

static int __init hello2_init(void)
{
    unsigned int i;
    int ret;

    pr_info("Завантаження модуля hello2 з count=%u\n", count);

    if (count > 10) {
        pr_err("Помилка: count > 10 (%u). Модуль НЕ завантажено!\n", count);
        return -EINVAL;
    }

    if (count == 0 || (count >= 5 && count <= 10))
        pr_warn("Попередження: count=%u (небажане значення). Продовжуємо.\n", count);

    for (i = 0; i < count; i++) {
        ret = print_hello();
        if (ret)
            return ret;
    }

    return 0;
}

static void __exit hello2_exit(void)
{
    pr_info("Вивантаження модуля hello2...\n");
}

module_init(hello2_init);
module_exit(hello2_exit);

MODULE_LICENSE("Dual BSD/GPL");
MODULE_AUTHOR("denis");
MODULE_DESCRIPTION("Hello2: Викликає print_hello з hello1");

