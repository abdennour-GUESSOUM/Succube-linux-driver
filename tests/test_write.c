#include "Unity/src/unity.h"
#include "utils.h"
#include "pubsub.h"
#include <errno.h>
#include <string.h>

/* CAS NOMINAUX */

void test_TC_V1_WRITE_001(void) {
    // Écriture d'un message simple (mode sampling)
    int fd_pub = open("write_cat1", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    ssize_t n = write(fd_pub, "Hello World", 11);
    TEST_ASSERT_EQUAL(11, n);
    
    close(fd_pub);
}

void test_TC_V1_WRITE_002(void) {
    // Écrasement du message précédent (sampling)
    int fd_pub = open("write_cat2", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    ssize_t n1 = write(fd_pub, "MSG1", 4);
    TEST_ASSERT_EQUAL(4, n1);
    
    ssize_t n2 = write(fd_pub, "MSG2", 4);
    TEST_ASSERT_EQUAL(4, n2);
    
    // Vérifier que seul MSG2 est mémorisé
    int fd_sub = open("write_cat2", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    char buffer[10];
    ssize_t n_read = read(fd_sub, buffer, 10);
    TEST_ASSERT_EQUAL(4, n_read);
    TEST_ASSERT_EQUAL_MEMORY("MSG2", buffer, 4);
    
    close(fd_pub);
    close(fd_sub);
}

void test_TC_V1_WRITE_003(void) {

    int fd_pub = open("write_cat3", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    ssize_t n = write(fd_pub, "A", 1);
    TEST_ASSERT_EQUAL(1, n);
    
    close(fd_pub);
}

void test_TC_V1_WRITE_004(void) {

    int fd_pub = open("write_cat4", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    char buffer[1023];
    memset(buffer, 'A', 1023);
    
    ssize_t n = write(fd_pub, buffer, 1023);
    TEST_ASSERT_EQUAL(1023, n);
    
    close(fd_pub);
}

void test_TC_V1_WRITE_005(void) {

    int fd_pub = open("write_cat5", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    ssize_t n = write(fd_pub, "Test\0End", 8);
    TEST_ASSERT_EQUAL(8, n);
    

    int fd_sub = open("write_cat5", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    char buffer[20];
    ssize_t n_read = read(fd_sub, buffer, 20);
    TEST_ASSERT_EQUAL(8, n_read);
    TEST_ASSERT_EQUAL_MEMORY("Test\0End", buffer, 8);
    
    close(fd_pub);
    close(fd_sub);
}

/* GESTION D'ERREURS */

void test_TC_V1_WRITE_E001(void) {

    int fd_pub = open("write_err1", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    ssize_t n = write(fd_pub, "Test", 0);
    TEST_ASSERT_EQUAL(-1, n);
    TEST_ASSERT_EQUAL(EINVAL, errno);
    
    close(fd_pub);
}

void test_TC_V1_WRITE_E002(void) {

    int fd_pub = open("write_err2", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    ssize_t n = write(fd_pub, "Test", -10);
    TEST_ASSERT_EQUAL(-1, n);
    TEST_ASSERT_EQUAL(EINVAL, errno);
    
    close(fd_pub);
}

void test_TC_V1_WRITE_E003(void) {

    int fd_pub = open("write_err3", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    ssize_t n = write(fd_pub, "Test", 4);
    TEST_ASSERT_EQUAL(-1, n);
    TEST_ASSERT_EQUAL(EBADF, errno);
}

void test_TC_V1_WRITE_E004(void) {

    ssize_t n = write(-1, "Test", 4);
    TEST_ASSERT_EQUAL(-1, n);
    TEST_ASSERT_EQUAL(EBADF, errno);
}

void test_TC_V1_WRITE_E005(void) {

    int fd_create = open("write_err5", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_create);
    close(fd_create);
    
    int fd_sub = open("write_err5", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    ssize_t n = write(fd_sub, "Test", 4);
    TEST_ASSERT_EQUAL(-1, n);
    TEST_ASSERT_EQUAL(EBADF, errno);
    
    close(fd_sub);
}

void test_TC_V1_WRITE_E006(void) {

    int fd_pub = open("write_err6", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    char buffer[1025];
    memset(buffer, 'B', 1025);
    
    ssize_t n = write(fd_pub, buffer, 1025);
    TEST_ASSERT_EQUAL(-1, n);
    TEST_ASSERT_EQUAL(EINVAL, errno);
    
    close(fd_pub);
}

/* ROBUSTESSE */

void test_TC_V1_WRITE_E007(void) {

    int fd_pub = open("write_err7", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    ssize_t n = write(fd_pub, NULL, 10);
    TEST_ASSERT_EQUAL(-1, n);
    TEST_ASSERT_EQUAL(EFAULT, errno);
    
    close(fd_pub);
}