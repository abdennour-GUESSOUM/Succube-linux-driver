#include "utils.h"
#include <fcntl.h>      // pour O_CREAT, O_RDONLY, etc.
#include <unistd.h>

int open(char* p_categorie, int p_options, int p_mode) {

    if (p_options != O_CREAT && 
        p_options != O_RDONLY && 
        p_options != O_WRONLY) 
    {
        errno = EINVAL;
        return -1;
    }

    category_t* cat = categ_find(p_categorie);

     if (p_options == O_CREAT) {

        // Si la catégorie existe déjà → erreur (V1-E8)
        if (cat != NULL) {
            errno = EEXIST;
            return -1;
        }
         // Création (V1-E7)
        category_t* new_cat = categ_create(p_categorie, p_mode);
        if (new_cat == NULL) {
            errno = ENOMEM;
            return -1;
        }

        // Allocation d’un FD pour le publisher (V1-E1)
        int fd = fd_alloc(new_cat, 1, -1);
        new_cat->publisher_fd = fd;
        return fd;

         /*
    ---------------------------------------------------
    CAS 2 : O_WRONLY → ouvrir une catégorie existante
             comme publisher
    ---------------------------------------------------
    */
    if (p_options == O_WRONLY) {

        // Catégorie inexistante → erreur (V1-E5)
        if (cat == NULL) {
            errno = ENOENT;
            return -1;
        }

        // Un publisher existe déjà → interdit (publisher unique)
        if (cat->publisher_fd != -1) {
            errno = EBUSY;    // ressource déjà occupée
            return -1;
        }

        // Allocation FD pour ce publisher (V1-E1)
        int fd = fd_alloc(cat, 1, -1);
        cat->publisher_fd = fd;
        return fd;
    }
        /*
    ---------------------------------------------------
    CAS 3 : O_RDONLY → ouvrir une catégorie existante
             comme subscriber
    ---------------------------------------------------
    */
    if (p_options == O_RDONLY) {

        // Catégorie inexistante → erreur (V1-E5)
        if (cat == NULL) {
            errno = ENOENT;
            return -1;
        }

        // Max 4 subscribers (V1-E3)
        if (cat->subscribers_count >= MAX_SUBSCRIBERS) {
            errno = ENOSPC;  // plus de place
            return -1;
        }

        // Allouer un FD subscriber (V1-E2)
        int sub_index = cat->subscribers_count++;
        int fd = fd_alloc(cat, 0, sub_index);
        cat->subscribers_fd[sub_index] = fd;

        return fd;
    }
    
    }

    // Cas O_CREAT : créer une catégorie
    // Cas O_WRONLY : ouvrir en publisher
    // Cas O_RDONLY : ouvrir en subscriber
    // Sinon : erreur


    // Voir les exigences V1-E1 à V1-E8
}

int write(int p_fd, char* p_message, int p_size) {
    // 1. retrouver fd_entry
    // 2. vérifier que c'est un publisher
    // 3. vérifier la taille
    // 4. copier le message dans cat->last_msg
    // 5. reset msg_read[]
    // 6. retourner p_size
}

int read(int p_fd, char* p_message, int p_size) {
    // 1. retrouver fd_entry
    // 2. vérifier que c'est un subscriber
    // 3. vérifier p_size
    // 4. vérifier que message dispo
    // 5. vérifier msg_read[idx] == 0
    // 6. copier message
    // 7. marquer msg_read[idx] = 1
    // 8. retourner nb d'octets lus
}

int close(int p_fd) {
    // 1. retrouver fd_entry
    // 2. si publisher → cat->publisher_fd = -1
    // 3. si subscriber → réduire subscribers_count
    // 4. fd_free(p_fd)
    // 5. retourner 0
}

int ioctl(int p_fd, int p_request, int p_options) {
    // V1: retourne toujours -1 (V1-E9)
    errno = EINVAL;
    return -1;
}
