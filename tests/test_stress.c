#include "unity/unity.h"
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>

#define PS_NPUBLISHER _IOW('P', 2, int)
#define PS_NSUBSCRIBER _IOW('P', 3, int)


// TC-V3-STRESS-001: 10000 messages, 5 subscribers
void test_TC_V3_STRESS_001(void) {
    int fd = open("/dev/succube102", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    TEST_ASSERT_EQUAL(0, ioctl(fd, PS_NSUBSCRIBER, 5));
    close(fd);
    
    int fd_pub = open("/dev/succube102", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fds[5];
    for (int i = 0; i < 5; i++) {
        fds[i] = open("/dev/succube102", O_RDONLY, 0);
        TEST_ASSERT_GREATER_OR_EQUAL(0, fds[i]);
    }
    
    for (int i = 0; i < 10000; i++) {
        write(fd_pub, "DATA", 4);
    }
    
    char buf[4];
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 10000; j++) {
            TEST_ASSERT_EQUAL(4, read(fds[i], buf, 4));
        }
    }
    
    close(fd_pub);
    for (int i = 0; i < 5; i++) close(fds[i]);
}

// TC-V3-STRESS-002: Écriture rapide vs lecture lente
void test_TC_V3_STRESS_002(void) {
    int fd_pub = open("/dev/succube103", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube103", O_WRONLY, 0);
    int fd_sub = open("/dev/succube103", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    for (int i = 0; i < 1000; i++) {
        write(fd_pub, "DATA", 4);
    }
    
    char buf[4];
    for (int i = 0; i < 1000; i++) {
        TEST_ASSERT_EQUAL(4, read(fd_sub, buf, 4));
    }
    
    close(fd_pub);
    close(fd_sub);
}

// TC-V3-STRESS-003: 10 publishers, 10 subscribers
void test_TC_V3_STRESS_003(void) {
    int fd = open("/dev/succube104", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    TEST_ASSERT_EQUAL(0, ioctl(fd, PS_NPUBLISHER, 10));
    TEST_ASSERT_EQUAL(0, ioctl(fd, PS_NSUBSCRIBER, 10));
    close(fd);
    
    int fd_pubs[10], fd_subs[10];
    for (int i = 0; i < 10; i++) {
        fd_pubs[i] = open("/dev/succube104", O_WRONLY, 0);
        TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pubs[i]);
    }
    
    for (int i = 0; i < 10; i++) {
        fd_subs[i] = open("/dev/succube104", O_RDONLY, 0);
        TEST_ASSERT_GREATER_OR_EQUAL(0, fd_subs[i]);
    }
    
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 100; j++) {
            write(fd_pubs[i], "DATA", 4);
        }
    }
    
    char buf[4];
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 1000; j++) {
            TEST_ASSERT_EQUAL(4, read(fd_subs[i], buf, 4));
        }
    }
    
    for (int i = 0; i < 10; i++) {
        close(fd_pubs[i]);
        close(fd_subs[i]);
    }
}