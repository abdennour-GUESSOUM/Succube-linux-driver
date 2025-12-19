#include "unity/unity.h"
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/ioctl.h>

// Commandes ioctl V2
#define PS_IOCTL_MAGIC  'P' 
#define PS_MSGSIZE       _IOW('P', 1, int)
#define PS_NPUBLISHER    _IOW('P', 2, int)
#define PS_NSUBSCRIBER   _IOW('P', 3, int)

/* ============================================
 * TESTS IOCTL V2 - CAS NOMINAUX
 * ============================================ */

void test_TC_V2_IOCTL_001(void) {
    int fd = open("/dev/succube41", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    int ret = ioctl(fd, PS_MSGSIZE, 2048);
    TEST_ASSERT_EQUAL(0, ret);
    
    close(fd);
    
    fd = open("/dev/succube41", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    char buf[2000];
    memset(buf, 'A', 2000);
    ssize_t n = write(fd, buf, 2000);
    TEST_ASSERT_EQUAL(2000, n);
    
    close(fd);
}

void test_TC_V2_IOCTL_002(void) {
    int fd = open("/dev/succube31", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    int ret = ioctl(fd, PS_NPUBLISHER, 20);
    TEST_ASSERT_EQUAL(0, ret);
    
    close(fd);
    
    int fds[20];
    for (int i = 0; i < 20; i++) {
        fds[i] = open("/dev/succube31", O_WRONLY, 0);
        TEST_ASSERT_GREATER_OR_EQUAL(0, fds[i]);
    }
    
    int fd21 = open("/dev/succube31", O_WRONLY, 0);
    TEST_ASSERT_EQUAL(-1, fd21);
    TEST_ASSERT_EQUAL(EUSERS, errno);
    
    for (int i = 0; i < 20; i++) close(fds[i]);
}

void test_TC_V2_IOCTL_003(void) {
    int fd = open("/dev/succube32", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    int ret = ioctl(fd, PS_NSUBSCRIBER, 15);
    TEST_ASSERT_EQUAL(0, ret);
    
    close(fd);
    
    int fds[15];
    for (int i = 0; i < 15; i++) {
        fds[i] = open("/dev/succube32", O_RDONLY, 0);
        TEST_ASSERT_GREATER_OR_EQUAL(0, fds[i]);
    }
    
    int fd16 = open("/dev/succube32", O_RDONLY, 0);
    TEST_ASSERT_EQUAL(-1, fd16);
    TEST_ASSERT_EQUAL(EUSERS, errno);
    
    for (int i = 0; i < 15; i++) close(fds[i]);
}

void test_TC_V2_IOCTL_004(void) {
    int fd = open("/dev/succube33", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    int ret1 = ioctl(fd, PS_MSGSIZE, 4096);
    int ret2 = ioctl(fd, PS_NPUBLISHER, 5);
    int ret3 = ioctl(fd, PS_NSUBSCRIBER, 8);
    
    TEST_ASSERT_EQUAL(0, ret1);
    TEST_ASSERT_EQUAL(0, ret2);
    TEST_ASSERT_EQUAL(0, ret3);
    
    close(fd);
}

void test_TC_V2_IOCTL_005(void) {
    int fd = open("/dev/succube34", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    close(fd);
    
    fd = open("/dev/succube34", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    char buf[1024];
    memset(buf, 'B', 1024);
    ssize_t n = write(fd, buf, 1024);
    TEST_ASSERT_EQUAL(1024, n);
    
    close(fd);
    
    int fds[10];
    for (int i = 0; i < 10; i++) {
        fds[i] = open("/dev/succube34", O_WRONLY, 0);
        TEST_ASSERT_GREATER_OR_EQUAL(0, fds[i]);
    }
    
    for (int i = 0; i < 10; i++) close(fds[i]);
}

/* ============================================
 * TESTS IOCTL V2 - GESTION ERREURS
 * ============================================ */

void test_TC_V2_IOCTL_E001(void) {
    int fd = open("/dev/succube35", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    int fd_sub = open("/dev/succube35", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    int ret = ioctl(fd, PS_MSGSIZE, 2048);
    TEST_ASSERT_EQUAL(-1, ret);
    TEST_ASSERT_EQUAL(EPERM, errno);
    
    close(fd_sub);
    close(fd);
}

void test_TC_V2_IOCTL_E002(void) {
    int fd1 = open("/dev/succube36", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd1);
    
    int fd2 = open("/dev/succube36", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd2);
    
    int ret = ioctl(fd1, PS_MSGSIZE, 2048);
    TEST_ASSERT_EQUAL(-1, ret);
    TEST_ASSERT_EQUAL(EPERM, errno);
    
    close(fd2);
    close(fd1);
}

void test_TC_V2_IOCTL_E003(void) {
    int fd = open("/dev/succube37", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    int ret = ioctl(fd, PS_MSGSIZE, -100);
    TEST_ASSERT_EQUAL(-1, ret);
    TEST_ASSERT_EQUAL(EINVAL, errno);
    
    close(fd);
}

void test_TC_V2_IOCTL_E004(void) {
    int fd = open("/dev/succube38", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    int ret = ioctl(fd, PS_MSGSIZE, 0);
    TEST_ASSERT_EQUAL(-1, ret);
    TEST_ASSERT_EQUAL(EINVAL, errno);
    
    close(fd);
}

void test_TC_V2_IOCTL_E005(void) {
    int fd = open("/dev/succube39", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    int ret = ioctl(fd, 0x9999, 100);
    TEST_ASSERT_EQUAL(-1, ret);
    TEST_ASSERT_EQUAL(EINVAL, errno);
    
    close(fd);
}

void test_TC_V2_IOCTL_E006(void) {
    int fd_create = open("/dev/succube40", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_create);
    close(fd_create);
    
    int fd = open("/dev/succube40", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    int ret = ioctl(fd, PS_MSGSIZE, 2048);
    TEST_ASSERT_EQUAL(-1, ret);
    TEST_ASSERT_EQUAL(EPERM, errno);
    
    close(fd);
}

void test_TC_V2_IOCTL_E007(void) {
    int ret = ioctl(-1, PS_MSGSIZE, 2048);
    TEST_ASSERT_EQUAL(-1, ret);
    TEST_ASSERT_EQUAL(EBADF, errno);
}


/* ============================================
 * TESTS IOCTL + FIFO
 * ============================================ */

// TC-V3-IOCTL-001: Configuration taille message avec FIFO
void test_TC_V3_IOCTL_001(void) {
    int fd = open("/dev/succube91", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    TEST_ASSERT_EQUAL(0, ioctl(fd, PS_MSGSIZE, 4096));
    close(fd);
    
    int fd_pub = open("/dev/succube91", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub = open("/dev/succube91", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    char buf_w[4000];
    memset(buf_w, 'A', 4000);
    TEST_ASSERT_EQUAL(4000, write(fd_pub, buf_w, 4000));
    
    memset(buf_w, 'B', 3500);
    TEST_ASSERT_EQUAL(3500, write(fd_pub, buf_w, 3500));
    
    
    char buf_r[4000];
    TEST_ASSERT_EQUAL(4000, read(fd_sub, buf_r, 4000));
    TEST_ASSERT_EQUAL(3500, read(fd_sub, buf_r, 3500));
    
    close(fd_pub);
    close(fd_sub);
}

// TC-V3-IOCTL-002: Configuration nombre subscribers avec FIFO
void test_TC_V3_IOCTL_002(void) {
    int fd = open("/dev/succube92", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    TEST_ASSERT_EQUAL(0, ioctl(fd, PS_NSUBSCRIBER, 20));
    close(fd);
    
    int fd_pub = open("/dev/succube92", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    
    int fds[20];
    for (int i = 0; i < 20; i++) {
        fds[i] = open("/dev/succube92", O_RDONLY, 0);
        TEST_ASSERT_GREATER_OR_EQUAL(0, fds[i]);
    }
    
    write(fd_pub, "MSG1", 4);
    
    char buf[4];
    for (int i = 0; i < 20; i++) {
        TEST_ASSERT_EQUAL(4, read(fds[i], buf, 4));
        TEST_ASSERT_EQUAL_MEMORY("MSG1", buf, 4);
    }
    
    close(fd_pub);
    for (int i = 0; i < 20; i++) close(fds[i]);
}