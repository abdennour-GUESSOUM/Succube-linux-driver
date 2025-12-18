#include "unity/unity.h"
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/ioctl.h>

#define PS_MSGSIZE       _IOW('P', 1, int)
#define PS_NPUBLISHER    _IOW('P', 2, int)
#define PS_NSUBSCRIBER   _IOW('P', 3, int)

/* ============================================
 * TESTS FIFO V3 - CAS NOMINAUX
 * ============================================ */

// TC-V3-FIFO-001: Ordre FIFO strict pour un subscriber
void test_TC_V3_FIFO_001(void) {
    int fd_pub = open("/dev/succube82", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube82", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    write(fd_pub, "MSG1", 4);
    write(fd_pub, "MSG2", 4);
    write(fd_pub, "MSG3", 4);
    
    int fd_sub = open("/dev/succube82", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    char buf1[4], buf2[4], buf3[4];
    TEST_ASSERT_EQUAL(4, read(fd_sub, buf1, 4));
    TEST_ASSERT_EQUAL(4, read(fd_sub, buf2, 4));
    TEST_ASSERT_EQUAL(4, read(fd_sub, buf3, 4));
    
    TEST_ASSERT_EQUAL_MEMORY("MSG1", buf1, 4);
    TEST_ASSERT_EQUAL_MEMORY("MSG2", buf2, 4);
    TEST_ASSERT_EQUAL_MEMORY("MSG3", buf3, 4);
    
    close(fd_pub);
    close(fd_sub);
}

// TC-V3-FIFO-002: Tous subscribers reçoivent messages dans même ordre
void test_TC_V3_FIFO_002(void) {
    int fd_pub = open("/dev/succube83", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube83", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub1 = open("/dev/succube83", O_RDONLY, 0);
    int fd_sub2 = open("/dev/succube83", O_RDONLY, 0);
    int fd_sub3 = open("/dev/succube83", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub2);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub3);
    
    write(fd_pub, "MSG1", 4);
    write(fd_pub, "MSG2", 4);
    write(fd_pub, "MSG3", 4);
    
    char buf1[4], buf2[4], buf3[4];
    
    // Sub1
    TEST_ASSERT_EQUAL(4, read(fd_sub1, buf1, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG1", buf1, 4);
    TEST_ASSERT_EQUAL(4, read(fd_sub1, buf2, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG2", buf2, 4);
    TEST_ASSERT_EQUAL(4, read(fd_sub1, buf3, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG3", buf3, 4);
    
    // Sub2
    TEST_ASSERT_EQUAL(4, read(fd_sub2, buf1, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG1", buf1, 4);
    TEST_ASSERT_EQUAL(4, read(fd_sub2, buf2, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG2", buf2, 4);
    TEST_ASSERT_EQUAL(4, read(fd_sub2, buf3, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG3", buf3, 4);
    
    // Sub3
    TEST_ASSERT_EQUAL(4, read(fd_sub3, buf1, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG1", buf1, 4);
    TEST_ASSERT_EQUAL(4, read(fd_sub3, buf2, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG2", buf2, 4);
    TEST_ASSERT_EQUAL(4, read(fd_sub3, buf3, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG3", buf3, 4);
    
    close(fd_pub);
    close(fd_sub1);
    close(fd_sub2);
    close(fd_sub3);
}

// TC-V3-FIFO-003: Lecture à rythmes différents
void test_TC_V3_FIFO_003(void) {
    int fd_pub = open("/dev/succube84", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube84", O_WRONLY, 0);
    int fd_sub1 = open("/dev/succube84", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    
    write(fd_pub, "MSG1", 4);
    write(fd_pub, "MSG2", 4);
    
    char buf[4];
    TEST_ASSERT_EQUAL(4, read(fd_sub1, buf, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG1", buf, 4);
    TEST_ASSERT_EQUAL(4, read(fd_sub1, buf, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG2", buf, 4);
    
    write(fd_pub, "MSG3", 4);
    write(fd_pub, "MSG4", 4);
    
    int fd_sub2 = open("/dev/succube84", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub2);
    
    TEST_ASSERT_EQUAL(4, read(fd_sub1, buf, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG3", buf, 4);
    TEST_ASSERT_EQUAL(4, read(fd_sub1, buf, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG4", buf, 4);
    
    TEST_ASSERT_EQUAL(4, read(fd_sub2, buf, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG1", buf, 4);
    TEST_ASSERT_EQUAL(4, read(fd_sub2, buf, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG2", buf, 4);
    TEST_ASSERT_EQUAL(4, read(fd_sub2, buf, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG3", buf, 4);
    
    close(fd_pub);
    close(fd_sub1);
    close(fd_sub2);
}

// TC-V3-FIFO-004: Persistance messages jusqu'à lecture par tous
void test_TC_V3_FIFO_004(void) {
    int fd_pub = open("/dev/succube85", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube85", O_WRONLY, 0);
    int fd_sub1 = open("/dev/succube85", O_RDONLY, 0);
    int fd_sub2 = open("/dev/succube85", O_RDONLY, 0);
    int fd_sub3 = open("/dev/succube85", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub2);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub3);
    
    write(fd_pub, "DATA", 4);
    
    char buf[4];
    TEST_ASSERT_EQUAL(4, read(fd_sub1, buf, 4));
    TEST_ASSERT_EQUAL_MEMORY("DATA", buf, 4);
    
    TEST_ASSERT_EQUAL(4, read(fd_sub2, buf, 4));
    TEST_ASSERT_EQUAL_MEMORY("DATA", buf, 4);
    
    TEST_ASSERT_EQUAL(4, read(fd_sub3, buf, 4));
    TEST_ASSERT_EQUAL_MEMORY("DATA", buf, 4);
    
    close(fd_pub);
    close(fd_sub1);
    close(fd_sub2);
    close(fd_sub3);
}

// TC-V3-FIFO-005: Nouveau subscriber reçoit messages existants
void test_TC_V3_FIFO_005(void) {
    int fd_pub = open("/dev/succube86", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube86", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    write(fd_pub, "MSG1", 4);
    write(fd_pub, "MSG2", 4);
    
    int fd_sub1 = open("/dev/succube86", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    
    char buf[4];
    TEST_ASSERT_EQUAL(4, read(fd_sub1, buf, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG1", buf, 4);
    
    int fd_sub2 = open("/dev/succube86", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub2);
    
    TEST_ASSERT_EQUAL(4, read(fd_sub2, buf, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG1", buf, 4);
    TEST_ASSERT_EQUAL(4, read(fd_sub2, buf, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG2", buf, 4);
    
    close(fd_pub);
    close(fd_sub1);
    close(fd_sub2);
}

// TC-V3-FIFO-006: File avec 10 messages
void test_TC_V3_FIFO_006(void) {
    int fd_pub = open("/dev/succube87", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube87", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    for (int i = 1; i <= 10; i++) {
        char msg[4];
        snprintf(msg, 4, "M%02d", i);
        write(fd_pub, msg, 3);
    }
    
    int fd_sub = open("/dev/succube87", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    for (int i = 1; i <= 10; i++) {
        char buf[3];
        char expected[4];
        snprintf(expected, 4, "M%02d", i);
        TEST_ASSERT_EQUAL(3, read(fd_sub, buf, 3));
        TEST_ASSERT_EQUAL_MEMORY(expected, buf, 3);
    }
    
    close(fd_pub);
    close(fd_sub);
}

// TC-V3-FIFO-007: Suppression après lecture complète par tous
void test_TC_V3_FIFO_007(void) {
    int fd_pub = open("/dev/succube88", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube88", O_WRONLY, 0);
    int fd_sub1 = open("/dev/succube88", O_RDONLY, 0);
    int fd_sub2 = open("/dev/succube88", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub2);
    
    write(fd_pub, "MSG1", 4);
    write(fd_pub, "MSG2", 4);
    
    char buf[4];
    TEST_ASSERT_EQUAL(4, read(fd_sub1, buf, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG1", buf, 4);
    
    TEST_ASSERT_EQUAL(4, read(fd_sub2, buf, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG1", buf, 4);
    
    TEST_ASSERT_EQUAL(4, read(fd_sub1, buf, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG2", buf, 4);
    
    TEST_ASSERT_EQUAL(4, read(fd_sub2, buf, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG2", buf, 4);
    
    close(fd_pub);
    close(fd_sub1);
    close(fd_sub2);
}

/* ============================================
 * TESTS FIFO V3 - GESTION ERREURS
 * ============================================ */

// TC-V3-FIFO-E001: Lecture file vide
void test_TC_V3_FIFO_E001(void) {
    int fd_pub = open("/dev/succube89", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    int fd_sub = open("/dev/succube89", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    char buf[10];
    ssize_t n = read(fd_sub, buf, 10);
    
    // Comportement à documenter: ENOMSG ou blocage
    TEST_ASSERT_EQUAL(-1, n);
    TEST_ASSERT_EQUAL(ENOMSG, errno);
    
    close(fd_sub);
}

// TC-V3-FIFO-E002: Saturation mémoire
void test_TC_V3_FIFO_E002(void) {
    int fd_pub = open("/dev/succube90", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube90", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    // Tenter d'écrire beaucoup de messages
    for (int i = 0; i < 10000; i++) {
        ssize_t n = write(fd_pub, "DATA", 4);
        if (n == -1) {
            TEST_ASSERT_EQUAL(ENOMEM, errno);
            break;
        }
    }
    
    close(fd_pub);
}

// TC-V3-FIFO-E003: Subscriber lent vs rapides
void test_TC_V3_FIFO_E003(void) {
    int fd_pub = open("/dev/succube95", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube95", O_WRONLY, 0);
    int fd_sub1 = open("/dev/succube95", O_RDONLY, 0);
    int fd_sub2 = open("/dev/succube95", O_RDONLY, 0);
    int fd_sub3 = open("/dev/succube95", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    for (int i = 0; i < 100; i++) {
        write(fd_pub, "DATA", 4);
    }
    
    char buf[4];
    for (int i = 0; i < 100; i++) {
        TEST_ASSERT_EQUAL(4, read(fd_sub1, buf, 4));
        TEST_ASSERT_EQUAL(4, read(fd_sub2, buf, 4));
    }
    
    for (int i = 0; i < 100; i++) {
        TEST_ASSERT_EQUAL(4, read(fd_sub3, buf, 4));
    }
    
    close(fd_pub);
    close(fd_sub1);
    close(fd_sub2);
    close(fd_sub3);
}

// TC-V3-FIFO-E004: Fermeture subscriber avec messages non lus
void test_TC_V3_FIFO_E004(void) {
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

// TC-V3-FIFO-E005: File très longue (1000 messages)
void test_TC_V3_FIFO_E005(void) {
    int fd_pub = open("/dev/succube97", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube97", O_WRONLY, 0);
    int fd_sub = open("/dev/succube97", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    for (int i = 0; i < 1000; i++) {
        TEST_ASSERT_EQUAL(4, write(fd_pub, "DATA", 4));
    }
    
    char buf[4];
    for (int i = 0; i < 1000; i++) {
        TEST_ASSERT_EQUAL(4, read(fd_sub, buf, 4));
        TEST_ASSERT_EQUAL_MEMORY("DATA", buf, 4);
    }
    
    close(fd_pub);
    close(fd_sub);
}