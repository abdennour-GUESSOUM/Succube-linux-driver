#include <linux/fs.h>
#include <linux/errno.h>

#include "pubsub_utils.h"

/* open() V2 */
static int ps_open(struct inode *inode, struct file *file)
{
    int minor = iminor(inode);
    struct ps_category *cat;

    if (minor < 0 || minor >= PS_MAX_CATEGORIES)
        return -ENODEV;

    cat = &ps.categories[minor];

    mutex_lock(&cat->lock);

    /* Phase configuration */
    if (file->f_flags & O_CREAT) {

        if (cat->state != CAT_UNUSED) {
            mutex_unlock(&cat->lock);
            return -EBUSY;
        }

        cat->state = CAT_CONFIGURING;
        file->private_data = cat;

        mutex_unlock(&cat->lock);
        return 0;
    }

    /* Phase utilisation */
    if (cat->state == CAT_CONFIGURING)
        cat->state = CAT_ACTIVE;

    if (cat->state != CAT_ACTIVE) {
        mutex_unlock(&cat->lock);
        return -EINVAL;
    }

    file->private_data = cat;

    mutex_unlock(&cat->lock);
    return 0;
}

/* file_operations */
const struct file_operations ps_fops = {
    .owner = THIS_MODULE,
    .open  = ps_open,
};
