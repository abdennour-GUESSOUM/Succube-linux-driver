#include "utils.h"

static fd_entry_t fd_table[MAX_FD];

int fd_alloc(category_t* cat, int is_pub, int sub_idx) {
    // TODO : chercher une case fd_table libre et l'initialiser
    for (int i = 0; i < MAX_FD; i++) {

        if (!fd_table[i].used) {

            // Marquer comme utilisé
            fd_table[i].used = 1;

            // Associer la catégorie
            fd_table[i].cat = cat;

            // Renseigner role
            fd_table[i].is_publisher = is_pub;
            fd_table[i].subscriber_index = sub_idx;   // -1 si publisher

            return i; // FD = index du tableau
        }
    }

    // Plus de FDs disponibles
    errno = EMFILE; // trop de fichiers ouverts
    return -1;

}

fd_entry_t* fd_get(int fd) {
    // TODO : valider fd et retourner son entrée ou NULL
    if (fd < 0 || fd >= MAX_FD) {
        return NULL;
    }
    if (!fd_table[fd].used) {
        return NULL;
    }
    return &fd_table[fd];

}

void fd_free(int fd) {
    // TODO : remettre fd_table[fd].used = 0
}
