#include "Unity/src/unity.h"
#include "utils.h"
#include "pubsub.h"
#include <errno.h>
#include <string.h>

/* TESTS DE SÉQUENCES */

void test_TC_V1_SEQ_001(void) {
    // Séquence complète publisher-subscriber
    
    // 1. Créer une catégorie
    int fd_pub = open("seq_cat1", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    // 2. Ouvrir un subscriber
    int fd_sub = open("seq_cat1", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    // 3. Écrire un message
    ssize_t n_write = write(fd_pub, "MSG", 3);
    TEST_ASSERT_EQUAL(3, n_write);
    
    // 4. Lire le message - CORRECTION: buffer de taille exacte
    char buffer[3];  // Taille exacte, pas 10
    ssize_t n_read = read(fd_sub, buffer, 3);  // Taille exacte
    TEST_ASSERT_EQUAL(3, n_read);
    TEST_ASSERT_EQUAL_MEMORY("MSG", buffer, 3);
    
    // 5. Fermer subscriber
    int ret1 = close(fd_sub);
    TEST_ASSERT_EQUAL(0, ret1);
    
    // 6. Fermer publisher
    int ret2 = close(fd_pub);
    TEST_ASSERT_EQUAL(0, ret2);
}

void test_TC_V1_SEQ_002(void) {
    // Cycle complet avec limite subscribers
    
    // 1. Créer catégorie
    int fd_pub = open("seq_cat2", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    // 2. Ouvrir 4 subscribers (limite)
    int fd_sub1 = open("seq_cat2", O_RDONLY, 0);
    int fd_sub2 = open("seq_cat2", O_RDONLY, 0);
    int fd_sub3 = open("seq_cat2", O_RDONLY, 0);
    int fd_sub4 = open("seq_cat2", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub2);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub3);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub4);
    
    // 3. Tenter 5ème subscriber → échec
    int fd_sub5 = open("seq_cat2", O_RDONLY, 0);
    TEST_ASSERT_EQUAL(-1, fd_sub5);
    TEST_ASSERT_EQUAL(EUSERS, errno);  // CORRECTION: ENOSPC -> EUSERS
    
    // 4. Fermer un subscriber
    int ret = close(fd_sub1);
    TEST_ASSERT_EQUAL(0, ret);
    
    // 5. Ouvrir nouveau subscriber (maintenant possible)
    fd_sub5 = open("seq_cat2", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub5);
    
    // 6. Écrire un message
    ssize_t n_write = write(fd_pub, "DATA", 4);
    TEST_ASSERT_EQUAL(4, n_write);
    
    // 7. Tous les 4 subscribers actifs lisent - CORRECTION: buffers de taille exacte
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
    
    // Nettoyage
    close(fd_pub);
    close(fd_sub2);
    close(fd_sub3);
    close(fd_sub4);
    close(fd_sub5);
}

void test_TC_V1_SEQ_003(void) {
    // Réouverture après fermeture complète
    
    // 1. Créer catégorie avec messages échangés
    int fd_pub1 = open("seq_cat3", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub1);
    
    int fd_sub1 = open("seq_cat3", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    
    write(fd_pub1, "FIRST", 5);
    char buf1[5];  // CORRECTION: taille exacte
    read(fd_sub1, buf1, 5);
    
    // 2. Fermer tous les fd
    close(fd_pub1);
    close(fd_sub1);
    
    // 3. Rouvrir publisher
    int fd_pub2 = open("seq_cat3", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub2);
    
    // 4. Rouvrir subscriber
    int fd_sub2 = open("seq_cat3", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub2);
    
    // 5. Échanger nouveaux messages
    ssize_t n_write = write(fd_pub2, "SECOND", 6);
    TEST_ASSERT_EQUAL(6, n_write);
    
    char buf2[6];  // CORRECTION: taille exacte
    ssize_t n_read = read(fd_sub2, buf2, 6);
    TEST_ASSERT_EQUAL(6, n_read);
    TEST_ASSERT_EQUAL_MEMORY("SECOND", buf2, 6);
    
    // Nettoyage
    close(fd_pub2);
    close(fd_sub2);
}

void test_TC_V1_SEQ_004(void) {
    // Processus multi-catégories (publisher et subscriber)
    
    // Créer deux catégories
    int fd_pub_A = open("seq_cat_A", O_CREAT, 0644);
    int fd_pub_B = open("seq_cat_B", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub_A);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub_B);
    close(fd_pub_A);
    close(fd_pub_B);
    
    // Le même processus est publisher sur cat_A et subscriber sur cat_B
    
    // 1. Ouvrir cat_A en écriture
    int fd_pub = open("seq_cat_A", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    // 2. Ouvrir cat_B en lecture
    int fd_sub = open("seq_cat_B", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    // 3. Écrire sur cat_A
    ssize_t n_write = write(fd_pub, "DATA_A", 6);
    TEST_ASSERT_EQUAL(6, n_write);
    
    // 4. Un autre processus écrit sur cat_B (simulé)
    int fd_pub_B2 = open("seq_cat_B", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub_B2);
    write(fd_pub_B2, "DATA_B", 6);
    
    // 5. Lire depuis cat_B - CORRECTION: taille exacte
    char buffer[6];
    ssize_t n_read = read(fd_sub, buffer, 6);
    TEST_ASSERT_EQUAL(6, n_read);
    TEST_ASSERT_EQUAL_MEMORY("DATA_B", buffer, 6);
    
    // Vérifier que le processus peut gérer les deux rôles simultanément
    TEST_ASSERT_TRUE(fd_pub >= 0 && fd_sub >= 0);
    TEST_ASSERT_NOT_EQUAL(fd_pub, fd_sub);
    
    // Nettoyage
    close(fd_pub);
    close(fd_sub);
    close(fd_pub_B2);
}

void test_TC_V1_SEQ_005(void) {
    // Test de séquence avec écrasement de messages (sampling)
    
    int fd_pub = open("seq_cat5", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub = open("seq_cat5", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    // Écrire plusieurs messages successifs
    write(fd_pub, "MSG1", 4);
    write(fd_pub, "MSG2", 4);
    write(fd_pub, "MSG3", 4);
    write(fd_pub, "MSG4", 4);
    write(fd_pub, "MSG5", 4);
    
    // Le subscriber ne devrait lire que le dernier (MSG5) - CORRECTION: taille exacte
    char buffer[4];
    ssize_t n_read = read(fd_sub, buffer, 4);
    TEST_ASSERT_EQUAL(4, n_read);
    TEST_ASSERT_EQUAL_MEMORY("MSG5", buffer, 4);
    
    close(fd_pub);
    close(fd_sub);
}

void test_TC_V1_SEQ_006(void) {
    // Test de séquence avec fermeture et réouverture de publisher
    
    // 1. Créer catégorie et écrire message
    int fd_pub1 = open("seq_cat6", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub1);
    
    write(fd_pub1, "BEFORE", 6);
    
    // 2. Ouvrir subscriber et lire - CORRECTION: taille exacte
    int fd_sub = open("seq_cat6", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    char buf1[6];
    ssize_t n1 = read(fd_sub, buf1, 6);
    TEST_ASSERT_EQUAL(6, n1);
    TEST_ASSERT_EQUAL_MEMORY("BEFORE", buf1, 6);
    
    // 3. Fermer publisher
    close(fd_pub1);
    
    // 4. Rouvrir nouveau publisher
    int fd_pub2 = open("seq_cat6", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub2);
    
    // 5. Écrire nouveau message
    write(fd_pub2, "AFTER", 5);
    
    // 6. Le subscriber peut lire le nouveau message - CORRECTION: taille exacte
    char buf2[5];
    ssize_t n2 = read(fd_sub, buf2, 5);
    TEST_ASSERT_EQUAL(5, n2);
    TEST_ASSERT_EQUAL_MEMORY("AFTER", buf2, 5);
    
    close(fd_pub2);
    close(fd_sub);
}

void test_TC_V1_SEQ_007(void) {
    // Test enchaînement open/close rapide
    
    for (int i = 0; i < 10; i++) {
        char cat_name[20];
        snprintf(cat_name, sizeof(cat_name), "seq_cat_%d", i);
        
        int fd_pub = open(cat_name, O_CREAT, 0644);
        TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
        
        int fd_sub = open(cat_name, O_RDONLY, 0);
        TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
        
        write(fd_pub, "TEST", 4);
        
        // CORRECTION: taille exacte
        char buffer[4];
        ssize_t n = read(fd_sub, buffer, 4);
        TEST_ASSERT_EQUAL(4, n);
        
        close(fd_pub);
        close(fd_sub);
    }
}

void test_TC_V1_SEQ_008(void) {
    // Test avec subscribers qui se connectent/déconnectent pendant la vie du publisher
    
    int fd_pub = open("seq_cat8", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    // Phase 1: 2 subscribers
    int fd_sub1 = open("seq_cat8", O_RDONLY, 0);
    int fd_sub2 = open("seq_cat8", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub2);
    
    write(fd_pub, "PHASE1", 6);
    
    // CORRECTION: tailles exactes
    char buf1[6], buf2[6];
    read(fd_sub1, buf1, 6);
    read(fd_sub2, buf2, 6);
    TEST_ASSERT_EQUAL_MEMORY("PHASE1", buf1, 6);
    TEST_ASSERT_EQUAL_MEMORY("PHASE1", buf2, 6);
    
    // Phase 2: sub1 se déconnecte, sub3 arrive
    close(fd_sub1);
    
    int fd_sub3 = open("seq_cat8", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub3);
    
    write(fd_pub, "PHASE2", 6);
    
    // CORRECTION: tailles exactes
    char buf2_2[6], buf3[6];
    read(fd_sub2, buf2_2, 6);
    read(fd_sub3, buf3, 6);
    TEST_ASSERT_EQUAL_MEMORY("PHASE2", buf2_2, 6);
    TEST_ASSERT_EQUAL_MEMORY("PHASE2", buf3, 6);
    
    // Nettoyage
    close(fd_pub);
    close(fd_sub2);
    close(fd_sub3);
}