#include "utils.h"
#include "pubsub.h"
#include <string.h>

//REMARQUE : chaque exigence est mentionnée au moment de sa réalisation V1-E20 qui est implicitement incluse dans la conception 

//GESTION DES ERRNO (V1-E22)
//------------
//EINVAL = invalid argument
//EEXIST = file exists
//ENOMEM = out of memory
//ENOENT = no such file or directory
//EBUSY = device or ressource busy
//EUSERS = too many users
//EBADF = bad file number
//ENOMSG = no message of desired type
//EAGAIN = try again
//ENAMETOOLONG = file name too long 

// TODOS :
// VERIFIER QUE P_MODE N'EST PAS NULL 
// REVOIR LE TRUC DE MAX DE SORTE QU'IL SOIT DYNAMIQUE S'IL LE FAUT ------------DONE(on en a pas besoin)
// REVOIR L'EXCLUSION MUTUELLE S'IL LE FAUT EN CAS D'INTERRUPTIONS
// REVOIR LQUE LA TAILLE DE P_SIZE = STRLENGHT(P_MESSAGE)-----------------------DONE
// REVOIR LA GESION DU \0----------------------------------DONE
// ECRIRE LA DOCUMENTATION

/***********************OPEN*********************/
int open(char* p_categorie, int p_options, int p_mode) {
//TEST SUR LE NOM DE LA CATEGORIE
    if (p_options != O_CREAT && 
    p_options != O_RDONLY && 
    p_options != O_WRONLY) 
{
    errno = EINVAL;
    return -1;
}
    if (p_categorie == NULL || p_categorie[0] == '\0') {
        errno = EINVAL;
        return -1;
    }
    if (strlen(p_categorie) >= sizeof(((category_t*)0)->name)){
        errno = ENAMETOOLONG;
        return -1;
    }

//TEST SUR LES OPTIONS (V1-E6)
    if (p_options != O_CREAT && 
        p_options != O_RDONLY && 
        p_options != O_WRONLY) 
    {
        errno = EINVAL;
        return -1;
    }

    // Vérification des flags invalides (V1-E6)
    if ((p_options & O_RDONLY) && (p_options & O_WRONLY)) {
        errno = EINVAL;
        return -1;
    }

    category_t* cat = categ_find(p_categorie);

    //********************
     if (p_options == O_CREAT) {

        // TEST SI LA CATEGORIE EXISTE (V1-E8)
        if (cat != NULL) {
            errno = EEXIST;
            return -1;
        }
        
        // TEST SUR LA CREATION D'UNE CATEGORIE, ALLOCATION ET RETOUR DU FD (V1-E7)
        category_t* new_cat = categ_create(p_categorie, p_mode);
        if (new_cat == NULL) {
            errno = ENOMEM;
            return -1;
        }
        int fd = fd_alloc(new_cat);
        if (fd < 0){
            errno = EMFILE;
            return -1;
        }
        new_cat->publisher_fd = fd;
        return fd;
    }
    
    
    //********************
    if (p_options == O_WRONLY) {

        // TEST SI LA CATEGORIE EXISTE (V1-E5)
        if (cat == NULL) {
            errno = ENOENT;
            return -1;
        }

        // TEST SI UN PUBLISHER EST UNIQUE POUR LA CATETGORIE (SUPPLEMENTAIRE)
        if (cat->publisher_fd != -1) {
            errno = EBUSY;    
            return -1;
        }

        // TEST SUR ALLOCATION ET LE RETOUR DE FD (V1-E1)
        int fd = fd_alloc(cat);
        if (fd < 0){
            errno = EMFILE;
            return -1;
        }
        cat->publisher_fd = fd;
        return fd;
    }
        
    //********************
    if (p_options == O_RDONLY) {

        // TEST SI LA CATEGORIE EXISTE (V1-E5)
        if (cat == NULL) {
            errno = ENOENT;
            return -1;
        }

        // TEST SUR LE NOMBRE MAX DE SUBSCRIBERS (V1-E3)
        if (cat->subscribers_count >= MAX_SUBSCRIBERS) {
            errno = EUSERS; 
            return -1;
        }

        // TEST SUR ALLOCATION ET LE RETOUR DE FD (V1-E2)
        int fd = fd_alloc(cat);
        if (fd < 0){
            errno = EMFILE;
            return -1;
        }
        for (int i =0; i< MAX_SUBSCRIBERS; i++){
            if(cat->subscribers_fd[i]== -1){
                cat->subscribers_fd[i] = fd;
                break;
            }
        }
        cat->subscribers_count++;
        
        return fd;
    }

    errno = EINVAL;
    return -1;
}


/***********************WRITE*********************/
int write(int p_fd, char* p_message, int p_size)
{
    category_t* cat;

    // TEST L'EXISTANCE DE FD (V1-E14)
    cat = fd_get_category(p_fd);
    if (!cat) {
        errno = EBADF;
        return -1;
    }

    // TEST SUR LA TAILLE MIN ET MAX DU MESSAGE  (V1-E13, V1-E19)
    if (p_size < 1 || p_size > MAX_MSG_SIZE ) {
        errno = EINVAL;
        return -1;
    }

    // TEST QUE LE FD EST CELUI DU PUBLISHER (SUPPLEMENTAIRE)
    if (cat->publisher_fd != p_fd) {
        errno = EBADF;
        return -1;
    }

    //TEST SUR LA VALIDITE DU MESSAGE ET ECRITURE DU MESSAGE(V1-E12)
    if (p_message == NULL || p_size != (int) strlen(p_message)) {
        errno = EINVAL;
        return -1;
    }
    strncpy(cat->last_msg, p_message, p_size);
    cat->last_msg[p_size] = '\0';
    
    cat->last_msg_size = p_size;
    
    // Réinitialiser la lecture des subscribers
    for (int i = 0; i < MAX_SUBSCRIBERS; i++) {
        cat->msg_read[i] = 0;
    }
    
    // Retourner la taille écrite (V1-E12)
    return strlen(cat->last_msg) ;
}



/***********************READ*********************/ 
int read(int p_fd, char* p_message, int p_size)
{
    int sub_idx = -1;

    // TEST L'EXISTANCE DE FD (V1-E17)
    category_t* cat = fd_get_category(p_fd);
    if (!cat) {
        errno = EBADF;
        return -1;
    }

    // TEST SUR LA TAILLE MIN ET MAX DU MESSAGE  (V1-E16, V1-E19)
    if (p_size < 1 || p_size > MAX_MSG_SIZE) {
        errno = EINVAL;
        return -1;
    }

    //TEST SUR LA VALIDITE DU MESSAGE ET ECRITURE DU MESSAGE (SUPPLÉMENTAIRE)
    if (p_message == NULL) {
        errno = EINVAL;
        return -1;
    }

    // TEST QUE LE FD EST CELUI D'UN DES SUBSCRIBERS (SUPPLÉMENTAIRE)
    for (int i = 0; i < MAX_SUBSCRIBERS; i++) {
        if (cat->subscribers_fd[i] == p_fd) {
            sub_idx = i;
            break;
        }
    }
    if (sub_idx == -1) {
        errno = EBADF;
        return -1;
    }

    // TESTER L'EXISTENCE D'UN MESSAGE (SUPPLÉMENTAIRE)
    if (cat->last_msg_size == 0) {
        errno = ENOMSG;
        return -1;
    }

    // TESTER LA LECTURE UNIQUE (SUPPLÉMENTAIRE) 
    if (cat->msg_read[sub_idx]) {
        errno = EAGAIN;
        return -1;
    }

    // TESTER LA CORRESPONDANCE DE LA TAILLE DEMANDÉE (V1-E15, V1-E18)
    if (p_size != cat->last_msg_size) {
        errno = EINVAL;
        return -1;
    }

    // Copier le message
    //memcpy(p_message, cat->last_msg, cat->last_msg_size + 1); 
    memcpy(p_message, cat->last_msg, cat->last_msg_size);

    // Mettre à jour la lecture du subscriber
    cat->msg_read[sub_idx] = 1;

    // Retourner la taille lue (V1-E15, V1-E15)
    //return strlen(p_message);
    return p_size;
}


/***********************CLOSE*********************/
int close(int p_fd)
{
    category_t* cat;
    int i;

    // TESTER L'EXISTANCE DU FD (V1-E11)
    cat = fd_get_category(p_fd);
    if (!cat) {
        errno = EBADF;
        return -1;
    }

    // suppression si publisher
    if (cat->publisher_fd == p_fd) {
        cat->publisher_fd = -1;
    }
    else {
        // suppression si subscriber
        for (i = 0; i < MAX_SUBSCRIBERS; i++) {
            if (cat->subscribers_fd[i] == p_fd) {

                cat->subscribers_fd[i] = -1;
                cat->msg_read[i] = 0;
                cat->subscribers_count--;

                break;
            }
        }
        // TEST QUE LE FD TROUVÉ EST NI PUBLISHER NI SUBSCRIBER : ORPHELIN (SUPPLÉMENTAIRE)
        if (i == MAX_SUBSCRIBERS) {
            errno = EBADF;
            return -1;
        }
    }

    // Libérer le FD
    fd_free(p_fd);

    // Retourner le succés (V1-E10)
    return 0;
}


int ioctl(int p_fd, int p_request, int p_options) {
    // Retourner toujours -1 (V1-E9)
    (void)p_fd;
    (void)p_request;
    (void)p_options;
    errno = ENOSYS;
    return -1;
}
