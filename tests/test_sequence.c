#include "unity/unity.h"
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <stdio.h>
#include <sys/ioctl.h>

// Commandes ioctl V2
#define PS_MSGSIZE       _IOW('P', 1, int)
#define PS_NPUBLISHER    _IOW('P', 2, int)
#define PS_NSUBSCRIBER   _IOW('P', 3, int)

/* TESTS DE SÉQUENCES */

// Test basique : un publisher, un subscriber, écriture puis lecture
void test_TC_V1_SEQ_001(void) {
    int fd_pub = open("/dev/succube42", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube42", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub = open("/dev/succube42", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    ssize_t n_write = write(fd_pub, "MSG", 3);
    TEST_ASSERT_EQUAL(3, n_write);
    
    char buffer[3];
    ssize_t n_read = read(fd_sub, buffer, 3);
    TEST_ASSERT_EQUAL(3, n_read);
    TEST_ASSERT_EQUAL_MEMORY("MSG", buffer, 3);
    
    close(fd_sub);
    close(fd_pub);
}

// Test limite subscribers : ouvre 10 subscribers (max défaut), vérifie le 11ème échoue,
// ferme 1 subscriber, vérifie qu'un nouveau peut s'ouvrir
void test_TC_V1_SEQ_002(void) {
    int fd_pub = open("/dev/succube43", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube43", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fds[10];
    for (int i = 0; i < 10; i++) {
        fds[i] = open("/dev/succube43", O_RDONLY, 0);
        TEST_ASSERT_GREATER_OR_EQUAL(0, fds[i]);
    }
    
    int fd11 = open("/dev/succube43", O_RDONLY, 0);
    TEST_ASSERT_EQUAL(-1, fd11);
    TEST_ASSERT_EQUAL(EUSERS, errno);
    
    close(fds[0]);
    
    fd11 = open("/dev/succube43", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd11);
    
    write(fd_pub, "DATA", 4);
    
    char buf[4];
    for (int i = 1; i < 10; i++) {
        TEST_ASSERT_EQUAL(4, read(fds[i], buf, 4));
        TEST_ASSERT_EQUAL_MEMORY("DATA", buf, 4);
    }
    
    TEST_ASSERT_EQUAL(4, read(fd11, buf, 4));
    TEST_ASSERT_EQUAL_MEMORY("DATA", buf, 4);
    
    close(fd_pub);
    for (int i = 1; i < 10; i++) close(fds[i]);
    close(fd11);
}

// Test réutilisation catégorie : ferme publisher/subscriber puis rouvre
void test_TC_V1_SEQ_003(void) {
    int fd_pub1 = open("/dev/succube44", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub1);
    close(fd_pub1);
    
    fd_pub1 = open("/dev/succube44", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub1);
    
    int fd_sub1 = open("/dev/succube44", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    
    write(fd_pub1, "FIRST", 5);
    char buf1[5];
    read(fd_sub1, buf1, 5);
    
    close(fd_pub1);
    close(fd_sub1);
    
    int fd_pub2 = open("/dev/succube44", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub2);
    
    int fd_sub2 = open("/dev/succube44", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub2);
    
    TEST_ASSERT_EQUAL(6, write(fd_pub2, "SECOND", 6));
    
    char buf2[6];
    TEST_ASSERT_EQUAL(6, read(fd_sub2, buf2, 6));
    TEST_ASSERT_EQUAL_MEMORY("SECOND", buf2, 6);
    
    close(fd_pub2);
    close(fd_sub2);
}

// Test isolation catégories : vérifie que deux catégories sont indépendantes
void test_TC_V1_SEQ_004(void) {
    int fd_pub_A = open("/dev/succube45", O_CREAT, 0644);
    int fd_pub_B = open("/dev/succube46", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub_A);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub_B);
    close(fd_pub_A);
    close(fd_pub_B);
    
    int fd_pub = open("/dev/succube45", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub = open("/dev/succube46", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    TEST_ASSERT_EQUAL(6, write(fd_pub, "DATA_A", 6));
    
    int fd_pub_B2 = open("/dev/succube46", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub_B2);
    write(fd_pub_B2, "DATA_B", 6);
    
    char buffer[6];
    TEST_ASSERT_EQUAL(6, read(fd_sub, buffer, 6));
    TEST_ASSERT_EQUAL_MEMORY("DATA_B", buffer, 6);
    
    close(fd_pub);
    close(fd_sub);
    close(fd_pub_B2);
}

// Test écrasement messages : écrit 5 messages, vérifie que seul le dernier est lu
void test_TC_V1_SEQ_005(void) {
    int fd_pub = open("/dev/succube47", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube47", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub = open("/dev/succube47", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    write(fd_pub, "MSG1", 4);
    write(fd_pub, "MSG2", 4);
    write(fd_pub, "MSG3", 4);
    write(fd_pub, "MSG4", 4);
    write(fd_pub, "MSG5", 4);
    
    char buffer[4];
    TEST_ASSERT_EQUAL(4, read(fd_sub, buffer, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG5", buffer, 4);
    
    close(fd_pub);
    close(fd_sub);
}

// Test changement publisher : subscriber lit message avant et après changement de publisher
void test_TC_V1_SEQ_006(void) {
    int fd_pub1 = open("/dev/succube48", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub1);
    close(fd_pub1);
    
    fd_pub1 = open("/dev/succube48", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub1);
    
    write(fd_pub1, "BEFORE", 6);
    
    int fd_sub = open("/dev/succube48", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    char buf1[6];
    TEST_ASSERT_EQUAL(6, read(fd_sub, buf1, 6));
    TEST_ASSERT_EQUAL_MEMORY("BEFORE", buf1, 6);
    
    close(fd_pub1);
    
    int fd_pub2 = open("/dev/succube48", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub2);
    
    write(fd_pub2, "AFTER", 5);
    
    char buf2[5];
    TEST_ASSERT_EQUAL(5, read(fd_sub, buf2, 5));
    TEST_ASSERT_EQUAL_MEMORY("AFTER", buf2, 5);
    
    close(fd_pub2);
    close(fd_sub);
}

// Test ouvertures multiples : crée et utilise 8 catégories simultanément
void test_TC_V1_SEQ_007(void) {
    for (int i = 0; i < 8; i++) {
        char dev_path[32];
        snprintf(dev_path, sizeof(dev_path), "/dev/succube%d", 49 + i);
        
        int fd_pub = open(dev_path, O_CREAT, 0644);
        TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
        close(fd_pub);
        
        fd_pub = open(dev_path, O_WRONLY, 0);
        TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
        
        int fd_sub = open(dev_path, O_RDONLY, 0);
        TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
        
        write(fd_pub, "TEST", 4);
        
        char buffer[4];
        TEST_ASSERT_EQUAL(4, read(fd_sub, buffer, 4));
        
        close(fd_pub);
        close(fd_sub);
    }
}

// Test gestion dynamique subscribers : 2 subscribers lisent, 1 se ferme, nouveau subscriber lit
void test_TC_V1_SEQ_008(void) {
    int fd_pub = open("/dev/succube57", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube57", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub1 = open("/dev/succube57", O_RDONLY, 0);
    int fd_sub2 = open("/dev/succube57", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub2);
    
    write(fd_pub, "PHASE1", 6);
    
    char buf1[6], buf2[6];
    read(fd_sub1, buf1, 6);
    read(fd_sub2, buf2, 6);
    TEST_ASSERT_EQUAL_MEMORY("PHASE1", buf1, 6);
    TEST_ASSERT_EQUAL_MEMORY("PHASE1", buf2, 6);
    
    close(fd_sub1);
    
    int fd_sub3 = open("/dev/succube57", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub3);
    
    write(fd_pub, "PHASE2", 6);
    
    char buf2_2[6], buf3[6];
    read(fd_sub2, buf2_2, 6);
    read(fd_sub3, buf3, 6);
    TEST_ASSERT_EQUAL_MEMORY("PHASE2", buf2_2, 6);
    TEST_ASSERT_EQUAL_MEMORY("PHASE2", buf3, 6);
    
    close(fd_pub);
    close(fd_sub2);
    close(fd_sub3);
}

/* ============================================
 * TESTS SÉQUENCES V2
 * ============================================ */

// Test V2 : ioctl pour 4096 octets et 20 subscribers
void test_TC_V2_SEQ_001(void) {
    int fd = open("/dev/succube58", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    TEST_ASSERT_EQUAL(0, ioctl(fd, PS_MSGSIZE, 4096));
    TEST_ASSERT_EQUAL(0, ioctl(fd, PS_NSUBSCRIBER, 20));
    
    close(fd);
    
    fd = open("/dev/succube58", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    int fds[20];
    for (int i = 0; i < 20; i++) {
        fds[i] = open("/dev/succube58", O_RDONLY, 0);
        TEST_ASSERT_GREATER_OR_EQUAL(0, fds[i]);
    }
    
    char buf_w[4000];
    memset(buf_w, 'Z', 4000);
    TEST_ASSERT_EQUAL(4000, write(fd, buf_w, 4000));
    
    for (int i = 0; i < 20; i++) {
        char buf_r[4000];
        TEST_ASSERT_EQUAL(4000, read(fds[i], buf_r, 4000));
    }
    
    for (int i = 0; i < 20; i++) close(fds[i]);
    close(fd);
}

// Test V2 : ioctl refusé après ouverture subscriber
void test_TC_V2_SEQ_002(void) {
    int fd = open("/dev/succube59", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    TEST_ASSERT_EQUAL(0, ioctl(fd, PS_MSGSIZE, 2048));
    
    int fd_sub = open("/dev/succube59", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    int ret = ioctl(fd, PS_MSGSIZE, 4096);
    TEST_ASSERT_EQUAL(-1, ret);
    TEST_ASSERT_EQUAL(EPERM, errno);
    
    close(fd_sub);
    close(fd);
}

/* ============================================
 * TESTS SÉQUENCES V3
 * ============================================ */

// TC-V3-SEQ-001: Scénario complet producteur-consommateur
void test_TC_V3_SEQ_001(void) {
    int fd = open("/dev/succube93", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    close(fd);
    
    int fd_pub = open("/dev/succube93", O_WRONLY, 0);
    int fd_sub1 = open("/dev/succube93", O_RDONLY, 0);
    int fd_sub2 = open("/dev/succube93", O_RDONLY, 0);
    int fd_sub3 = open("/dev/succube93", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub2);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub3);
    
    // Pub écrit 10 messages
    for (int i = 1; i <= 10; i++) {
        char msg[4];
        snprintf(msg, 4, "M%02d", i);
        write(fd_pub, msg, 3);
    }
    
    // Sub1 lit tous
    char buf[3];
    for (int i = 1; i <= 10; i++) {
        TEST_ASSERT_EQUAL(3, read(fd_sub1, buf, 3));
    }
    
    // Sub2 lit 5 premiers
    for (int i = 1; i <= 5; i++) {
        TEST_ASSERT_EQUAL(3, read(fd_sub2, buf, 3));
    }
    
    // Sub3 lit tous
    for (int i = 1; i <= 10; i++) {
        TEST_ASSERT_EQUAL(3, read(fd_sub3, buf, 3));
    }
    
    // Sub2 lit 5 derniers
    for (int i = 6; i <= 10; i++) {
        TEST_ASSERT_EQUAL(3, read(fd_sub2, buf, 3));
    }
    
    close(fd_pub);
    close(fd_sub1);
    close(fd_sub2);
    close(fd_sub3);
}

// TC-V3-SEQ-002: Ajout dynamique de subscribers
void test_TC_V3_SEQ_002(void) {
    int fd_pub = open("/dev/succube94", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube94", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub1 = open("/dev/succube94", O_RDONLY, 0);
    int fd_sub2 = open("/dev/succube94", O_RDONLY, 0);
    int fd_sub3 = open("/dev/succube94", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub2);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub3);

    for (int i = 1; i <= 10; i++) {
        char msg[4];
        snprintf(msg, 4, "M%02d", i);
        write(fd_pub, msg, 3);
    }
    
    char buf[3];
    for (int i = 1; i <= 5; i++) {
        TEST_ASSERT_EQUAL(3, read(fd_sub1, buf, 3));
    }
    
    for (int i = 1; i <= 3; i++) {
        TEST_ASSERT_EQUAL(3, read(fd_sub2, buf, 3));
    }
    
    for (int i = 1; i <= 10; i++) {
        TEST_ASSERT_EQUAL(3, read(fd_sub3, buf, 3));
    }
    
    for (int i = 6; i <= 10; i++) {
        TEST_ASSERT_EQUAL(3, read(fd_sub1, buf, 3));
    }
    
    for (int i = 4; i <= 10; i++) {
        TEST_ASSERT_EQUAL(3, read(fd_sub2, buf, 3));
    }
    
    close(fd_pub);
    close(fd_sub1);
    close(fd_sub2);
    close(fd_sub3);
}

// TC-V3-SEQ-003: Compatibilité V1/V2 avec V3
void test_TC_V3_SEQ_003(void) {
    int fd_pub = open("/dev/succube105", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube105", O_WRONLY, 0);
    int fd_sub = open("/dev/succube105", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    write(fd_pub, "MSG", 3);
    
    char buf[3];
    TEST_ASSERT_EQUAL(3, read(fd_sub, buf, 3));
    TEST_ASSERT_EQUAL_MEMORY("MSG", buf, 3);
    
    close(fd_pub);
    close(fd_sub);
}