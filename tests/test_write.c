#include "Unity/src/unity.h"
#include "utils.h"
#include "pubsub.h"
#include <errno.h>
#include <string.h>

/* CAS NOMINAUX */

void test_TC_V1_WRITE_001(void) {
    // Écriture d'un message simple
    int fd_pub = open("write_cat1", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    ssize_t n = write(fd_pub, "Hello World", 11);
    TEST_ASSERT_EQUAL(11, n);
    
    close(fd_pub);
}

void test_TC_V1_WRITE_002(void) {
    // Écrasement de messages (sampling)
    int fd_pub = open("write_cat2", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    ssize_t n1 = write(fd_pub, "MSG1", 4);
    TEST_ASSERT_EQUAL(4, n1);
    
    ssize_t n2 = write(fd_pub, "MSG2", 4);
    TEST_ASSERT_EQUAL(4, n2);
    
    // Vérifier que seul MSG2 est disponible
    int fd_sub = open("write_cat2", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    char buffer[4];
    ssize_t n_read = read(fd_sub, buffer, 4);
    TEST_ASSERT_EQUAL(4, n_read);
    TEST_ASSERT_EQUAL_MEMORY("MSG2", buffer, 4);
    
    close(fd_pub);
    close(fd_sub);
}

void test_TC_V1_WRITE_003(void) {
    // Écriture d'un message de 1 octet
    int fd_pub = open("write_cat3", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    ssize_t n = write(fd_pub, "A", 1);
    TEST_ASSERT_EQUAL(1, n);
    
    close(fd_pub);
}

void test_TC_V1_WRITE_004(void) {
    // Écriture d'un message de 1023 octets (MAX_MSG_SIZE - 1)
    int fd_pub = open("write_cat4", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    char buffer[1024];
    memset(buffer, 'A', 1023);
    buffer[1023] = '\0';
    
    ssize_t n = write(fd_pub, buffer, 1023);
    TEST_ASSERT_EQUAL(1023, n);
    
    close(fd_pub);
}

void test_TC_V1_WRITE_005(void) {
    // Test p_size différent de strlen(message)
    int fd_pub = open("write_cat5", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    // p_size = 5, strlen = 11
    ssize_t n = write(fd_pub, "Hello World", 5);
    TEST_ASSERT_EQUAL(-1, n);
    TEST_ASSERT_EQUAL(EINVAL, errno);
    
    close(fd_pub);
}

void test_TC_V1_WRITE_006(void) {
    // Test écrasement puis nouvelle lecture
    // Vérifie qu'après avoir écrit un nouveau message,
    // un subscriber peut le lire même s'il ne pouvait pas lire l'ancien
    
    int fd_pub = open("write_cat6", O_CREAT, 0644);
    int fd_sub = open("write_cat6", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    // Écrire message 1
    write(fd_pub, "MSG1", 4);
    
    // Subscriber lit message 1
    char buf1[4];
    ssize_t n1 = read(fd_sub, buf1, 4);
    TEST_ASSERT_EQUAL(4, n1);
    TEST_ASSERT_EQUAL_MEMORY("MSG1", buf1, 4);
    
    // Tenter de relire (doit échouer - EAGAIN)
    char buf_fail[4];
    ssize_t n_fail = read(fd_sub, buf_fail, 4);
    TEST_ASSERT_EQUAL(-1, n_fail);
    TEST_ASSERT_EQUAL(EAGAIN, errno);
    
    // Écrire nouveau message (écrase l'ancien)
    write(fd_pub, "MSG2", 4);
    
    // Subscriber peut maintenant lire le nouveau message
    char buf2[4];
    ssize_t n2 = read(fd_sub, buf2, 4);
    TEST_ASSERT_EQUAL(4, n2);
    TEST_ASSERT_EQUAL_MEMORY("MSG2", buf2, 4);
    
    close(fd_pub);
    close(fd_sub);
}

/* GESTION D'ERREURS */

void test_TC_V1_WRITE_E001(void) {
    // Taille invalide (< 1 ou négatif)
    int fd_pub = open("write_err1", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    // Cas 1: p_size = 0
    ssize_t n1 = write(fd_pub, "Test", 0);
    TEST_ASSERT_EQUAL(-1, n1);
    TEST_ASSERT_EQUAL(EINVAL, errno);
    
    // Cas 2: p_size négatif
    ssize_t n2 = write(fd_pub, "Test", -10);
    TEST_ASSERT_EQUAL(-1, n2);
    TEST_ASSERT_EQUAL(EINVAL, errno);
    
    close(fd_pub);
}
void test_TC_V1_WRITE_E002(void) {
    // FD fermé
    int fd_pub = open("write_err2", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
    
    ssize_t n = write(fd_pub, "Test", 4);
    TEST_ASSERT_EQUAL(-1, n);
    TEST_ASSERT_EQUAL(EBADF, errno);
}

void test_TC_V1_WRITE_E003(void) {
    // FD négatif
    ssize_t n = write(-1, "Test", 4);
    TEST_ASSERT_EQUAL(-1, n);
    TEST_ASSERT_EQUAL(EBADF, errno);
}

void test_TC_V1_WRITE_E004(void) {
    // FD ouvert en lecture (O_RDONLY)
    int fd_create = open("write_err4", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_create);
    close(fd_create);
    
    int fd_sub = open("write_err4", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    ssize_t n = write(fd_sub, "Test", 4);
    TEST_ASSERT_EQUAL(-1, n);
    TEST_ASSERT_EQUAL(EBADF, errno);
    
    close(fd_sub);
}

void test_TC_V1_WRITE_E005(void) {
    // Message NULL
    int fd_pub = open("write_err5", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);

    ssize_t n = write(fd_pub, NULL, 10);
    TEST_ASSERT_EQUAL(-1, n);
    TEST_ASSERT_EQUAL(EINVAL, errno);

    close(fd_pub);
}

void test_TC_V1_WRITE_E006(void) {
    // Message dépassant 1024 octets
    int fd_pub = open("write_err6", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);

    char buffer[1025];
    memset(buffer, 'A', 1025);

    ssize_t n = write(fd_pub, buffer, 1025);
    TEST_ASSERT_EQUAL(-1, n);
    TEST_ASSERT_EQUAL(EINVAL, errno);

    close(fd_pub);
}

void test_TC_V1_WRITE_E007(void) {
    // Buffer NULL avec taille > 0
    int fd_pub = open("write_err7", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);

    ssize_t n = write(fd_pub, NULL, 10);
    TEST_ASSERT_EQUAL(-1, n);
    TEST_ASSERT_EQUAL(EINVAL, errno);

    close(fd_pub);
}