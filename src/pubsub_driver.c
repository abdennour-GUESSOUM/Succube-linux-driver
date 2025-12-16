#include <linux/module.h>
#include <linux/init.h>
#include <linux/device.h>

#include "pubsub_utils.h"

/* Déclaration globale */
struct ps_driver ps;

extern const struct file_operations ps_fops;

static int __init ps_init(void)
{
    int ret, i;

    /* Allocation major + minors */
    ret = alloc_chrdev_region(&ps.dev_base, 0,
                              PS_MAX_CATEGORIES, "succube");
    if (ret < 0)
        return ret;

    /* Initialisation cdev */
    cdev_init(&ps.cdev, &ps_fops);
    ps.cdev.owner = THIS_MODULE;

    ret = cdev_add(&ps.cdev, ps.dev_base, PS_MAX_CATEGORIES);
    if (ret)
        goto err_cdev;

    /* Classe /dev */
    ps.class = class_create(THIS_MODULE, "succube");
    if (IS_ERR(ps.class)) {
        ret = PTR_ERR(ps.class);
        goto err_class;
    }

    /* Création des devices /dev/psX */
    for (i = 0; i < PS_MAX_CATEGORIES; i++) {
        device_create(ps.class, NULL,
                      MKDEV(MAJOR(ps.dev_base), i),
                      NULL, "ps%d", i);

        /* Init catégorie */
        ps.categories[i].state = CAT_UNUSED;
        ps.categories[i].max_msg_size = 1024;
        ps.categories[i].max_publishers = 10;
        ps.categories[i].max_subscribers = 10;
        ps.categories[i].nb_publishers = 0;
        ps.categories[i].nb_subscribers = 0;
        mutex_init(&ps.categories[i].lock);
    }

    pr_info("Succube V2 loaded\n");
    return 0;

err_class:
    cdev_del(&ps.cdev);
err_cdev:
    unregister_chrdev_region(ps.dev_base, PS_MAX_CATEGORIES);
    return ret;
}

static void __exit ps_exit(void)
{
    int i;

    for (i = 0; i < PS_MAX_CATEGORIES; i++) {
        device_destroy(ps.class,
                       MKDEV(MAJOR(ps.dev_base), i));
    }

    class_destroy(ps.class);
    cdev_del(&ps.cdev);
    unregister_chrdev_region(ps.dev_base, PS_MAX_CATEGORIES);

    pr_info("Succube V2 unloaded\n");
}

module_init(ps_init);
module_exit(ps_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Succube");
MODULE_DESCRIPTION("Publisher / Subscriber driver V2");
