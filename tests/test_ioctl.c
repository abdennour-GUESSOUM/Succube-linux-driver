#include "unity/unity.h"
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/ioctl.h>

// Commandes ioctl V2
#define PS_MSGSIZE       _IOW('P', 1, int)
#define PS_NPUBLISHER    _IOW('P', 2, int)
#define PS_NSUBSCRIBER   _IOW('P', 3, int)

/* ============================================
 * TESTS IOCTL V1 - CAS NOMINAL (DÉSACTIVÉ pour V2)
 * ============================================ */

// Test V1 commenté car ioctl fonctionne en V2
/*
void test_TC_V1_IOCTL_001(void) {
    int fd = open("/dev/succube0", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    int ret = ioctl(fd, 1, 2048);
    TEST_ASSERT_EQUAL(-1, ret);
    TEST_ASSERT_EQUAL(ENOSYS, errno);
    
    close(fd);
}
*/

/* ============================================
 * TESTS IOCTL V2 - CAS NOMINAUX
 * ============================================ */

void test_TC_V2_IOCTL_001(void) {
    // TC-V2-IOCTL-001: Modification taille max messages
    int fd = open("/dev/succube0", O_CREAT | O_WRONLY, 0644);//1. fd_creator = open("/dev/succube0", O_CREAT, 0644)
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    int ret = ioctl(fd, PS_MSGSIZE, 2048);//2. ret = ioctl(fd_creator, PS_MSGSIZE, 2048)
    TEST_ASSERT_EQUAL(0, ret);
    
    // Vérifier que write de 2000 octets réussit
    char buf[2000];
    memset(buf, 'A', 2000);
    ssize_t n = write(fd, buf, 2000);
    TEST_ASSERT_EQUAL(2000, n);//3. Vérifier que write de 2000 octets réussit

    
    close(fd);// doit retourner 0 (succès), write(2000 octets) retourne 200
}

void test_TC_V2_IOCTL_002(void) {
    // TC-V2-IOCTL-002: Modification nombre max publishers
    int fd = open("/dev/succube1", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    int ret = ioctl(fd, PS_NPUBLISHER, 20); //Modification du nombre maximum de publishers (PS_NPUBLISHER)

    TEST_ASSERT_EQUAL(0, ret);//succes pour ici retourne 0 succes
    
    // Ouvrir 20 publishers
    int fds[20];
    for (int i = 0; i < 20; i++) {
        fds[i] = open("/dev/succube1", O_WRONLY, 0);
        TEST_ASSERT_GREATER_OR_EQUAL(0, fds[i]); //20 ouvertures reussies
    }
    
    // 21ème échoue
    int fd21 = open("/dev/succube1", O_WRONLY, 0);
    TEST_ASSERT_EQUAL(-1, fd21);
    TEST_ASSERT_EQUAL(EUSERS, errno);//21eme ouverture echoue avec EUSERS
    
    for (int i = 0; i < 20; i++) close(fds[i]);
    close(fd);
}

void test_TC_V2_IOCTL_003(void) {
    // TC-V2-IOCTL-003: Modification nombre max subscribers
    int fd = open("/dev/succube2", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    int ret = ioctl(fd, PS_NSUBSCRIBER, 15);
    TEST_ASSERT_EQUAL(0, ret); //succss ici retourne 0 succes
    
    // Ouvrir 15 subscribers
    int fds[15];
    for (int i = 0; i < 15; i++) {
        fds[i] = open("/dev/succube2", O_RDONLY, 0);
        TEST_ASSERT_GREATER_OR_EQUAL(0, fds[i]); //15 ouvertures reussies
    }
    
    // 16ème échoue
    int fd16 = open("/dev/succube2", O_RDONLY, 0);
    TEST_ASSERT_EQUAL(-1, fd16);
    TEST_ASSERT_EQUAL(EUSERS, errno);//16 rejete error EUSERS
    
    for (int i = 0; i < 15; i++) close(fds[i]);
    close(fd);
}

void test_TC_V2_IOCTL_004(void) {
    // TC-V2-IOCTL-004: Configuration multiple
    int fd = open("/dev/succube3", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    int ret1 = ioctl(fd, PS_MSGSIZE, 4096);
    int ret2 = ioctl(fd, PS_NPUBLISHER, 5);
    int ret3 = ioctl(fd, PS_NSUBSCRIBER, 8);
    
    TEST_ASSERT_EQUAL(0, ret1); //succes ici retourne 0 succes
    TEST_ASSERT_EQUAL(0, ret2); //succes ici retourne 0 succes
    TEST_ASSERT_EQUAL(0, ret3); // succes ici retourne 0 succes
    
    close(fd);
}

void test_TC_V2_IOCTL_005(void) {
    // TC-V2-IOCTL-005: Valeurs par défaut sans ioctl
    int fd = open("/dev/succube4", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd); //catégorie cree succes
    
    // Écrire 1024 octets (défaut)
    char buf[1024];
    memset(buf, 'B', 1024);
    ssize_t n = write(fd, buf, 1024);
    TEST_ASSERT_EQUAL(1024, n); //write de 1024 octets reussi (defaut)
    
    // Ouvrir 10 publishers (défaut)
    int fds[10];
    for (int i = 0; i < 10; i++) {
        fds[i] = open("/dev/succube4", O_WRONLY, 0);
        TEST_ASSERT_GREATER_OR_EQUAL(0, fds[i]); //10 ouvertures reussies
    }
    
    for (int i = 0; i < 10; i++) close(fds[i]);
    close(fd);
}

/* ============================================
 * TESTS IOCTL V2 - GESTION ERREURS
 * ============================================ */

void test_TC_V2_IOCTL_E001(void) {
    // TC-V2-IOCTL-E001: ioctl après ouverture subscriber
    int fd = open("/dev/succube5", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd); //creation catégorie succes
    
    int fd_sub = open("/dev/succube5", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub); //subscriber ouvert succes
    
    int ret = ioctl(fd, PS_MSGSIZE, 2048);//essaie de modification de la catégorie apres ouverture subscriber
    TEST_ASSERT_EQUAL(-1, ret);
    TEST_ASSERT_EQUAL(EACCES, errno); //error EACCES attendu
    
    close(fd_sub);
    close(fd);
}

void test_TC_V2_IOCTL_E002(void) {
    // TC-V2-IOCTL-E002: ioctl après 2ème publisher
    int fd1 = open("/dev/succube6", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd1);
    
    int fd2 = open("/dev/succube6", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd2);
    
    int ret = ioctl(fd1, PS_MSGSIZE, 2048);//ioctl possible que apres un ocreate + flag donc error ici
    TEST_ASSERT_EQUAL(-1, ret);
    TEST_ASSERT_EQUAL(EACCES, errno);// error EACCES attendu
    
    close(fd2);
    close(fd1);
}

void test_TC_V2_IOCTL_E003(void) {
    // TC-V2-IOCTL-E003: Valeur négative
    int fd = open("/dev/succube7", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    int ret = ioctl(fd, PS_MSGSIZE, -100);//valeur negative pas acceptable
    TEST_ASSERT_EQUAL(-1, ret);
    TEST_ASSERT_EQUAL(EINVAL, errno);//error EINVAL attendu
    
    close(fd);
}

void test_TC_V2_IOCTL_E004(void) {
    // TC-V2-IOCTL-E004: Valeur zéro
    int fd = open("/dev/succube8", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    int ret = ioctl(fd, PS_MSGSIZE, 0);//error ici car valeur 0 pas acceptable
    TEST_ASSERT_EQUAL(-1, ret);
    TEST_ASSERT_EQUAL(EINVAL, errno);
    
    close(fd);
}

void test_TC_V2_IOCTL_E005(void) {
    // TC-V2-IOCTL-E005: Commande inconnue
    int fd = open("/dev/succube1", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    int ret = ioctl(fd, 0x9999, 100);
    TEST_ASSERT_EQUAL(-1, ret);
    TEST_ASSERT_EQUAL(EINVAL, errno);
    
    close(fd);
}

void test_TC_V2_IOCTL_E006(void) {
    // TC-V2-IOCTL-E006: ioctl sans O_CREAT (catégorie existante)
    int fd_create = open("/dev/succube2", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_create);
    close(fd_create);
    
    int fd = open("/dev/succube2", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    int ret = ioctl(fd, PS_MSGSIZE, 2048);
    TEST_ASSERT_EQUAL(-1, ret);
    TEST_ASSERT_EQUAL(EACCES, errno);
    
    close(fd);
}

void test_TC_V2_IOCTL_E007(void) {
    // TC-V2-IOCTL-E007: ioctl avec fd invalide
    int ret = ioctl(-1, PS_MSGSIZE, 2048);
    TEST_ASSERT_EQUAL(-1, ret);
    TEST_ASSERT_EQUAL(EBADF, errno);
}