#include "unity/unity.h"
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

/* CAS NOMINAUX */

void test_TC_V1_OPEN_001(void) {
    int fd = open("/dev/succube0", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    close(fd);
}

void test_TC_V1_OPEN_002(void) {
    int fd_pub = open("/dev/succube1", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub = open("/dev/succube1", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    close(fd_pub);
    close(fd_sub);
}

void test_TC_V1_OPEN_003(void) {
    int fd_create = open("/dev/succube2", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_create);
    close(fd_create);
    
    int fd_pub = open("/dev/succube2", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
}

void test_TC_V1_OPEN_004(void) {
    // V2: 10 subscribers
    int fd_pub = open("/dev/succube3", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);

    int fds[10];
    for (int i = 0; i < 10; i++) {
        fds[i] = open("/dev/succube3", O_RDONLY, 0);
        TEST_ASSERT_GREATER_OR_EQUAL(0, fds[i]);
    }
    
    close(fd_pub);
    for (int i = 0; i < 10; i++) {
        close(fds[i]);
    }
}

void test_TC_V1_OPEN_005(void) {
    int fd1 = open("/dev/succube4", O_CREAT, 0644);
    int fd2 = open("/dev/succube5", O_CREAT, 0644);
    int fd3 = open("/dev/succube6", O_CREAT, 0644);
    
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd1);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd2);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd3);
    
    close(fd1);
    close(fd2);
    close(fd3);
}

void test_TC_V1_OPEN_006(void) {
    // NOTE V2: 10 publishers autorisés
    int fd_pub1 = open("/dev/succube7", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub1);
    
    int fd_pub2 = open("/dev/succube7", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub2); // Réussit en V2
    
    close(fd_pub1);
    close(fd_pub2);
}

/* GESTION D'ERREURS */

void test_TC_V1_OPEN_E001(void) {
    int fd1 = open("/dev/succube8", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd1);
    
    int fd2 = open("/dev/succube8", O_CREAT, 0644);
    TEST_ASSERT_EQUAL(-1, fd2);
    TEST_ASSERT_EQUAL(EEXIST, errno);
    
    close(fd1);
}

void test_TC_V1_OPEN_E002(void) {
    int fd = open("/dev/succube9", O_RDONLY, 0);
    TEST_ASSERT_EQUAL(-1, fd);
    TEST_ASSERT_EQUAL(ENOENT, errno);
}

void test_TC_V1_OPEN_E003(void) {
    int fd = open("/dev/succube10", O_WRONLY, 0);
    TEST_ASSERT_EQUAL(-1, fd);
    TEST_ASSERT_EQUAL(ENOENT, errno);
}

void test_TC_V1_OPEN_E004(void) {
    int fd_create = open("/dev/succube11", O_CREAT, 0644);
    close(fd_create);
    
    int fd = open("/dev/succube11", O_RDWR, 0);
    TEST_ASSERT_EQUAL(-1, fd);
    TEST_ASSERT_EQUAL(EINVAL, errno);
}

void test_TC_V1_OPEN_E005(void) {
    int fd_create = open("/dev/succube12", O_CREAT, 0644);
    close(fd_create);
    
    int fd = open("/dev/succube12", 02000, 0);
    TEST_ASSERT_EQUAL(-1, fd);
    TEST_ASSERT_EQUAL(EINVAL, errno);
}

void test_TC_V1_OPEN_E006(void) {
    int fd;
/*
fd = open("/dev/succube13", O_CREAT | O_RDONLY, 0644);
TEST_ASSERT_EQUAL(-1, fd);
TEST_ASSERT_EQUAL(EINVAL, errno);

fd = open("/dev/succube14", O_RDONLY | O_WRONLY, 0);
TEST_ASSERT_EQUAL(-1, fd);
TEST_ASSERT_EQUAL(EINVAL, errno);
*/

    fd = open("/dev/succube15", O_CREAT | O_RDONLY | O_WRONLY, 0644);
    TEST_ASSERT_EQUAL(-1, fd);
    TEST_ASSERT_EQUAL(EINVAL, errno);
}

void test_TC_V1_OPEN_E007(void) {
    // V2: Limite 10 subscribers
    int fd_pub = open("/dev/succube16", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fds[10];
    for (int i = 0; i < 10; i++) {
        fds[i] = open("/dev/succube16", O_RDONLY, 0);
        TEST_ASSERT_GREATER_OR_EQUAL(0, fds[i]);
    }
    
    // 11ème échoue
    int fd11 = open("/dev/succube16", O_RDONLY, 0);
    TEST_ASSERT_EQUAL(-1, fd11);
    TEST_ASSERT_EQUAL(EUSERS, errno);
    
    close(fd_pub);
    for (int i = 0; i < 10; i++) {
        close(fds[i]);
    }
}

/* ROBUSTESSE */

void test_TC_V1_OPEN_E008(void) {
    int fd = open(NULL, O_CREAT, 0644);
    TEST_ASSERT_EQUAL(-1, fd);
    TEST_ASSERT_EQUAL(EFAULT, errno);
}

void test_TC_V1_OPEN_E009(void) {
    char long_name[300];
    memset(long_name, 'A', 299);
    long_name[299] = '\0';
    
    int fd = open(long_name, O_CREAT, 0644);
    TEST_ASSERT_EQUAL(-1, fd);
    TEST_ASSERT_EQUAL(ENAMETOOLONG, errno);
}

/* ============================================
 * TESTS OPEN V2
 * ============================================ */
/* ============================================
 * TESTS OPEN V2
 * ============================================ */

// Test ouverture 10 publishers (limite défaut)
void test_TC_V2_OPEN_001(void) {
    int fd = open("/dev/succube61", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    close(fd);
    
    int fdp[10];
    for (int i = 0; i < 10; i++) {
        fdp[i] = open("/dev/succube61", O_WRONLY, 0);
        TEST_ASSERT_GREATER_OR_EQUAL(0, fdp[i]);
    }
    
    for (int i = 0; i < 10; i++) close(fdp[i]);
}

// Test dépassement limite publishers (11ème doit échouer)
void test_TC_V2_OPEN_E001(void) {
    int fd = open("/dev/succube62", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    close(fd);
    
    int fdp[10];
    for (int i = 0; i < 10; i++) {
        fdp[i] = open("/dev/succube62", O_WRONLY, 0);
    }
    
    int fdp11 = open("/dev/succube62", O_WRONLY, 0);
    TEST_ASSERT_EQUAL(-1, fdp11);
    TEST_ASSERT_EQUAL(EUSERS, errno);
    
    for (int i = 0; i < 10; i++) close(fdp[i]);
}

// Test ouverture 10 subscribers (limite défaut)
void test_TC_V2_OPEN_002(void) {
    int fd = open("/dev/succube63", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    close(fd);
    
    int fds[10];
    for (int i = 0; i < 10; i++) {
        fds[i] = open("/dev/succube63", O_RDONLY, 0);
        TEST_ASSERT_GREATER_OR_EQUAL(0, fds[i]);
    }
    
    for (int i = 0; i < 10; i++) close(fds[i]);
}

// Test dépassement limite subscribers (11ème doit échouer)
void test_TC_V2_OPEN_E002(void) {
    int fd = open("/dev/succube60", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    close(fd);
    
    int fds[10];
    for (int i = 0; i < 10; i++) {
        fds[i] = open("/dev/succube60", O_RDONLY, 0);
    }
    
    int fds11 = open("/dev/succube60", O_RDONLY, 0);
    TEST_ASSERT_EQUAL(-1, fds11);
    TEST_ASSERT_EQUAL(EUSERS, errno);
    
    for (int i = 0; i < 10; i++) close(fds[i]);
}
