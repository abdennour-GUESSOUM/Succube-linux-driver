#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/uaccess.h>
#include <linux/fcntl.h>
#include <linux/errno.h>
#include <linux/mutex.h>
#include <linux/ioctl.h>
#include <linux/slab.h>

#define PS_IOCTL_MAGIC  'P'

#define PS_MSGSIZE      _IOW(PS_IOCTL_MAGIC, 1, int)
#define PS_NPUBLISHER   _IOW(PS_IOCTL_MAGIC, 2, int)
#define PS_NSUBSCRIBER  _IOW(PS_IOCTL_MAGIC, 3, int)


#define DRIVER_NAME "succube"
#define CLASS_NAME  "succube"

#define MAX_CATEGORIES 100

//TODO 
//Gerer les pmods 
//Verifier le cas de O_WRONLY | O_RDONLY
//containerof----------------DONE
// Faire un shell pour la conpilation où on peut modifier le MAX_CATEGORIES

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

    /* Paramètres V2 */
    size_t max_msg_size;      /* défaut 1024 */
    int max_publishers;       /* défaut 10 */
    int max_subscribers;      /* défaut 10 */

    /* Message */
    //char *last_msg;           /* alloué selon max_msg_size */
    //size_t last_msg_size;
    struct list_head queue;                /* FIFO de messages */


    /* Publishers/Subscribers */
    int publishers_count;
    struct file **publishers;       /* tableau [max_publishers] */
    
    //struct file **subscribers;      /* tableau [max_subscribers] */
    //int *msg_read;    /* tableau [max_subscribers] */ 
    int subscribers_count;
    struct ps_sub *subscribers;        /* [max_subscribers] */



    struct mutex lock;
};

struct ps_msg {
    struct list_head link;   /* chaînage FIFO */
    size_t len;              /* taille du message */
    char *data;              /* buffer du message */
    int remaining;           /* nb de subscribers devant encore lire */
};

struct ps_sub {
    struct file *filp;       /* fichier subscriber */
    struct ps_msg *next;     /* prochain message à lire (NULL = rien) */
};

struct ps_device {
    struct cdev cdev;                     /* lien VFS */
    struct ps_category categories[MAX_CATEGORIES];
};

/* =======================
 * Variables globales driver
 * ======================= */
static struct ps_device ps_dev;


static dev_t dev_number;
static struct class *ps_class;



/* =======================
 * PS_OPEN
 * ======================= */
static int ps_open(struct inode *inode, struct file *filp)
{
    struct ps_device * pdev;
    struct ps_category *cat; 
    int i;
    int minor;

    unsigned int flags = filp->f_flags;
    unsigned int accmode = flags & O_ACCMODE;

    /* 1. Refuser tout flag inconnu */
    if (flags & ~(O_ACCMODE | O_CREAT | O_LARGEFILE)) {
        pr_err("succube: invalid flags 0x%x\n", flags);
        return -EINVAL;
    }

    /* 2. Refuser O_RDWR */
    if (accmode == O_RDWR) {
        pr_err("succube: O_RDWR not supported\n");
        return -EINVAL;
    }

   
    /* 3. Si O_CREAT est présent, il doit être SEUL */
    if (flags & O_CREAT) {
        if (accmode != 0) {   // aucun O_RDONLY / O_WRONLY autorisé
            pr_err("succube: O_CREAT must be used alone\n");
            return -EINVAL;
        }
    }

    
 /*
 accmode = filp->f_flags & O_ACCMODE;
 
 pr_info("succube: ps_open called (flags=0x%x)\n", filp->f_flags);
 
 //Test sur les paramètres 
 if (accmode != O_RDONLY &&
    accmode != O_WRONLY &&
    !(filp->f_flags & O_CREAT)) {
        pr_err("succube: invalid access mode\n");
        return -EINVAL;
    }
    */   
    
    /*if (!(filp->f_flags == O_RDONLY)){
        pr_err("succube: invalid access mode (not read only)\n");
        return -EINVAL;
    }*/

    /* TEST du mineur */
    minor = iminor(inode);
    pr_info("succube: opening minor %d\n", minor);

    if (minor < 0 || minor >= MAX_CATEGORIES) {
        pr_err("succube: invalid minor %d\n", minor);
        return -ENODEV;
    }

    /* Retrouver la catégorie */
    pdev = container_of(inode->i_cdev, struct ps_device, cdev);
    cat = &pdev->categories[minor];

    mutex_lock(&cat->lock);

    /* Gestion O_CREAT (initialisation logique) */
    if (flags & O_CREAT) {

        pr_info("succube[%d]: O_CREAT requested\n", minor);

        if (cat->state != CAT_UNUSED) {
            pr_err("succube[%d]: category already exists\n", minor);
            mutex_unlock(&cat->lock);
            return -EEXIST;
        }
        //--------------CREATION DE LA CATEGORIE
        cat->max_msg_size     = 1024;
        cat->max_publishers   = 10;
        cat->max_subscribers  = 10;
        
        //cat->last_msg_size = 0;
        //cat->last_msg = kmalloc(cat->max_msg_size, GFP_KERNEL);

        cat->publishers = kmalloc(sizeof(struct file *) * cat->max_publishers, GFP_KERNEL);
        cat->subscribers = kmalloc(sizeof(struct ps_sub) * cat->max_subscribers, GFP_KERNEL);
        //cat->msg_read = kmalloc(sizeof(int) * cat->max_subscribers, GFP_KERNEL);
        
        if (!cat->publishers || !cat->subscribers){
            kfree(cat->publishers);
            kfree(cat->subscribers);
            
            cat->publishers = NULL;
            cat->subscribers = NULL;
            cat->state = CAT_UNUSED;
            
            mutex_unlock(&cat->lock);
            return -ENOMEM;
        }
        
        
        for (i = 0; i < cat->max_publishers; i++)
        cat->publishers[i] = NULL;
        
        for (i = 0; i < cat->max_subscribers; i++) {
            cat->subscribers[i].filp = NULL;
            cat->subscribers[i].next =NULL;
        }
        
        INIT_LIST_HEAD(&cat->queue);
        
        cat->publishers[0] = filp;
        cat->publishers_count  = 1;
        cat->subscribers_count = 0;

        cat->state  = CAT_CONFIGURING;
        
        //--------------        
        filp->private_data = cat;
        
        pr_info("succube[%d]: category created, publisher registered\n", minor);
        
        mutex_unlock(&cat->lock);
        return 0;
    } else if (accmode == O_WRONLY) {
        /* Publisher */

        pr_info("succube[%d]: open as publisher\n", minor);

        if (cat->state == CAT_UNUSED) {
            pr_err("succube[%d]: category does not exist\n", minor);
            mutex_unlock(&cat->lock);
            return -ENOENT;
        }

        if (cat->publishers_count >= cat->max_publishers) {
            mutex_unlock(&cat->lock);
            return -EUSERS;
        }

        filp->private_data = cat;
        
        /* Enregistrer le publisher */
        for (i = 0; i < cat->max_publishers; i++) {
            if (cat->publishers[i] == NULL) {
                cat->publishers[i] = filp;
                cat->publishers_count++;
                break;
            }
        }

                /* Passage en état actif */
        if (cat->state == CAT_CONFIGURING)
            cat->state = CAT_ACTIVE;

        
        pr_info("succube[%d]: publisher registered\n", minor);

        mutex_unlock(&cat->lock);
        return 0;
    }else if (accmode == O_RDONLY) 
    /* Subscriber */
    {
        pr_info("succube[%d]: open as subscriber\n", minor);

        if (cat->state == CAT_UNUSED) {
            pr_err("succube[%d]: category does not exist\n", minor);
            mutex_unlock(&cat->lock);
            return -ENOENT;
        }

        if (cat->subscribers_count >= cat->max_subscribers) {
            mutex_unlock(&cat->lock);
            return -EUSERS;
        }

        /* Enregistrer le subscriber */
        for (i = 0; i < cat->max_subscribers; i++) {
            if (cat->subscribers[i].filp == NULL) {
                cat->subscribers[i].filp = filp;
                cat->subscribers[i].next = NULL;
                cat->subscribers_count++;
                break;
            }
        }

        if (cat->state == CAT_CONFIGURING)
            cat->state = CAT_ACTIVE;
        
        filp->private_data = cat;

        mutex_unlock(&cat->lock);
        return 0;
    }

    pr_err("succube[%d]: unreachable open case\n", minor);
    mutex_unlock(&cat->lock);
    return -EINVAL;
}




/* =======================
 * PS_WRITE
 * ======================= */
static ssize_t ps_write(struct file *filp,
                        const char __user *buf,
                        size_t size,
                        loff_t *ppos)
{
    struct ps_category *cat;
    char * tmp;
    ssize_t ret;
    int i;
    int is_publisher = 0;
    struct ps_msg * msg;
    

    /* Récupération de la catégorie et tester l'existance de filp en meme temps*/
    cat = filp->private_data;
    if (!cat)
        return -EBADF;

    mutex_lock(&cat->lock);

    // TEST SI LE PREMEIER PUBLISHER APRÈS CREATE FAIT WRITE DIRECTEMENT 
    if (cat->state == CAT_CONFIGURING)
        cat->state = CAT_ACTIVE;

    /* TEST SUR LA TAILLE MIN ET MAX DU MESSAGE (V1-E13, V1-E19) */
    if (size < 1 || size > cat->max_msg_size) {
        ret = -EINVAL;
        mutex_unlock(&cat->lock);
        return ret;
    }

    /* TEST QUE LE FD EST CELUI DU PUBLISHER (SUPPLEMENTAIRE) */
    for (i = 0; i < cat->max_publishers; i++) {
        if (cat->publishers[i] == filp) {
            is_publisher = 1;
            break;
        }
    }

    if (!is_publisher) {
        ret = -EBADF;
        mutex_unlock(&cat->lock);
        return ret;    
    }

    /* TEST SUR LA VALIDITE DU MESSAGE (V1-E12) */
    if (!buf) {
        ret = -EINVAL;
        mutex_unlock(&cat->lock);
        return ret;
    }

    /* Allocation du message FIFO */
    msg = kmalloc(sizeof(struct ps_msg), GFP_KERNEL);
    if (!msg) {
        mutex_unlock(&cat->lock);
        return -ENOMEM;
    }

    
    msg->data = kmalloc(size + 1, GFP_KERNEL);
    if (!msg->data) {
        kfree(msg);
        mutex_unlock(&cat->lock);
        return -ENOMEM;
    }
    
    /* Buffer temporaire */
    tmp = kmalloc(size + 1, GFP_KERNEL);
    if (!tmp) {
        kfree(msg);
        ret = -ENOMEM;
        mutex_unlock(&cat->lock);
        return ret;    
    }
    
    /* copie user → buffer temporaire */
    if (copy_from_user(tmp, buf, size)) {
        kfree(msg);
        kfree(tmp);
        ret = -EFAULT;
        mutex_unlock(&cat->lock);
        return ret;
    }

    /* Pas de '\0' garanti en write() → on le force */

    tmp[size] = '\0';
        
    if (strnlen(tmp, size + 1) != size) {
        kfree(msg);
        kfree(tmp);
        ret = -EINVAL;
        mutex_unlock(&cat->lock);
        return ret;
    }
    
    memcpy(msg->data, tmp, size);
    if (size < cat->max_msg_size)
        msg->data[size] = '\0';
    
    kfree(tmp);
    
    msg->len = size;
    msg->remaining = cat->subscribers_count;
    
    INIT_LIST_HEAD(&msg->link);

    list_add_tail(&msg->link, &cat->queue);


    /* Initialiser la lecture pour les subscribers "à jour" */
    for (i = 0; i < cat->max_subscribers; i++) {
        if (cat->subscribers[i].filp != NULL &&
            cat->subscribers[i].next == NULL) {
            cat->subscribers[i].next = msg;
        }
    }
    

    /* Retourner la taille écrite (V1-E12) */
    ret = size;
    mutex_unlock(&cat->lock);
    return ret;
}


/* =======================
 * PS_READ
 * ======================= */
static ssize_t ps_read(struct file *filp,
                       char __user *buf,
                       size_t size,
                       loff_t *ppos)
{
    struct ps_category *cat;
    struct ps_sub *sub = NULL;
    struct ps_msg *msg;
    struct ps_msg *next;
    ssize_t ret;
    int i;

    /* Récupération de la catégorie et test d'existance de filp en meme temps */
    cat = filp->private_data;
    if (!cat)
        return -EBADF;

    mutex_lock(&cat->lock);

    /* TEST SUR LA TAILLE MIN ET MAX DU MESSAGE (V1-E16, V1-E19) */
    if (size < 1 || size > cat->max_msg_size) {
        ret = -EINVAL;
        mutex_unlock(&cat->lock);
        return ret;
    }

    /* TEST SUR LA VALIDITE DU BUFFER */
    if (!buf) {
        ret = -EINVAL;
        mutex_unlock(&cat->lock);
        return ret;    
    }

    /* TEST QUE LE FD EST CELUI D’UN SUBSCRIBER (SUPPLÉMENTAIRE) */
    for (i = 0; i < cat->max_subscribers; i++) {
        if (cat->subscribers[i].filp == filp) {
            sub = &cat->subscribers[i];
            break;
        }
    }

    if (!sub) {
        ret = -EBADF;
        mutex_unlock(&cat->lock);
        return ret;
    }

    /* Aucun message en attente pour ce subscriber */
    if (sub->next == NULL) {
        /* Queue vide → aucun message */
        if (list_empty(&cat->queue)) {
            mutex_unlock(&cat->lock);
            return -ENOMSG;
        }
        /* Queue non vide mais déjà tout lu */
        mutex_unlock(&cat->lock);
        return -EAGAIN;
    }

    msg = sub->next;

    /* TESTER LA CORRESPONDANCE DE LA TAILLE DEMANDÉE (V1-E15, V1-E18) */
    if (size != msg->len) {
        ret = -EINVAL;
        mutex_unlock(&cat->lock);
        return ret;
    }

    /* Copier le message vers l’espace utilisateur */
    if (copy_to_user(buf, msg->data, size)) {
        ret = -EFAULT;
        mutex_unlock(&cat->lock);
        return ret;
    }

    /* Avancer le pointeur du subscriber */
    if (msg->link.next != &cat->queue)
        next = list_entry(msg->link.next, struct ps_msg, link);
    else
        next = NULL;

    sub->next = next;

    /* Marquer ce message comme lu par ce subscriber */
    msg->remaining--;

    while (!list_empty(&cat->queue)) {
        struct ps_msg *head;

        head = list_first_entry(&cat->queue, struct ps_msg, link);
        if (head->remaining > 0)
            break;

        /* Retirer et libérer le message */
        list_del(&head->link);
        kfree(head->data);
        kfree(head);
    }



    /* Retourner la taille lue (V1-E15) */
    ret = size;

    mutex_unlock(&cat->lock);
    return ret;
}





/* =======================
 * PS_CLOSE (CLOSE)
 * ======================= */
static int ps_close(struct inode *inode, struct file *filp)
{
    struct ps_category *cat;
    struct ps_sub *sub = NULL;
    struct ps_msg *msg;
    struct ps_msg *head;
    int i;

    /* Récupération de la catégorie */
    cat = filp->private_data;
    if (!cat)
        return -EBADF;

    mutex_lock(&cat->lock);

    /* =========================
     * Cas publisher
     * ========================= */
    for (i = 0; i < cat->max_publishers; i++) {
        if (cat->publishers[i] == filp) {
            cat->publishers[i] = NULL;
            cat->publishers_count--;
            filp->private_data = NULL;
            mutex_unlock(&cat->lock);
            return 0;
        }
    }

    /* =========================
     * Cas subscriber
     * ========================= */
    for (i = 0; i < cat->max_subscribers; i++) {
        if (cat->subscribers[i].filp == filp) {
            sub = &cat->subscribers[i];
            break;
        }
    }

    if (!sub) {
        mutex_unlock(&cat->lock);
        return -EBADF;
    }

    /* =========================
     * Retirer la dette de lecture
     * ========================= */
    msg = sub->next;
    while (msg) {
        msg->remaining--;

        if (msg->link.next != &cat->queue)
            msg = list_entry(msg->link.next, struct ps_msg, link);
        else
            msg = NULL;
    }

    /* Retirer le subscriber */
    sub->filp = NULL;
    sub->next = NULL;
    cat->subscribers_count--;

    /* =========================
     * Nettoyage FIFO (V3-E1)
     * ========================= */
    while (!list_empty(&cat->queue)) {
        head = list_first_entry(&cat->queue, struct ps_msg, link);
        if (head->remaining > 0)
            break;

        list_del(&head->link);
        kfree(head->data);
        kfree(head);
    }

    filp->private_data = NULL;

    mutex_unlock(&cat->lock);
    return 0;
}


/* =======================
 * PS_IOCTL (V2)
 * ======================= */

static long ps_ioctl(struct file *filp,
                     unsigned int cmd,
                     unsigned long arg)
{
    struct ps_category *cat;
    int value;
    int i;
    struct file *saved_pub;

    /* Récupération de la catégorie */
    cat = filp->private_data;
    if (!cat)
        return -EBADF;

    mutex_lock(&cat->lock);

    /* V2-E4 / V3 : ioctl uniquement en CONFIGURING */
    if (cat->state != CAT_CONFIGURING) {
        mutex_unlock(&cat->lock);
        return -EPERM;
    }

    /* Valeur invalide */
    if (arg <= 0) {
        mutex_unlock(&cat->lock);
        return -EINVAL;
    }

    value = (int)arg;

    switch (cmd) {

    case PS_MSGSIZE:

        if (value <= 0) {
            mutex_unlock(&cat->lock);
            return -EINVAL;
        }

        cat->max_msg_size = value;

        mutex_unlock(&cat->lock);
        return 0;


    case PS_NPUBLISHER:

        if (value <= 0) {
            mutex_unlock(&cat->lock);
            return -EINVAL;
        }

        /* Sauvegarde du publisher créateur */
        saved_pub = cat->publishers[0];

        kfree(cat->publishers);
        cat->publishers = kmalloc(sizeof(struct file *) * value, GFP_KERNEL);
        if (!cat->publishers) {
            mutex_unlock(&cat->lock);
            return -ENOMEM;
        }

        cat->publishers[0] = saved_pub;
        for (i = 1; i < value; i++)
            cat->publishers[i] = NULL;

        cat->max_publishers = value;

        mutex_unlock(&cat->lock);
        return 0;


    case PS_NSUBSCRIBER:

        if (value <= 0) {
            mutex_unlock(&cat->lock);
            return -EINVAL;
        }

        kfree(cat->subscribers);
        cat->subscribers = kmalloc(sizeof(struct ps_sub) * value, GFP_KERNEL);
        if (!cat->subscribers) {
            mutex_unlock(&cat->lock);
            return -ENOMEM;
        }

        for (i = 0; i < value; i++) {
            cat->subscribers[i].filp = NULL;
            cat->subscribers[i].next = NULL;
        }

        cat->max_subscribers = value;


        mutex_unlock(&cat->lock);
        return 0;

    default:
        mutex_unlock(&cat->lock);
        return -EINVAL;
    }
}



/* =======================
 * File operations
 * ======================= */
static const struct file_operations ps_fops = {
    .owner = THIS_MODULE,
    .open  = ps_open,
    .read = ps_read,
    .write = ps_write,
    .release = ps_close,
    .unlocked_ioctl = ps_ioctl,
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
    cdev_init(&ps_dev.cdev, &ps_fops);
    ret = cdev_add(&ps_dev.cdev, dev_number, MAX_CATEGORIES);
    if (ret < 0){
        unregister_chrdev_region(dev_number, MAX_CATEGORIES);
        return ret;
    }

    /* Création de la classe */
    ps_class = class_create(THIS_MODULE, CLASS_NAME);
    if (IS_ERR(ps_class)) {
        ret = PTR_ERR(ps_class);
        cdev_del(&ps_dev.cdev);
        unregister_chrdev_region(dev_number, MAX_CATEGORIES);
        return ret;
    }


    /* Création des fichiers /dev */
    for (i = 0; i < MAX_CATEGORIES; i++) {
        struct device *d = device_create(ps_class, NULL,
                      MKDEV(MAJOR(dev_number), i),
                      NULL,
                      "succube%d", i);
        if (IS_ERR(d)) { 
            ret = PTR_ERR(d); 
            
            while (--i >= 0)
                device_destroy(ps_class, MKDEV(MAJOR(dev_number), i));
            class_destroy(ps_class);
            cdev_del(&ps_dev.cdev);
            unregister_chrdev_region(dev_number, MAX_CATEGORIES);
 
            return ret; 
        }

        INIT_LIST_HEAD(&ps_dev.categories[i].queue);

        ps_dev.categories[i].minor = i;
        ps_dev.categories[i].state = CAT_UNUSED;
        mutex_init(&ps_dev.categories[i].lock);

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
        struct ps_category *cat = &ps_dev.categories[i];
        struct ps_msg *msg, *tmp;

        mutex_lock(&cat->lock);

        /* Ne libérer que si la catégorie a été réellement créée */
        if (cat->state != CAT_UNUSED) {

            /* Vider la FIFO */
            list_for_each_entry_safe(msg, tmp, &cat->queue, link) {
                list_del(&msg->link);
                kfree(msg->data);
                kfree(msg);
            }

            kfree(cat->publishers);
            kfree(cat->subscribers);

            cat->publishers = NULL;
            cat->subscribers = NULL;
            cat->publishers_count = 0;
            cat->subscribers_count = 0;
            cat->max_publishers = 0;
            cat->max_subscribers = 0;
            cat->max_msg_size = 0;
            cat->state = CAT_UNUSED;
        }

        mutex_unlock(&cat->lock);

        device_destroy(ps_class, MKDEV(MAJOR(dev_number), i));
    }

    class_destroy(ps_class);
    cdev_del(&ps_dev.cdev);
    unregister_chrdev_region(dev_number, MAX_CATEGORIES);

    pr_info("succube: module unloaded\n");
}


module_init(succube_init);
module_exit(succube_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Succube Project");
MODULE_DESCRIPTION("Succube V2 - Publisher/Subscriber driver");