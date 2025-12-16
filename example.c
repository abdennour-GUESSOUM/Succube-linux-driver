#include <stdio.h>
#include <string.h>
#include "pubsub.h"

int main(void)
{
    int fd_pub;
    int fd_sub;
    char buffer[16];
    int ret;

    printf("=== Exemple Succube V1 ===\n");

    /* Création de la catégorie par le publisher */
    fd_pub = open("example_cat", O_CREAT, 0644);
    if (fd_pub < 0) {
        perror("open (publisher)");
        return 1;
    }

    printf("Publisher : catégorie créée\n");

    /* Écriture d’un message */
    ret = write(fd_pub, "HELLO", 5);
    if (ret < 0) {
        perror("write");
        return 1;
    }

    printf("Publisher : message écrit\n");

    /* Ouverture de la catégorie par un subscriber */
    fd_sub = open("example_cat", O_RDONLY, 0);
    if (fd_sub < 0) {
        perror("open (subscriber)");
        return 1;
    }

    printf("Subscriber : catégorie ouverte\n");

    /* Lecture du message */
    ret = read(fd_sub, buffer, 5);
    if (ret < 0) {
        perror("read");
        return 1;
    }

    buffer[ret] = '\0';  // pour affichage uniquement
    printf("Subscriber : message lu = \"%s\"\n", buffer);

    /* Fermeture */
    close(fd_sub);
    close(fd_pub);

    printf("=== Fin de l'exemple ===\n");
    return 0;
}
