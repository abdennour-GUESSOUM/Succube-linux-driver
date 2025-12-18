#include "unity/unity.h"
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

/* CAS NOMINAUX */

void test_TC_V1_READ_001(void) {
    // Lecture d'un message disponible
    int fd_pub = open("/dev/succube0", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    write(fd_pub, "Hello World", 11);
    
    int fd_sub = open("/dev/succube0", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    char buffer[11];
    ssize_t n_read = read(fd_sub, buffer, 11);
    TEST_ASSERT_EQUAL(11, n_read);
    TEST_ASSERT_EQUAL_MEMORY("Hello World", buffer, 11);
    
    close(fd_pub);
    close(fd_sub);
}

void test_TC_V1_READ_002(void) {
    // Lecture avec buffer de taille exacte
    // Contrainte implémentation: p_size doit être exactement égal à last_msg_size
    int fd_pub = open("/dev/succube1", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    write(fd_pub, "Hello", 5);
    
    int fd_sub = open("/dev/succube1", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    // Buffer de taille exacte (5 pour message de 5)
    char buffer[5];
    ssize_t n_read = read(fd_sub, buffer, 5);
    
    TEST_ASSERT_EQUAL(5, n_read);
    TEST_ASSERT_EQUAL_MEMORY("Hello", buffer, 5);
    
    close(fd_pub);
    close(fd_sub);
}

void test_TC_V1_READ_003(void) {
    // Lecture du dernier message (sampling)
    int fd_pub = open("/dev/succube2", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    write(fd_pub, "MSG1", 4);
    write(fd_pub, "MSG2", 4);
    write(fd_pub, "MSG3", 4);
    
    int fd_sub = open("/dev/succube2", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    char buffer[4];
    ssize_t n_read = read(fd_sub, buffer, 4);
    TEST_ASSERT_EQUAL(4, n_read);
    TEST_ASSERT_EQUAL_MEMORY("MSG3", buffer, 4);
    
    close(fd_pub);
    close(fd_sub);
}

void test_TC_V1_READ_004(void) {
    // Multiples subscribers lisent le même message
    int fd_pub = open("/dev/succube3", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    write(fd_pub, "DATA", 4);
    
    int fd_sub1 = open("/dev/succube3", O_RDONLY, 0);
    int fd_sub2 = open("/dev/succube3", O_RDONLY, 0);
    int fd_sub3 = open("/dev/succube3", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub2);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub3);
    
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

void test_TC_V1_READ_005(void) {
    // Lecture d'un message de 1 octet
    int fd_pub = open("/dev/succube4", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    write(fd_pub, "A", 1);
    
    int fd_sub = open("/dev/succube4", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    char buffer[1];
    ssize_t n_read = read(fd_sub, buffer, 1);
    TEST_ASSERT_EQUAL(1, n_read);
    TEST_ASSERT_EQUAL('A', buffer[0]);
    
    close(fd_pub);
    close(fd_sub);
}

void test_TC_V1_READ_006(void) {
    // Lecture d'un message de 1023 octets
    int fd_pub = open("/dev/succube5", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    char big_buffer[1024];
    memset(big_buffer, 'X', 1023);
    big_buffer[1023] = '\0';
    
    write(fd_pub, big_buffer, 1023);
    
    int fd_sub = open("/dev/succube5", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    char buffer[1023];
    ssize_t n_read = read(fd_sub, buffer, 1023);
    TEST_ASSERT_EQUAL(1023, n_read);
    TEST_ASSERT_EQUAL_MEMORY(big_buffer, buffer, 1023);
    
    close(fd_pub);
    close(fd_sub);
}

/* GESTION D'ERREURS */

void test_TC_V1_READ_E001(void) {
    // Taille invalide (< 1 ou > MAX_MSG_SIZE)
    int fd_pub = open("/dev/succube6", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    write(fd_pub, "Test", 4);
    
    int fd_sub = open("/dev/succube6", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    char buffer[10];
    
    // Cas 1: p_size = 0
    ssize_t n1 = read(fd_sub, buffer, 0);
    TEST_ASSERT_EQUAL(-1, n1);
    TEST_ASSERT_EQUAL(EINVAL, errno);
    
    // Cas 2: p_size négatif
    ssize_t n2 = read(fd_sub, buffer, -5);
    TEST_ASSERT_EQUAL(-1, n2);
    TEST_ASSERT_EQUAL(EINVAL, errno);
    
    // Cas 3: p_size > MAX_MSG_SIZE
    char big_buf[1025];
    ssize_t n3 = read(fd_sub, big_buf, 1025);
    TEST_ASSERT_EQUAL(-1, n3);
    TEST_ASSERT_EQUAL(EINVAL, errno);
    
    close(fd_pub);
    close(fd_sub);
}

void test_TC_V1_READ_E002(void) {
    // Buffer plus petit que le message (doit échouer)
    int fd_pub = open("/dev/succube7", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    write(fd_pub, "Hello World", 11);
    
    int fd_sub = open("/dev/succube7", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    char buffer[5];
    ssize_t n_read = read(fd_sub, buffer, 5);
    TEST_ASSERT_EQUAL(-1, n_read);
    TEST_ASSERT_EQUAL(EINVAL, errno);
    
    close(fd_pub);
    close(fd_sub);
}

void test_TC_V1_READ_E003(void) {
    // Lecture sur fd invalide (fermé)
    int fd_sub = open("/dev/succube0", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    close(fd_sub);
    
    char buffer[10];
    ssize_t n = read(fd_sub, buffer, 10);
    TEST_ASSERT_EQUAL(-1, n);
    TEST_ASSERT_EQUAL(EBADF, errno);
}

void test_TC_V1_READ_E004(void) {
    // Lecture sur fd négatif
    char buffer[10];
    ssize_t n = read(-1, buffer, 10);
    TEST_ASSERT_EQUAL(-1, n);
    TEST_ASSERT_EQUAL(EBADF, errno);
}

void test_TC_V1_READ_E005(void) {
    // Lecture sur fd ouvert en écriture (O_WRONLY)
    int fd_pub = open("/dev/succube1", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    char buffer[10];
    ssize_t n = read(fd_pub, buffer, 10);
    TEST_ASSERT_EQUAL(-1, n);
    TEST_ASSERT_EQUAL(EBADF, errno);
    
    close(fd_pub);
}

void test_TC_V1_READ_E006(void) {
    // Lecture avant l'arrivée d'un message
    // Comportement documenté: Retourne -1 avec errno = ENOMSG
    // Signification: Aucun message n'est disponible pour la lecture
    
    int fd_pub = open("/dev/succube2", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub = open("/dev/succube2", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    // Aucun write() n'a été effectué
    char buffer[10];
    ssize_t n = read(fd_sub, buffer, 10);
    
    TEST_ASSERT_EQUAL(-1, n);
    TEST_ASSERT_EQUAL(ENOMSG, errno);
    
    close(fd_pub);
    close(fd_sub);
}

void test_TC_V1_READ_E007(void) {
    // Double lecture du même message par le même subscriber
    // Comportement documenté: Retourne -1 avec errno = EAGAIN
    // Signification: Le message a déjà été lu par ce subscriber
    // Solution: Attendre un nouveau write() du publisher
    
    int fd_pub = open("/dev/succube3", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    write(fd_pub, "DATA", 4);
    
    int fd_sub = open("/dev/succube3", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    // Première lecture: succès
    char buf1[4];
    ssize_t n1 = read(fd_sub, buf1, 4);
    TEST_ASSERT_EQUAL(4, n1);
    
    // Deuxième lecture sans nouveau write: échec
    char buf2[4];
    ssize_t n2 = read(fd_sub, buf2, 4);
    TEST_ASSERT_EQUAL(-1, n2);
    TEST_ASSERT_EQUAL(EAGAIN, errno);
    
    close(fd_pub);
    close(fd_sub);
}

/* ROBUSTESSE */

void test_TC_V1_READ_E008(void) {
    // Buffer NULL avec taille > 0
    int fd_pub = open("/dev/succube4", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    write(fd_pub, "Test", 4);
    
    int fd_sub = open("/dev/succube4", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    ssize_t n = read(fd_sub, NULL, 4);
    TEST_ASSERT_EQUAL(-1, n);
    TEST_ASSERT_EQUAL(EFAULT, errno);
    
    close(fd_pub);
    close(fd_sub);
}