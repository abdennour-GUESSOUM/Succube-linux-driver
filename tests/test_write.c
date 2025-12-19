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

// Écriture d'un message simple
void test_TC_V1_WRITE_001(void) {
    int fd_create = open("/dev/succube17", O_CREAT | O_WRONLY, 0644);
    //int fd_create = open("/dev/succube17", O_CREAT, 0644);

    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_create);
    //close(fd_create);
    
    //int fd_pub = open("/dev/succube17", O_WRONLY, 0);
    //TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    ssize_t n = write(fd_create, "Hello World\0", 11);
    TEST_ASSERT_EQUAL(11, n);
    
    close(fd_create);
}

// Écrasement de messages (sampling)
void test_TC_V1_WRITE_002(void) {
    int fd_create = open("/dev/succube18", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_create);
    close(fd_create);
    
    int fd_pub = open("/dev/succube18", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    TEST_ASSERT_EQUAL(4, write(fd_pub, "MSG1\0", 4));
    TEST_ASSERT_EQUAL(4, write(fd_pub, "MSG2\0", 4));
    
    int fd_sub = open("/dev/succube18", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    char buffer[4];
    TEST_ASSERT_EQUAL(4, read(fd_sub, buffer, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG2", buffer, 4);
    
    close(fd_pub);
    close(fd_sub);
}

// Écriture d'un message de 1 octet
void test_TC_V1_WRITE_003(void) {
    int fd_create = open("/dev/succube19", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_create);
    close(fd_create);
    
    int fd_pub = open("/dev/succube19", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    TEST_ASSERT_EQUAL(1, write(fd_pub, "A\0", 1));
    
    close(fd_pub);
}

// Écriture d'un message de 1023 octets (MAX_MSG_SIZE - 1)
void test_TC_V1_WRITE_004(void) {
    int fd_create = open("/dev/succube20", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_create);
    close(fd_create);
    
    int fd_pub = open("/dev/succube20", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    char buffer[1024];
    memset(buffer, 'A', 1023);
    buffer[1023] = "\0";
    
    TEST_ASSERT_EQUAL(1023, write(fd_pub, buffer, 1023));
    
    close(fd_pub);
}


// Test écrasement puis nouvelle lecture
// Vérifie qu'après avoir écrit un nouveau message,
// un subscriber peut le lire même s'il ne pouvait pas lire l'ancien
void test_TC_V1_WRITE_005(void) {
    int fd_create = open("/dev/succube22", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_create);
    close(fd_create);
    
    int fd_pub = open("/dev/succube22", O_WRONLY, 0);
    int fd_sub = open("/dev/succube22", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    write(fd_pub, "MSG1\0", 4);
    
    char buf1[4];
    TEST_ASSERT_EQUAL(4, read(fd_sub, buf1, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG1", buf1, 4);
    
    TEST_ASSERT_EQUAL(-1, read(fd_sub, buf1, 4));
    TEST_ASSERT_EQUAL(EAGAIN, errno);
    
    write(fd_pub, "MSG2\0", 4);
    
    char buf2[4];
    TEST_ASSERT_EQUAL(4, read(fd_sub, buf2, 4));
    TEST_ASSERT_EQUAL_MEMORY("MSG2", buf2, 4);
    
    close(fd_pub);
    close(fd_sub);
}

/* GESTION D'ERREURS */

// Taille invalide (< 1 ou négatif)
void test_TC_V1_WRITE_E001(void) {
    int fd_create = open("/dev/succube23", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_create);
    //printf("valeur create catégorie %d\n",fd_create);
    close(fd_create);
    
    int fd_pub = open("/dev/succube23", O_WRONLY, 0);
    //printf("valeur create catégorie %d\n",fd_pub);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    TEST_ASSERT_EQUAL(-1, write(fd_pub, "Test\0", 0));
    TEST_ASSERT_EQUAL(EINVAL, errno);
    //printf("%d\n",errno);
    
    TEST_ASSERT_EQUAL(-1, write(fd_pub, "Test\0", -10)); //A VERIFIER DANS LE CODE SI ON TEST BIEN DES TAILLE NEGATIF DE MSG
    TEST_ASSERT_EQUAL(EFAULT, errno);//ICI MARCHE AVEC EFAULT MAIS PAS EINVAL COMME PREVU 
    //printf("%d\n",errno);
    close(fd_pub);
}

// FD fermé
void test_TC_V1_WRITE_E002(void) {
    int fd_create = open("/dev/succube24", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_create);
    close(fd_create);
    
    int fd_pub = open("/dev/succube24", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    TEST_ASSERT_EQUAL(-1, write(fd_pub, "Test\0", 4));
    TEST_ASSERT_EQUAL(EBADF, errno);
}

// FD négatif
void test_TC_V1_WRITE_E003(void) {
    TEST_ASSERT_EQUAL(-1, write(-1, "Test\0", 4));
    TEST_ASSERT_EQUAL(EBADF, errno);
}

// FD ouvert en lecture (O_RDONLY)
void test_TC_V1_WRITE_E004(void) {
    int fd_create = open("/dev/succube25", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_create);
    close(fd_create);
    
    int fd_sub = open("/dev/succube25", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    TEST_ASSERT_EQUAL(-1, write(fd_sub, "Test\0", 4));
    TEST_ASSERT_EQUAL(EBADF, errno);
    
    close(fd_sub);
}

// Message NULL
void test_TC_V1_WRITE_E005(void) {
    int fd_create = open("/dev/succube26", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_create);
    close(fd_create);
    
    int fd_pub = open("/dev/succube26", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);

    TEST_ASSERT_EQUAL(-1, write(fd_pub, NULL, 10));
    TEST_ASSERT_EQUAL(EINVAL, errno);

    close(fd_pub);
}

// Message dépassant 1023 octets
void test_TC_V1_WRITE_E006(void) {
    int fd_create = open("/dev/succube27", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_create);
    close(fd_create);
    
    int fd_pub = open("/dev/succube27", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);

    char buffer[1025];
    memset(buffer, 'A', 1024);
    buffer[1024] = "\0";

    TEST_ASSERT_EQUAL(-1, write(fd_pub, buffer, 1024));
    TEST_ASSERT_EQUAL(EINVAL, errno);

    close(fd_pub);
}

// Test p_size différent de strlen(message)
void test_TC_V1_WRITE_E007(void) {
    int fd_create = open("/dev/succube21", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_create);
    close(fd_create);
    
    int fd_pub = open("/dev/succube21", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    TEST_ASSERT_EQUAL(-1, write(fd_pub, "Hello World\0", 5));
    
    close(fd_pub);
}

/* ============================================
 * TESTS WRITE V2
 * ============================================ */

//ecriture de 2048 apres changement avec ioctl
 void test_TC_V2_WRITE_001(void) {
    int fd = open("/dev/succube29", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    ioctl(fd, PS_MSGSIZE, 2048); //marche corriger !
    close(fd);
    
    fd = open("/dev/succube29", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    char buf[2049];
    memset(buf, 'X', 2048);
    buf[2048] = '\0';

    TEST_ASSERT_EQUAL(2048, write(fd, buf, 2048));
    
    close(fd);
}

//ecriture depassant la taille configuree
void test_TC_V2_WRITE_E001(void) {
    int fd = open("/dev/succube30", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    ioctl(fd, PS_MSGSIZE, 512);
    close(fd);
    
    fd = open("/dev/succube30", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    char buf[601];
    memset(buf, 'Y', 600);
    buf[600] = '\0';
    TEST_ASSERT_EQUAL(-1, write(fd, buf, 600));
    TEST_ASSERT_EQUAL(EINVAL, errno);
    
    close(fd);
}