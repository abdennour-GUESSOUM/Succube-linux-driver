#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/uaccess.h>
#include <linux/fcntl.h>
#include <linux/errno.h>

#define DRIVER_NAME "succube"
#define CLASS_NAME  "succube"

#define MAX_CATEGORIES 8
#define MAX_SUBSCRIBERS 4
#define MAX_MSG_SIZE 1024

//TODO 
//Gerer les pmods

/* =======================
 * Structure catégorie (canal)
 * ======================= */
/* États d’une catégorie */
typedef enum {
    CAT_UNUSED = 0,
    CAT_CONFIGURING = 1,
    CAT_ACTIVE = 2
} cat_state_t;


struct ps_category {
    int minor;
    cat_state_t state;

    char last_msg[MAX_MSG_SIZE];
    int last_msg_size;

    //size_t max_msg_size;      /* défaut 1024 */
    //int max_publishers;       /* défaut 10 */
    //int max_subscribers;      /* défaut 10 */

    struct file * publisher_fd;                   // -1 si aucun publisher
    int subscribers_count;
    struct file * subscribers_fd[MAX_SUBSCRIBERS];
    int msg_read[MAX_SUBSCRIBERS];      // 0 = pas lu, 1 = lu

    int mode;                           // permissions
    struct mutex lock;

};


/* =======================
 * Variables globales driver
 * ======================= */

static dev_t dev_number;
static struct cdev ps_cdev;
static struct class *ps_class;

/* Tableau des catégories (index = minor) */
static struct ps_category categories[MAX_CATEGORIES];


void categ_create(struct ps_category *cat, int mode)
{
    cat->state = CAT_ACTIVE;
    cat->last_msg_size = 0;
    cat->publisher_fd = NULL;
    cat->subscribers_count = 0;
    cat->mode = mode;

    for (int j = 0; j < MAX_SUBSCRIBERS; j++) {
        cat->subscribers_fd[j] = NULL;
        cat->msg_read[j] = 0;
    }
}

struct ps_category * categ_find(int minor) {
    return &categories[minor];   
}


/* =======================
 * PS_OPEN
 * ======================= */
static int ps_open(struct inode *inode, struct file *filp)
{
    
    // Test sur les parametres
    int accmode = filp->f_flags & O_ACCMODE;
    if (accmode != O_RDONLY &&
        accmode != O_WRONLY &&
        !(filp->f_flags & O_CREAT)) {
        return -EINVAL;
    }


    /* TEST du mineur */
    int minor = iminor(inode);
    if (minor < 0 || minor >= MAX_CATEGORIES) {
        return -ENODEV;

    }

    struct ps_category* cat = categ_find(minor);

    mutex_lock(&cat->lock);
    /* Gestion O_CREAT (initialisation logique) */
    if (filp->f_flags & O_CREAT) {

        if (cat->state != CAT_UNUSED) {
            mutex_unlock(&cat->lock);
            return -EEXIST;
        }


        // TEST SUR LA CREATION D'UNE CATEGORIE (V1-E7)
        
        categ_create(cat, filp->f_mode);
        
        filp->private_data = cat;  
        cat->publisher_fd = filp;   
        
        mutex_unlock(&cat->lock);
        return 0; //REVOIR
    
    }
    if (accmode == O_WRONLY){
        // TEST SI LA CATEGORIE EXISTE (V1-E5)
        
        if (cat->state == CAT_UNUSED) {
            mutex_unlock(&cat->lock);
            return -ENOENT;
        }
        
        // TEST SI UN PUBLISHER EST UNIQUE POUR LA CATETGORIE (SUPPLEMENTAIRE)
        if (cat->publisher_fd != NULL) {  
            mutex_unlock(&cat->lock);  
            return -EBUSY;
        }
        
        // TEST SUR ALLOCATION ET LE RETOUR DE FD (V1-E1)
        filp->private_data = cat;  
        cat->publisher_fd = filp;   

        mutex_unlock(&cat->lock);
        return 0;

    }
    if (accmode == O_RDONLY) {

        // TEST SI LA CATEGORIE EXISTE (V1-E5)
        
        if (cat->state == CAT_UNUSED) {
            mutex_unlock(&cat->lock);
            return -ENOENT;
        }
        
        // TEST SUR LE NOMBRE MAX DE SUBSCRIBERS (V1-E3)
        if (cat->subscribers_count >= MAX_SUBSCRIBERS) {
            mutex_unlock(&cat->lock);
            return -EUSERS;
        }
        
        // TEST SUR ALLOCATION ET LE RETOUR DE FD (V1-E2)
        filp->private_data = cat;  
        for (int i =0; i< MAX_SUBSCRIBERS; i++){
            if(cat->subscribers_fd[i]== NULL){
                cat->subscribers_fd[i] = filp;
                break;
            }
        }
        cat->subscribers_count++;

        mutex_unlock(&cat->lock);
        return 0;
    }
    mutex_unlock(&cat->lock);
    return -EINVAL;
}



/* =======================
 * File operations
 * ======================= */
static const struct file_operations ps_fops = {
    .owner = THIS_MODULE,
    .open  = ps_open,
};

/* =======================
 * INIT
 * ======================= */
static int __init succube_init(void)
{
    int ret, i;

    /* Allocation major/minors */
    ret = alloc_chrdev_region(&dev_number, 0, MAX_CATEGORIES, DRIVER_NAME);
    if (ret < 0)
        return ret;

    /* Initialisation cdev */
    cdev_init(&ps_cdev, &ps_fops);
    ret = cdev_add(&ps_cdev, dev_number, MAX_CATEGORIES);
    if (ret < 0){
        unregister_chrdev_region(dev_number, MAX_CATEGORIES);
        return ret;
    }

    /* Création de la classe */
    ps_class = class_create(THIS_MODULE, CLASS_NAME);
    if (IS_ERR(ps_class)) {
        ret = PTR_ERR(ps_class);
        cdev_del(&ps_cdev);
        unregister_chrdev_region(dev_number, MAX_CATEGORIES);
        return ret;
    }


    /* Création des fichiers /dev */
    for (i = 0; i < MAX_CATEGORIES; i++) {
        device_create(ps_class, NULL,
                      MKDEV(MAJOR(dev_number), i),
                      NULL,
                      "succube%d", i);
        if (IS_ERR(dev)) {
            ret = PTR_ERR(dev);
            /* rollback: détruire ceux déjà créés, class_destroy, cdev_del, unregister... */
            return ret;
        }

        categories[i].minor = i;
        categories[i].state = CAT_UNUSED;
        mutex_init(&categories[i].lock);

    }

    pr_info("succube: module loaded\n");
    return 0;

}


/* =======================
 * EXIT
 * ======================= */
static void __exit succube_exit(void)
{
    int i;

    for (i = 0; i < MAX_CATEGORIES; i++) {
        device_destroy(ps_class,
                       MKDEV(MAJOR(dev_number), i));
    }

    class_destroy(ps_class);
    cdev_del(&ps_cdev);
    unregister_chrdev_region(dev_number, MAX_CATEGORIES);

    pr_info("succube: module unloaded\n");
}

module_init(succube_init);
module_exit(succube_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Succube Project");
MODULE_DESCRIPTION("Succube V2 - Publisher/Subscriber driver (open only)");
