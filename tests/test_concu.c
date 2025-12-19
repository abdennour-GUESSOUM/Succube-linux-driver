#include "unity/unity.h"
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>

#define PS_NPUBLISHER _IOW('P', 2, int)
#define PS_NSUBSCRIBER _IOW('P', 3, int)

// TC-V3-CONC-001: Lectures simultanées
void test_TC_V3_CONC_001(void) {
    int fd_pub = open("/dev/succube98", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube98", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    
    int fd_sub1 = open("/dev/succube98", O_RDONLY, 0);
    int fd_sub2 = open("/dev/succube98", O_RDONLY, 0);
    int fd_sub3 = open("/dev/succube98", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub2);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub3);
    
    write(fd_pub, "MSG1", 4);
    
    char buf1[4], buf2[4], buf3[4];
    TEST_ASSERT_EQUAL(4, read(fd_sub1, buf1, 4));
    TEST_ASSERT_EQUAL(4, read(fd_sub2, buf2, 4));
    TEST_ASSERT_EQUAL(4, read(fd_sub3, buf3, 4));
    
    TEST_ASSERT_EQUAL_MEMORY("MSG1", buf1, 4);
    TEST_ASSERT_EQUAL_MEMORY("MSG1", buf2, 4);
    TEST_ASSERT_EQUAL_MEMORY("MSG1", buf3, 4);
    
    close(fd_pub);
    close(fd_sub1);
    close(fd_sub2);
    close(fd_sub3);
}

// TC-V3-CONC-002: Écriture pendant lecture
void test_TC_V3_CONC_002(void) {
    int fd_pub = open("/dev/succube99", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube99", O_WRONLY, 0);
    int fd_sub1 = open("/dev/succube99", O_RDONLY, 0);
    int fd_sub2 = open("/dev/succube99", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    for (int i = 0; i < 50; i++) {
        write(fd_pub, "DATA", 4);
    }
    
    char buf[4];
    for (int i = 0; i < 25; i++) {
        TEST_ASSERT_EQUAL(4, read(fd_sub1, buf, 4));
    }
    
    for (int i = 0; i < 50; i++) {
        write(fd_pub, "DATA", 4);
    }
    
    for (int i = 0; i < 75; i++) {
        TEST_ASSERT_EQUAL(4, read(fd_sub1, buf, 4));
    }
    
    for (int i = 0; i < 100; i++) {
        TEST_ASSERT_EQUAL(4, read(fd_sub2, buf, 4));
    }
    
    close(fd_pub);
    close(fd_sub1);
    close(fd_sub2);
}

// TC-V3-CONC-003: Écritures simultanées multiples publishers  
void test_TC_V3_CONC_003(void) {
    int fd = open("/dev/succube100", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    TEST_ASSERT_EQUAL(0, ioctl(fd, PS_NPUBLISHER, 3));
    close(fd);
    
    int fd_pub1 = open("/dev/succube100", O_WRONLY, 0);
    int fd_pub2 = open("/dev/succube100", O_WRONLY, 0);
    int fd_pub3 = open("/dev/succube100", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub1);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub2);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub3);
    
    int fd_sub = open("/dev/succube100", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    write(fd_pub1, "AAA", 3);
    write(fd_pub2, "BBB", 3);
    write(fd_pub3, "CCC", 3);
    
    
    char buf[3];
    TEST_ASSERT_EQUAL(3, read(fd_sub, buf, 3));
    TEST_ASSERT_EQUAL(3, read(fd_sub, buf, 3));
    TEST_ASSERT_EQUAL(3, read(fd_sub, buf, 3));
    
    close(fd_pub1);
    close(fd_pub2);
    close(fd_pub3);
    close(fd_sub);
}

// TC-V3-CONC-004: Subscriber déconnecte pendant traitement
void test_TC_V3_CONC_004(void) {
    int fd_pub = open("/dev/succube101", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube101", O_WRONLY, 0);
    int fd_sub1 = open("/dev/succube101", O_RDONLY, 0);
    int fd_sub2 = open("/dev/succube101", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    for (int i = 0; i < 10; i++) {
        write(fd_pub, "DATA", 4);
    }
    
    char buf[4];
    for (int i = 0; i < 5; i++) {
        TEST_ASSERT_EQUAL(4, read(fd_sub1, buf, 4));
    }
    
    for (int i = 0; i < 3; i++) {
        TEST_ASSERT_EQUAL(4, read(fd_sub2, buf, 4));
    }
    
    close(fd_sub2);
    
    for (int i = 0; i < 5; i++) {
        TEST_ASSERT_EQUAL(4, read(fd_sub1, buf, 4));
    }
    
    close(fd_pub);
    close(fd_sub1);
}