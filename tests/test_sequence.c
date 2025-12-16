#include "Unity/src/unity.h"
#include "utils.h"
#include "pubsub.h"
#include <errno.h>
#include <string.h>

/* TESTS DE SÉQUENCES */

void test_TC_V1_SEQ_001(void) {
    // Séquence basique : création, souscription, écriture, lecture
    int fd_pub = open("seq_cat1", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub = open("seq_cat1", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    ssize_t n_write = write(fd_pub, "MSG", 3);
    TEST_ASSERT_EQUAL(3, n_write);
    
    char buffer[3];
    ssize_t n_read = read(fd_sub, buffer, 3);
    TEST_ASSERT_EQUAL(3, n_read);
    TEST_ASSERT_EQUAL_MEMORY("MSG", buffer, 3);
    
    int ret1 = close(fd_sub);
    TEST_ASSERT_EQUAL(0, ret1);
    
    int ret2 = close(fd_pub);
    TEST_ASSERT_EQUAL(0, ret2);
}

void test_TC_V1_SEQ_002(void) {
    // Test limite de subscribers : 4 max, échec au 5ème, puis réouverture après fermeture
    int fd_pub = open("seq_cat2", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub1 = open("seq_cat2", O_RDONLY, 0);
    int fd_sub2 = open("seq_cat2", O_RDONLY, 0);
    int fd_sub3 = open("seq_cat2", O_RDONLY, 0);
    int fd_sub4 = open("seq_cat2", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub2);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub3);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub4);
    
    // Le 5ème subscriber doit échouer
    int fd_sub5 = open("seq_cat2", O_RDONLY, 0);
    TEST_ASSERT_EQUAL(-1, fd_sub5);
    TEST_ASSERT_EQUAL(EUSERS, errno);
    
    // Après fermeture d'un subscriber, une nouvelle souscription est possible
    int ret = close(fd_sub1);
    TEST_ASSERT_EQUAL(0, ret);
    
    fd_sub5 = open("seq_cat2", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub5);
    
    // Tous les subscribers actifs reçoivent le message
    ssize_t n_write = write(fd_pub, "DATA", 4);
    TEST_ASSERT_EQUAL(4, n_write);
    
    char buf2[4], buf3[4], buf4[4], buf5[4];
    
    ssize_t n2 = read(fd_sub2, buf2, 4);
    ssize_t n3 = read(fd_sub3, buf3, 4);
    ssize_t n4 = read(fd_sub4, buf4, 4);
    ssize_t n5 = read(fd_sub5, buf5, 4);
    
    TEST_ASSERT_EQUAL(4, n2);
    TEST_ASSERT_EQUAL(4, n3);
    TEST_ASSERT_EQUAL(4, n4);
    TEST_ASSERT_EQUAL(4, n5);
    TEST_ASSERT_EQUAL_MEMORY("DATA", buf2, 4);
    TEST_ASSERT_EQUAL_MEMORY("DATA", buf3, 4);
    TEST_ASSERT_EQUAL_MEMORY("DATA", buf4, 4);
    TEST_ASSERT_EQUAL_MEMORY("DATA", buf5, 4);
    
    close(fd_pub);
    close(fd_sub2);
    close(fd_sub3);
    close(fd_sub4);
    close(fd_sub5);
}

void test_TC_V1_SEQ_003(void) {
    // Réutilisation d'une catégorie après fermeture complète
    int fd_pub1 = open("seq_cat3", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub1);
    
    int fd_sub1 = open("seq_cat3", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    
    write(fd_pub1, "FIRST", 5);
    char buf1[5];
    read(fd_sub1, buf1, 5);
    
    close(fd_pub1);
    close(fd_sub1);
    
    // Réouverture de la catégorie avec nouveaux descripteurs
    int fd_pub2 = open("seq_cat3", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub2);
    
    int fd_sub2 = open("seq_cat3", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub2);
    
    ssize_t n_write = write(fd_pub2, "SECOND", 6);
    TEST_ASSERT_EQUAL(6, n_write);
    
    char buf2[6];
    ssize_t n_read = read(fd_sub2, buf2, 6);
    TEST_ASSERT_EQUAL(6, n_read);
    TEST_ASSERT_EQUAL_MEMORY("SECOND", buf2, 6);
    
    close(fd_pub2);
    close(fd_sub2);
}

void test_TC_V1_SEQ_004(void) {
    // Isolation entre catégories : publisher sur cat_A, subscriber sur cat_B
    int fd_pub_A = open("seq_cat_A", O_CREAT, 0644);
    int fd_pub_B = open("seq_cat_B", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub_A);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub_B);
    close(fd_pub_A);
    close(fd_pub_B);
    
    // Ouvrir publisher sur catégorie A et subscriber sur catégorie B
    int fd_pub = open("seq_cat_A", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub = open("seq_cat_B", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    // Écrire sur catégorie A
    ssize_t n_write = write(fd_pub, "DATA_A", 6);
    TEST_ASSERT_EQUAL(6, n_write);
    
    // Écrire sur catégorie B
    int fd_pub_B2 = open("seq_cat_B", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub_B2);
    write(fd_pub_B2, "DATA_B", 6);
    
    // Le subscriber sur B reçoit uniquement le message de B
    char buffer[6];
    ssize_t n_read = read(fd_sub, buffer, 6);
    TEST_ASSERT_EQUAL(6, n_read);
    TEST_ASSERT_EQUAL_MEMORY("DATA_B", buffer, 6);
    
    // Vérifier que les FDs sont distincts
    TEST_ASSERT_TRUE(fd_pub >= 0 && fd_sub >= 0);
    TEST_ASSERT_NOT_EQUAL(fd_pub, fd_sub);
    
    close(fd_pub);
    close(fd_sub);
    close(fd_pub_B2);
}

void test_TC_V1_SEQ_005(void) {
    // Écrasement du buffer : seul le dernier message est conservé
    int fd_pub = open("seq_cat5", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub = open("seq_cat5", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    // Écrire 5 messages successifs sans lecture intermédiaire
    write(fd_pub, "MSG1", 4);
    write(fd_pub, "MSG2", 4);
    write(fd_pub, "MSG3", 4);
    write(fd_pub, "MSG4", 4);
    write(fd_pub, "MSG5", 4);
    
    // Seul le dernier message doit être disponible
    char buffer[4];
    ssize_t n_read = read(fd_sub, buffer, 4);
    TEST_ASSERT_EQUAL(4, n_read);
    TEST_ASSERT_EQUAL_MEMORY("MSG5", buffer, 4);
    
    close(fd_pub);
    close(fd_sub);
}

void test_TC_V1_SEQ_006(void) {
    // Changement de publisher : subscriber reçoit messages de l'ancien et nouveau publisher
    int fd_pub1 = open("seq_cat6", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub1);
    
    write(fd_pub1, "BEFORE", 6);
    
    int fd_sub = open("seq_cat6", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    // Lire le message de l'ancien publisher
    char buf1[6];
    ssize_t n1 = read(fd_sub, buf1, 6);
    TEST_ASSERT_EQUAL(6, n1);
    TEST_ASSERT_EQUAL_MEMORY("BEFORE", buf1, 6);
    
    close(fd_pub1);
    
    // Nouveau publisher sur la même catégorie
    int fd_pub2 = open("seq_cat6", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub2);
    
    write(fd_pub2, "AFTER", 5);
    
    // Le subscriber reçoit le message du nouveau publisher
    char buf2[5];
    ssize_t n2 = read(fd_sub, buf2, 5);
    TEST_ASSERT_EQUAL(5, n2);
    TEST_ASSERT_EQUAL_MEMORY("AFTER", buf2, 5);
    
    close(fd_pub2);
    close(fd_sub);
}

void test_TC_V1_SEQ_007(void) {
    // Création et utilisation de multiples catégories en parallèle
    for (int i = 0; i < 10; i++) {
        char cat_name[20];
        snprintf(cat_name, sizeof(cat_name), "seq_cat_%d", i);
        
        int fd_pub = open(cat_name, O_CREAT, 0644);
        TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
        
        int fd_sub = open(cat_name, O_RDONLY, 0);
        TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
        
        write(fd_pub, "TEST", 4);
        
        char buffer[4];
        ssize_t n = read(fd_sub, buffer, 4);
        TEST_ASSERT_EQUAL(4, n);
        
        close(fd_pub);
        close(fd_sub);
    }
}

void test_TC_V1_SEQ_008(void) {
    // Ajout dynamique de subscribers : nouveaux subscribers reçoivent les messages suivants
    int fd_pub = open("seq_cat8", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub1 = open("seq_cat8", O_RDONLY, 0);
    int fd_sub2 = open("seq_cat8", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub2);
    
    // Phase 1 : 2 subscribers actifs
    write(fd_pub, "PHASE1", 6);
    
    char buf1[6], buf2[6];
    read(fd_sub1, buf1, 6);
    read(fd_sub2, buf2, 6);
    TEST_ASSERT_EQUAL_MEMORY("PHASE1", buf1, 6);
    TEST_ASSERT_EQUAL_MEMORY("PHASE1", buf2, 6);
    
    // Fermeture d'un subscriber et ajout d'un nouveau
    close(fd_sub1);
    
    int fd_sub3 = open("seq_cat8", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub3);
    
    // Phase 2 : sub2 et sub3 actifs (sub1 fermé)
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