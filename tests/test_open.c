#include "Unity/src/unity.h"
#include "utils.h"
#include "pubsub.h"
#include <errno.h>
#include <string.h>

/* CAS NOMINAUX */

void test_TC_V1_OPEN_001(void) {
    int fd = open("test_cat1", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    close(fd);
}

void test_TC_V1_OPEN_002(void) {
    int fd_pub = open("test_cat2", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub = open("test_cat2", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    close(fd_pub);
    close(fd_sub);
}

void test_TC_V1_OPEN_003(void) {
    int fd_create = open("test_cat3", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_create);
    close(fd_create);
    
    int fd_pub = open("test_cat3", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
}

void test_TC_V1_OPEN_004(void) {
    int fd_pub = open("test_cat4", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub1 = open("test_cat4", O_RDONLY, 0);
    int fd_sub2 = open("test_cat4", O_RDONLY, 0);
    int fd_sub3 = open("test_cat4", O_RDONLY, 0);
    int fd_sub4 = open("test_cat4", O_RDONLY, 0);
    
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub2);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub3);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub4);
    
    close(fd_pub);
    close(fd_sub1);
    close(fd_sub2);
    close(fd_sub3);
    close(fd_sub4);
}

void test_TC_V1_OPEN_005(void) {
    int fd1 = open("cat_A", O_CREAT, 0644);
    int fd2 = open("cat_B", O_CREAT, 0644);
    int fd3 = open("cat_C", O_CREAT, 0644);
    
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd1);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd2);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd3);
    
    close(fd1);
    close(fd2);
    close(fd3);
}

/* GESTION D'ERREURS */

void test_TC_V1_OPEN_E001(void) {
    int fd1 = open("test_dup", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd1);
    
    int fd2 = open("test_dup", O_CREAT, 0644);
    TEST_ASSERT_EQUAL(-1, fd2);
    TEST_ASSERT_EQUAL(EEXIST, errno);
    
    close(fd1);
}

void test_TC_V1_OPEN_E002(void) {
    int fd = open("inexistante_read", O_RDONLY, 0);
    TEST_ASSERT_EQUAL(-1, fd);
    TEST_ASSERT_EQUAL(ENOENT, errno);
}

void test_TC_V1_OPEN_E003(void) {
    int fd = open("inexistante_write", O_WRONLY, 0);
    TEST_ASSERT_EQUAL(-1, fd);
    TEST_ASSERT_EQUAL(ENOENT, errno);
}

void test_TC_V1_OPEN_E004(void) {
    int fd_create = open("test_rdwr", O_CREAT, 0644);
    close(fd_create);
    
    int fd = open("test_rdwr", O_RDWR, 0);
    TEST_ASSERT_EQUAL(-1, fd);
    TEST_ASSERT_EQUAL(EINVAL, errno);
}

void test_TC_V1_OPEN_E005(void) {
    int fd_create = open("test_append", O_CREAT, 0644);
    close(fd_create);
    
    int fd = open("test_append", 02000, 0);
    TEST_ASSERT_EQUAL(-1, fd);
    TEST_ASSERT_EQUAL(EINVAL, errno);
}

void test_TC_V1_OPEN_E006(void) {
    int fd_create = open("test_combo", O_CREAT, 0644);
    close(fd_create);
    
    int fd = open("test_combo", O_RDONLY | O_WRONLY, 0);
    TEST_ASSERT_EQUAL(-1, fd);
    TEST_ASSERT_EQUAL(EINVAL, errno);
}

void test_TC_V1_OPEN_E007(void) {
    int fd_pub = open("test_limit", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub1 = open("test_limit", O_RDONLY, 0);
    int fd_sub2 = open("test_limit", O_RDONLY, 0);
    int fd_sub3 = open("test_limit", O_RDONLY, 0);
    int fd_sub4 = open("test_limit", O_RDONLY, 0);
    
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    
    int fd_sub5 = open("test_limit", O_RDONLY, 0);
    TEST_ASSERT_EQUAL(-1, fd_sub5);
    TEST_ASSERT_EQUAL(ENOSPC, errno);
    
    close(fd_pub);
    close(fd_sub1);
    close(fd_sub2);
    close(fd_sub3);
    close(fd_sub4);
}

/* ROBUSTESSE */

void test_TC_V1_OPEN_E008(void) {
    int fd = open(NULL, O_CREAT, 0644);
    TEST_ASSERT_EQUAL(-1, fd);
    TEST_ASSERT_TRUE(errno == EFAULT || errno == EINVAL);
}

void test_TC_V1_OPEN_E009(void) {
    char long_name[5000];
    memset(long_name, 'A', 4999);
    long_name[4999] = '\0';
    
    int fd = open(long_name, O_CREAT, 0644);
    TEST_ASSERT_EQUAL(-1, fd);
}

/* CAS LIMITES */

void test_TC_V1_OPEN_E010(void) {
    int fd_pub = open("test_exact", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub1 = open("test_exact", O_RDONLY, 0);
    int fd_sub2 = open("test_exact", O_RDONLY, 0);
    int fd_sub3 = open("test_exact", O_RDONLY, 0);
    int fd_sub4 = open("test_exact", O_RDONLY, 0);
    
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    
    int fd_sub5 = open("test_exact", O_RDONLY, 0);
    TEST_ASSERT_EQUAL(-1, fd_sub5);
    
    int ret = close(fd_sub1);
    TEST_ASSERT_EQUAL(0, ret);
    
    int fd_sub6 = open("test_exact", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub6);
    
    close(fd_pub);
    close(fd_sub2);
    close(fd_sub3);
    close(fd_sub4);
    close(fd_sub6);
}