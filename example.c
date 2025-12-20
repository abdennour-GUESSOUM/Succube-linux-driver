#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

#define DEVICE "/dev/succube42"

int main(void)
{
    int fd_pub, fd_sub;
    const char *msg = "MSG";
    char buffer[4] = {0};

    printf("=== Example : séquence simple Pub/Sub ===\n");

    /* 1. Création de la catégorie */
    printf("[1] Création de la catégorie %s...\n", DEVICE);
    fd_pub = open(DEVICE, O_CREAT, 0644);
    if (fd_pub < 0) {
        perror("open (O_CREAT)");
        return 1;
    }
    close(fd_pub);

    /* 2. Ouverture publisher */
    printf("[2] Ouverture du publisher...\n");
    fd_pub = open(DEVICE, O_WRONLY, 0);
    if (fd_pub < 0) {
        perror("open publisher");
        return 1;
    }

    /* 3. Ouverture subscriber */
    printf("[3] Ouverture du subscriber...\n");
    fd_sub = open(DEVICE, O_RDONLY, 0);
    if (fd_sub < 0) {
        perror("open subscriber");
        close(fd_pub);
        return 1;
    }

    /* 4. Écriture */
    printf("[4] Écriture du message : \"%s\"\n", msg);
    ssize_t w = write(fd_pub, msg, strlen(msg));
    if (w < 0) {
        perror("write");
        goto cleanup;
    }
    printf("    -> %zd octets écrits\n", w);

    /* 5. Lecture */
    printf("[5] Lecture du message...\n");
    ssize_t r = read(fd_sub, buffer, strlen(msg));
    if (r < 0) {
        perror("read");
        goto cleanup;
    }
    printf("    -> %zd octets lus : \"%s\"\n", r, buffer);

cleanup:
    /* 6. Nettoyage */
    printf("[6] Fermeture des descripteurs\n");
    close(fd_sub);
    close(fd_pub);

    printf("=== Fin de l'exemple ===\n");
    return 0;
}
