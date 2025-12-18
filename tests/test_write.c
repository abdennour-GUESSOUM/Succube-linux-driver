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

/* CAS NOMINAUX */

void test_TC_V1_WRITE_001(void) {
    int fd_pub = open("/dev/succube0", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    ssize_t n = write(fd_pub, "Hello World", 11);
    TEST_ASSERT_EQUAL(11, n);
    
    close(fd_pub);
}

void test_TC_V1_WRITE_002(void) {
    int fd_pub = open("/dev/succube1", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    TEST_ASSERT_EQUAL(4, write(fd_pub, "MSG1", 4));
    TEST_ASSERT_EQUAL(4, write(fd_pub, "MSG2", 4));
    
    int fd_sub = open("/dev/succube1", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    char buffer[4];
    TEST_ASSERT_EQUAL(4, read(fd_sub, buffer, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG2", buffer, 4);
    
    close(fd_pub);
    close(fd_sub);
}

void test_TC_V1_WRITE_003(void) {
    int fd_pub = open("/dev/succube2", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    TEST_ASSERT_EQUAL(1, write(fd_pub, "A", 1));
    
    close(fd_pub);
}

void test_TC_V1_WRITE_004(void) {
    int fd_pub = open("/dev/succube3", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    char buffer[1024];
    memset(buffer, 'A', 1023);
    
    TEST_ASSERT_EQUAL(1023, write(fd_pub, buffer, 1023));
    
    close(fd_pub);
}

void test_TC_V1_WRITE_005(void) {
    int fd_pub = open("/dev/succube4", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    TEST_ASSERT_EQUAL(5, write(fd_pub, "Hello World", 5));
    
    close(fd_pub);
}

void test_TC_V1_WRITE_006(void) {
    int fd_pub = open("/dev/succube5", O_CREAT | O_WRONLY, 0644);
    int fd_sub = open("/dev/succube5", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    write(fd_pub, "MSG1", 4);
    
    char buf1[4];
    TEST_ASSERT_EQUAL(4, read(fd_sub, buf1, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG1", buf1, 4);
    
    TEST_ASSERT_EQUAL(-1, read(fd_sub, buf1, 4));
    TEST_ASSERT_EQUAL(EAGAIN, errno);
    
    write(fd_pub, "MSG2", 4);
    
    char buf2[4];
    TEST_ASSERT_EQUAL(4, read(fd_sub, buf2, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG2", buf2, 4);
    
    close(fd_pub);
    close(fd_sub);
}

/* GESTION D'ERREURS */

void test_TC_V1_WRITE_E001(void) {
    int fd_pub = open("/dev/succube6", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    TEST_ASSERT_EQUAL(-1, write(fd_pub, "Test", 0));
    TEST_ASSERT_EQUAL(EINVAL, errno);
    
    TEST_ASSERT_EQUAL(-1, write(fd_pub, "Test", -10));
    TEST_ASSERT_EQUAL(EINVAL, errno);
    
    close(fd_pub);
}

void test_TC_V1_WRITE_E002(void) {
    int fd_pub = open("/dev/succube7", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    TEST_ASSERT_EQUAL(-1, write(fd_pub, "Test", 4));
    TEST_ASSERT_EQUAL(EBADF, errno);
}

void test_TC_V1_WRITE_E003(void) {
    TEST_ASSERT_EQUAL(-1, write(-1, "Test", 4));
    TEST_ASSERT_EQUAL(EBADF, errno);
}

void test_TC_V1_WRITE_E004(void) {
    int fd_create = open("/dev/succube0", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_create);
    close(fd_create);
    
    int fd_sub = open("/dev/succube0", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    TEST_ASSERT_EQUAL(-1, write(fd_sub, "Test", 4));
    TEST_ASSERT_EQUAL(EBADF, errno);
    
    close(fd_sub);
}

void test_TC_V1_WRITE_E005(void) {
    int fd_pub = open("/dev/succube1", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);

    TEST_ASSERT_EQUAL(-1, write(fd_pub, NULL, 10));
    TEST_ASSERT_EQUAL(EFAULT, errno);

    close(fd_pub);
}

void test_TC_V1_WRITE_E006(void) {
    int fd_pub = open("/dev/succube2", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);

    char buffer[1025];
    memset(buffer, 'A', 1025);

    TEST_ASSERT_EQUAL(-1, write(fd_pub, buffer, 1025));
    TEST_ASSERT_EQUAL(EINVAL, errno);

    close(fd_pub);
}

void test_TC_V1_WRITE_E007(void) {
    int fd_pub = open("/dev/succube3", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);

    TEST_ASSERT_EQUAL(-1, write(fd_pub, NULL, 10));
    TEST_ASSERT_EQUAL(EFAULT, errno);

    close(fd_pub);
}

/* ============================================
 * TESTS WRITE V2
 * ============================================ */

void test_TC_V2_WRITE_001(void) {
    int fd = open("/dev/succube7", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    ioctl(fd, PS_MSGSIZE, 2048);
    
    char buf[2048];
    memset(buf, 'X', 2048);
    TEST_ASSERT_EQUAL(2048, write(fd, buf, 2048));
    
    close(fd);
}

void test_TC_V2_WRITE_E001(void) {
    int fd = open("/dev/succube0", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    ioctl(fd, PS_MSGSIZE, 512);
    
    char buf[600];
    memset(buf, 'Y', 600);
    TEST_ASSERT_EQUAL(-1, write(fd, buf, 600));
    TEST_ASSERT_EQUAL(EINVAL, errno);
    
    close(fd);
}