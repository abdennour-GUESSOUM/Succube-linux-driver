#include "utils.h"

// EMFILE = too many open files

static category_t* fd_table[MAX_FD];

int fd_alloc(category_t* cat)
{

    for (int fd = 0; fd < MAX_FD; fd++) {

        if (fd_table[fd] == NULL) {

            /* Associer ce FD à la catégorie */
            fd_table[fd] = cat;

            return fd;   /* FD = index du tableau */
        }
    }

    /* Plus de FDs disponibles */
    return -1;
}


category_t* fd_get_category(int fd)
{
    /* FD hors limites */
    if (fd < 0 || fd >= MAX_FD) {
        return NULL;
    }
    /* FD non utilisé */
    if (fd_table[fd] == NULL) {
        return NULL;
    }
    /* FD valide → retourne la catégorie associée */
    return fd_table[fd];
}




void fd_free(int fd) {
    fd_table[fd] = NULL;
}
