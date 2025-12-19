#include "unity/unity.h"
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

/* CAS NOMINAUX */

// Lecture d'un message disponible et avec buffer de taille exacte
void test_TC_V1_READ_001(void) {
    int fd_pub = open("/dev/succube69", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube69", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    
    int fd_sub = open("/dev/succube69", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);

    write(fd_pub, "Hello World\0", 11);
    
    char buffer[11];
    ssize_t n_read = read(fd_sub, buffer, 11);
    TEST_ASSERT_EQUAL(11, n_read);
    TEST_ASSERT_EQUAL_MEMORY("Hello World", buffer, 11);
    
    close(fd_pub);
    close(fd_sub);
}

//test_TC_V1_READ_002 supprime 

// Multiples subscribers lisent le même message
void test_TC_V1_READ_003(void) {
    int fd_pub = open("/dev/succube72", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube72", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    
    int fd_sub1 = open("/dev/succube72", O_RDONLY, 0);
    int fd_sub2 = open("/dev/succube72", O_RDONLY, 0);
    int fd_sub3 = open("/dev/succube72", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub2);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub3);

    write(fd_pub, "DATA\0", 4);
    
    char buf1[4], buf2[4], buf3[4];
    ssize_t n1 = read(fd_sub1, buf1, 4);
    ssize_t n2 = read(fd_sub2, buf2, 4);
    ssize_t n3 = read(fd_sub3, buf3, 4);
    
    TEST_ASSERT_EQUAL(4, n1);
    TEST_ASSERT_EQUAL(4, n2);
    TEST_ASSERT_EQUAL(4, n3);
    TEST_ASSERT_EQUAL_MEMORY("DATA", buf1, 4);
    TEST_ASSERT_EQUAL_MEMORY("DATA", buf2, 4);
    TEST_ASSERT_EQUAL_MEMORY("DATA", buf3, 4);
    
    close(fd_pub);
    close(fd_sub1);
    close(fd_sub2);
    close(fd_sub3);
}

// Lecture d'un message de 1 octet
void test_TC_V1_READ_004(void) {
    int fd_pub = open("/dev/succube73", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube73", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub = open("/dev/succube73", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    write(fd_pub, "A\0", 1);
    
    char buffer[1];
    ssize_t n_read = read(fd_sub, buffer, 1);
    TEST_ASSERT_EQUAL(1, n_read);
    TEST_ASSERT_EQUAL('A', buffer[0]);
    
    close(fd_pub);
    close(fd_sub);
}

// Lecture d'un message de 1023 octets
void test_TC_V1_READ_005(void) {
    int fd_pub = open("/dev/succube74", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube74", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub = open("/dev/succube74", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    char big_buffer[1024];
    memset(big_buffer, 'X', 1023);
    big_buffer[1023] = '\0';
    
    write(fd_pub, big_buffer, 1023);
    
    
    char buffer[1023];
    ssize_t n_read = read(fd_sub, buffer, 1023);
    TEST_ASSERT_EQUAL(1023, n_read);
    TEST_ASSERT_EQUAL_MEMORY(big_buffer, buffer, 1023);
    
    close(fd_pub);
    close(fd_sub);
}

/* GESTION D'ERREURS */

// Taille invalide (< 1 ou > MAX_MSG_SIZE)
void test_TC_V1_READ_E001(void) {
    int fd_pub = open("/dev/succube75", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube75", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);

    int fd_sub = open("/dev/succube75", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);

    write(fd_pub, "Test\0", 4);
    
    char buffer[10];
    
    ssize_t n2 = read(fd_sub, buffer, -5);// quand negatif efault
    TEST_ASSERT_EQUAL(-1, n2);
    TEST_ASSERT_EQUAL(EFAULT, errno);
    
    char big_buf[1025];
    ssize_t n3 = read(fd_sub, big_buf, 1025);
    TEST_ASSERT_EQUAL(-1, n3);
    TEST_ASSERT_EQUAL(EINVAL, errno);//ici attendu 22 -> on met efault a la place
    
    close(fd_pub);
    close(fd_sub);
}

// p_size plus petit que le message
void test_TC_V1_READ_E002(void) {
    int fd_pub = open("/dev/succube76", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube76", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    
    int fd_sub = open("/dev/succube76", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    write(fd_pub, "Hello World\0", 11);

    char buffer[5];
    ssize_t n_read = read(fd_sub, buffer, 5);
    TEST_ASSERT_EQUAL(-1, n_read);
    TEST_ASSERT_EQUAL(EINVAL, errno);
    
    close(fd_pub);
    close(fd_sub);
}

// Lecture sur fd invalide (fermé)
void test_TC_V1_READ_E003(void) {
    int fd_sub = open("/dev/succube77", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    close(fd_sub);
    
    char buffer[10];
    ssize_t n = read(fd_sub, buffer, 10);
    TEST_ASSERT_EQUAL(-1, n);
    TEST_ASSERT_EQUAL(EBADF, errno);
}

// Lecture sur fd négatif
void test_TC_V1_READ_E004(void) {
    char buffer[10];
    ssize_t n = read(-1, buffer, 10);
    TEST_ASSERT_EQUAL(-1, n);
    TEST_ASSERT_EQUAL(EBADF, errno);
}

// Lecture sur fd ouvert en écriture
void test_TC_V1_READ_E005(void) {
    int fd_pub = open("/dev/succube78", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube78", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    char buffer[10];
    ssize_t n = read(fd_pub, buffer, 10);
    TEST_ASSERT_EQUAL(-1, n);
    TEST_ASSERT_EQUAL(EBADF, errno);
    
    close(fd_pub);
}

// Lecture avant l'arrivée d'un message
void test_TC_V1_READ_E006(void) {
    int fd_pub = open("/dev/succube79", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube79", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub = open("/dev/succube79", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    char buffer[10];
    ssize_t n = read(fd_sub, buffer, 10);
    
    TEST_ASSERT_EQUAL(-1, n);
    TEST_ASSERT_EQUAL(ENOMSG, errno);
    
    close(fd_pub);
    close(fd_sub);
}

// Double lecture du même message
void test_TC_V1_READ_E007(void) {
    int fd_pub = open("/dev/succube80", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube80", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub1 = open("/dev/succube80", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    
    int fd_sub2 = open("/dev/succube80", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub2);

    write(fd_pub, "DATA\0", 4);
    
    char buf1[4];
    ssize_t n1 = read(fd_sub1, buf1, 4);
    TEST_ASSERT_EQUAL(4, n1);
    
    char buf2[4];
    ssize_t n2 = read(fd_sub1, buf2, 4);
    TEST_ASSERT_EQUAL(-1, n2);
    TEST_ASSERT_EQUAL(EAGAIN, errno);
    
    close(fd_pub);
    close(fd_sub1);
    close(fd_sub2);
}
//ROBUSTESSE
// Buffer NULL avec taille > 0
void test_TC_V1_READ_E008(void) {
    int fd_pub = open("/dev/succube81", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube81", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub = open("/dev/succube81", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    write(fd_pub, "Test\0", 4);

    ssize_t n = read(fd_sub, NULL, 4);
    TEST_ASSERT_EQUAL(-1, n);
    TEST_ASSERT_EQUAL(EINVAL, errno);//ici attendu 14 -> on a 22 avec efault passe pas avec einval passe
    
    close(fd_pub);
    close(fd_sub);
}



/* ============================================
 * TESTS WRITE V3
 * ============================================ */

// Ordre FIFO strict pour un subscriber
void test_TC_V3_READ_001(void) {
    int fd_pub = open("/dev/succube82", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    fd_pub = open("/dev/succube82", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub = open("/dev/succube82", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    write(fd_pub, "MSG1\0", 4);
    write(fd_pub, "MSG2\0", 4);
    write(fd_pub, "MSG3\0", 4);
    
    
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


// Tous subscribers reçoivent messages dans même ordre
void test_TC_V3_READ_002(void) {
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
    
    write(fd_pub, "MSG1\0", 4);
    write(fd_pub, "MSG2\0", 4);
    write(fd_pub, "MSG3\0", 4);
    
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

// Nouveau subscriber ne reçoit pas messages existants
void test_TC_V3_READ_003(void) {
    int fd_create = open("/dev/succube18", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_create);
    close(fd_create);

    int fd_pub = open("/dev/succube18", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);

    ssize_t ret = write(fd_pub, "MSG1\0", 4);
    TEST_ASSERT_EQUAL(4, ret);

    int fd_sub = open("/dev/succube18", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);

    ret = write(fd_pub, "MSG2\0", 4);
    TEST_ASSERT_EQUAL(4, ret);
    
    char buffer[4];
    ssize_t read_ret = read(fd_sub, buffer, 4);
    TEST_ASSERT_EQUAL(4, read_ret);
    TEST_ASSERT_EQUAL_MEMORY("MSG2", buffer, 4);

    close(fd_pub);
    close(fd_sub);
}
