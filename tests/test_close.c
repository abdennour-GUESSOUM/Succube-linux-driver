#include "Unity/src/unity.h"
#include "utils.h"
#include "pubsub.h"
#include <errno.h>
#include <string.h>

/* CAS NOMINAUX */

void test_TC_V1_CLOSE_001(void) {
    // Fermeture normale d'un publisher + test libération pour nouveau publisher
    // Test étendu: Vérifie qu'après fermeture du publisher,
    // un nouveau publisher peut accéder à la catégorie
    
    // Phase 1: Créer catégorie avec premier publisher
    int fd_pub1 = open("close_cat1", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub1);
    
    // Phase 2: Tenter second publisher (doit échouer - EBUSY)
    int fd_pub2 = open("close_cat1", O_WRONLY, 0);
    TEST_ASSERT_EQUAL(-1, fd_pub2);
    TEST_ASSERT_EQUAL(EBUSY, errno);
    
    // Phase 3: Fermer premier publisher
    int ret = close(fd_pub1);
    TEST_ASSERT_EQUAL(0, ret);
    
    // Phase 4: Maintenant le second publisher peut s'ouvrir
    fd_pub2 = open("close_cat1", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub2);
    
    close(fd_pub2);
}

void test_TC_V1_CLOSE_002(void) {
    // Fermeture normale d'un fd subscriber
    int fd_create = open("close_cat2", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_create);
    close(fd_create);
    
    int fd_sub = open("close_cat2", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    int ret = close(fd_sub);
    TEST_ASSERT_EQUAL(0, ret);
}

void test_TC_V1_CLOSE_003(void) {
    // Vérification de la libération de place après close d'un subscriber
    int fd_pub = open("close_cat3", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    // Ouvrir 4 subscribers (limite MAX_SUBSCRIBERS)
    int fd_sub1 = open("close_cat3", O_RDONLY, 0);
    int fd_sub2 = open("close_cat3", O_RDONLY, 0);
    int fd_sub3 = open("close_cat3", O_RDONLY, 0);
    int fd_sub4 = open("close_cat3", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub2);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub3);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub4);
    
    // Tenter 5ème subscriber - doit échouer (EUSERS)
    int fd_sub5 = open("close_cat3", O_RDONLY, 0);
    TEST_ASSERT_EQUAL(-1, fd_sub5);
    TEST_ASSERT_EQUAL(EUSERS, errno);
    
    // Fermer un subscriber
    int ret = close(fd_sub1);
    TEST_ASSERT_EQUAL(0, ret);
    
    // Tenter nouveau subscriber - doit réussir maintenant
    fd_sub5 = open("close_cat3", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub5);
    
    close(fd_pub);
    close(fd_sub2);
    close(fd_sub3);
    close(fd_sub4);
    close(fd_sub5);
}

void test_TC_V1_CLOSE_004(void) {
    // Catégorie persiste après close de tous les fd
    int fd_pub = open("close_cat4", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub1 = open("close_cat4", O_RDONLY, 0);
    int fd_sub2 = open("close_cat4", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub2);
    
    // Fermer tous les fd
    close(fd_pub);
    close(fd_sub1);
    close(fd_sub2);
    
    // Vérifier que la catégorie existe toujours
    int fd_test = open("close_cat4", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_test);
    
    close(fd_test);
}

/* GESTION D'ERREURS */

void test_TC_V1_CLOSE_E001(void) {
    // Double fermeture du même fd
    int fd = open("close_err1", O_CREAT, 0644);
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