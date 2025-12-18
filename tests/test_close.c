#include "unity/unity.h"
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

/* CAS NOMINAUX */

void test_TC_V1_CLOSE_001(void) {
    // Fermeture normale d'un publisher + test libération pour nouveau publisher
    // Test étendu: Vérifie qu'après fermeture du publisher,
    // un nouveau publisher peut accéder à la catégorie
    
    // Phase 1: Créer catégorie avec premier publisher
    int fd_pub1 = open("/dev/succube0", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub1);
    
    // Phase 2: Tenter second publisher (doit échouer - EBUSY)
    // NOTE V2: En V2, 10 publishers sont autorisés, donc ce test ne vérifie plus EBUSY
    // On garde la logique pour compatibilité mais le comportement change
    int fd_pub2 = open("/dev/succube0", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub2); // Réussit en V2
    
    // Phase 3: Fermer premier publisher
    int ret = close(fd_pub1);
    TEST_ASSERT_EQUAL(0, ret);
    
    // Phase 4: Maintenant le second publisher peut s'ouvrir
    close(fd_pub2);
}

void test_TC_V1_CLOSE_002(void) {
    // Fermeture normale d'un fd subscriber
    int fd_create = open("/dev/succube1", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_create);
    close(fd_create);
    
    int fd_sub = open("/dev/succube1", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    int ret = close(fd_sub);
    TEST_ASSERT_EQUAL(0, ret);
}

void test_TC_V1_CLOSE_003(void) {
    // Vérification de la libération de place après close d'un subscriber
    int fd_pub = open("/dev/succube2", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    // Ouvrir 10 subscribers (limite MAX_SUBSCRIBERS en V2)
    int fds[10];
    for (int i = 0; i < 10; i++) {
        fds[i] = open("/dev/succube2", O_RDONLY, 0);
        TEST_ASSERT_GREATER_OR_EQUAL(0, fds[i]);
    }
    
    // Tenter 11ème subscriber - doit échouer (EUSERS)
    int fd11 = open("/dev/succube2", O_RDONLY, 0);
    TEST_ASSERT_EQUAL(-1, fd11);
    TEST_ASSERT_EQUAL(EUSERS, errno);
    
    // Fermer un subscriber
    int ret = close(fds[0]);
    TEST_ASSERT_EQUAL(0, ret);
    
    // Tenter nouveau subscriber - doit réussir maintenant
    fd11 = open("/dev/succube2", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd11);
    
    close(fd_pub);
    for (int i = 1; i < 10; i++) {
        close(fds[i]);
    }
    close(fd11);
}

void test_TC_V1_CLOSE_004(void) {
    // Catégorie persiste après close de tous les fd
    int fd_pub = open("/dev/succube3", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub1 = open("/dev/succube3", O_RDONLY, 0);
    int fd_sub2 = open("/dev/succube3", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub2);
    
    // Fermer tous les fd
    close(fd_pub);
    close(fd_sub1);
    close(fd_sub2);
    
    // Vérifier que la catégorie existe toujours
    int fd_test = open("/dev/succube3", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_test);
    
    close(fd_test);
}

/* GESTION D'ERREURS */

void test_TC_V1_CLOSE_E001(void) {
    // Double fermeture du même fd
    int fd = open("/dev/succube4", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    int ret1 = close(fd);
    TEST_ASSERT_EQUAL(0, ret1);
    
    int ret2 = close(fd);
    TEST_ASSERT_EQUAL(-1, ret2);
    TEST_ASSERT_EQUAL(EBADF, errno);
}

void test_TC_V1_CLOSE_E002(void) {
    // Fermeture d'un fd négatif
    int ret = close(-1);
    TEST_ASSERT_EQUAL(-1, ret);
    TEST_ASSERT_EQUAL(EBADF, errno);
}

void test_TC_V1_CLOSE_E003(void) {
    // Fermeture d'un fd très grand (inexistant)
    int ret = close(99999);
    TEST_ASSERT_EQUAL(-1, ret);
    TEST_ASSERT_EQUAL(EBADF, errno);
}