#include "utils.h"

static category_t categories[MAX_CATEGORIES];

category_t* categ_find(const char* name) {
    // TODO: rechercher la catégorie par son nom
    for (int i = 0; i < MAX_CATEGORIES; i++) {
        if (categories[i].exists &&
            strcmp(categories[i].name, name) == 0)
        {
            return &categories[i];
        }
    }
    return NULL;   // non trouvée

}

category_t* categ_create(const char* name, int mode) {
    for (int i = 0; i < MAX_CATEGORIES; i++) {

        if (!categories[i].exists) {

            // Marquer comme existante
            categories[i].exists = 1;

            // Copier le nom
            strncpy(categories[i].name, name, sizeof(categories[i].name));
            categories[i].name[sizeof(categories[i].name) - 1] = '\0';

            // Initialiser les champs
            categories[i].last_msg_size = 0;
            categories[i].publisher_fd = -1;
            categories[i].subscribers_count = 0;
            categories[i].mode = mode;

            for (int j = 0; j < MAX_SUBSCRIBERS; j++) {
                categories[i].subscribers_fd[j] = -1;
                categories[i].msg_read[j] = 0;
            }

            return &categories[i];
        }
    }

    // Aucune place disponible
    return NULL;
}


void categ_reset_read_flags(category_t* cat) {
    // TODO: mettre tous les msg_read[] à 0
}
