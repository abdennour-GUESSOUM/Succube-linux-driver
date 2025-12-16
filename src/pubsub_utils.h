#ifndef PUBSUB_UTILS_H
#define PUBSUB_UTILS_H

#include <linux/cdev.h>
#include <linux/mutex.h>

#define PS_MAX_CATEGORIES 16

/* États d’une catégorie */
typedef enum {
    CAT_UNUSED = 0,
    CAT_CONFIGURING,
    CAT_ACTIVE
} cat_state_t;

/* Structure catégorie (canal) */
struct ps_category {
    cat_state_t state;

    /* Paramètres configurables (V2) */
    size_t max_msg_size;      /* défaut 1024 */
    int max_publishers;       /* défaut 10 */
    int max_subscribers;      /* défaut 10 */

    /* Compteurs */
    int nb_publishers;
    int nb_subscribers;

    struct mutex lock;
};

/* Structure globale du pilote */
struct ps_driver {
    dev_t dev_base;
    struct cdev cdev;
    struct class *class;

    struct ps_category categories[PS_MAX_CATEGORIES];
};

extern struct ps_driver ps;

#endif
