#include "unity/unity.h"
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
/* CAS NOMINAUX */

// Fermeture normale d'un publisher 
void test_TC_V1_CLOSE_001(void) {
    int fd_pub1 = open("/dev/succube64", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub1);
    close(fd_pub1);
    
    fd_pub1 = open("/dev/succube64", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub1);
    
    int fd_pub2 = open("/dev/succube64", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub2);
    
    int ret = close(fd_pub1);
    TEST_ASSERT_EQUAL(0, ret);
    
    close(fd_pub2);
}

// Fermeture normale d'un subscriber
void test_TC_V1_CLOSE_002(void) {
    int fd_create = open("/dev/succube65", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_create);
    close(fd_create);
    
    int fd_sub = open("/dev/succube65", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    int ret = close(fd_sub);
    TEST_ASSERT_EQUAL(0, ret);
}

// Libération de place après close d'un subscriber
void test_TC_V1_CLOSE_003(void) {
    int fd_pub = open("/dev/succube66", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube66", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fds[10];
    for (int i = 0; i < 10; i++) {
        fds[i] = open("/dev/succube66", O_RDONLY, 0);
        TEST_ASSERT_GREATER_OR_EQUAL(0, fds[i]);
    }
    
    int fd11 = open("/dev/succube66", O_RDONLY, 0);
    TEST_ASSERT_EQUAL(-1, fd11);
    TEST_ASSERT_EQUAL(EUSERS, errno);
    
    int ret = close(fds[0]);
    TEST_ASSERT_EQUAL(0, ret);
    
    fd11 = open("/dev/succube66", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd11);
    
    close(fd_pub);
    for (int i = 1; i < 10; i++) close(fds[i]);
    close(fd11);
}

// Catégorie persiste après close de tous les fd
void test_TC_V1_CLOSE_004(void) {
    int fd_pub = open("/dev/succube67", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube67", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub1 = open("/dev/succube67", O_RDONLY, 0);
    int fd_sub2 = open("/dev/succube67", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub2);
    
    close(fd_pub);
    close(fd_sub1);
    close(fd_sub2);
    
    int fd_test = open("/dev/succube67", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_test);
    
    close(fd_test);
}

/* GESTION D'ERREURS */

// Double fermeture du même fd
void test_TC_V1_CLOSE_E001(void) {
    int fd = open("/dev/succube68", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    close(fd);
    
    fd = open("/dev/succube68", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    int ret1 = close(fd);
    TEST_ASSERT_EQUAL(0, ret1);
    
    int ret2 = close(fd);
    TEST_ASSERT_EQUAL(-1, ret2);
    TEST_ASSERT_EQUAL(EBADF, errno);
}

// Fermeture d'un fd négatif
void test_TC_V1_CLOSE_E002(void) {
    int ret = close(-1);
    TEST_ASSERT_EQUAL(-1, ret);
    TEST_ASSERT_EQUAL(EBADF, errno);
}

// Fermeture d'un fd très grand (inexistant)
void test_TC_V1_CLOSE_E003(void) {
    int ret = close(99999);
    TEST_ASSERT_EQUAL(-1, ret);
    TEST_ASSERT_EQUAL(EBADF, errno);
}


/* ============================================
 * TESTS CLOSE V3
 * ============================================ */
// Fermeture subscriber avec messages non lus
void test_TC_V3_CLOSE_001(void) {
    int fd_pub = open("/dev/succube96", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube96", O_WRONLY, 0);
    int fd_sub1 = open("/dev/succube96", O_RDONLY, 0);
    int fd_sub2 = open("/dev/succube96", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    for (int i = 1; i <= 5; i++) {
        char msg[4];
        snprintf(msg, 4, "M%02d", i);
        write(fd_pub, msg, 3);
    }
    
    char buf[3];
    TEST_ASSERT_EQUAL(3, read(fd_sub1, buf, 3));
    TEST_ASSERT_EQUAL(3, read(fd_sub1, buf, 3));
    TEST_ASSERT_EQUAL(3, read(fd_sub2, buf, 3));
    
    close(fd_sub2);
    
    for (int i = 0; i < 3; i++) {
        TEST_ASSERT_EQUAL(3, read(fd_sub1, buf, 3));
    }
    
    close(fd_pub);
    close(fd_sub1);
}