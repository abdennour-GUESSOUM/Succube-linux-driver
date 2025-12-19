#include "unity/unity.h"
#include "utils.h"
#include "pubsub.h"
#include <errno.h>
#include <string.h>

/* CAS NOMINAUX */

// Création d'une nouvelle catégorie
void test_TC_V1_OPEN_001(void) {
    int fd = open("test_cat1", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    close(fd);
}

// Ouverture subscriber après création catégorie
void test_TC_V1_OPEN_002(void) {
    int fd_pub = open("test_cat2", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub = open("test_cat2", O_RDONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub);
    
    close(fd_pub);
    close(fd_sub);
}

// Ouverture publisher après création catégorie
void test_TC_V1_OPEN_003(void) {
    int fd_create = open("test_cat3", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_create);
    close(fd_create);
    
    int fd_pub = open("test_cat3", O_WRONLY, 0);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    close(fd_pub);
}

// Test: UN SEUL processus peut ouvrir plusieurs FDs simultanément
void test_TC_V1_OPEN_004(void) {
    int fd_pub = open("test_cat4", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);

    int fd_sub1 = open("test_cat4", O_RDONLY, 0);
    int fd_sub2 = open("test_cat4", O_RDONLY, 0);
    int fd_sub3 = open("test_cat4", O_RDONLY, 0);
    int fd_sub4 = open("test_cat4", O_RDONLY, 0);
    
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub2);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub3);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub4);
    
    close(fd_pub);
    close(fd_sub1);
    close(fd_sub2);
    close(fd_sub3);
    close(fd_sub4);
}

// Création de plusieurs catégories distinctes et lecture depuis plusieurs catégories
void test_TC_V1_OPEN_005(void) {
    int fd1 = open("cat_A", O_CREAT, 0644);
    int fd2 = open("cat_B", O_CREAT, 0644);
    
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd1);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd2);
   

    int fd3 = open("cat_A", O_RDONLY, 0644);
    int fd4 = open("cat_B", O_RDONLY, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd3);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd4);

    close(fd1);
    close(fd2);
    close(fd3);
    close(fd4);
}


/* GESTION D'ERREURS */

// Tentative de recréation d'une catégorie existante
void test_TC_V1_OPEN_E001(void) {
    int fd1 = open("test_dup", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd1);
    
    int fd2 = open("test_dup", O_CREAT, 0644);
    TEST_ASSERT_EQUAL(-1, fd2);
    TEST_ASSERT_EQUAL(EEXIST, errno);
    
    close(fd1);
}

// Ouverture subscriber sur catégorie inexistante
void test_TC_V1_OPEN_E002(void) {
    int fd = open("inexistante_read", O_RDONLY, 0);
    TEST_ASSERT_EQUAL(-1, fd);
    TEST_ASSERT_EQUAL(ENOENT, errno);
}

// Ouverture publisher sur catégorie inexistante
void test_TC_V1_OPEN_E003(void) {
    int fd = open("inexistante_write", O_WRONLY, 0);
    TEST_ASSERT_EQUAL(-1, fd);
    TEST_ASSERT_EQUAL(ENOENT, errno);
}

// Tentative d'ouverture avec flag O_RDWR (non supporté)
void test_TC_V1_OPEN_E004(void) {
    int fd_create = open("test_rdwr", O_CREAT, 0644);
    close(fd_create);
    
    int fd = open("test_rdwr", O_RDWR, 0);
    TEST_ASSERT_EQUAL(-1, fd);
    TEST_ASSERT_EQUAL(EINVAL, errno);
}

// Tentative d'ouverture avec flag non supporté (O_APPEND)
void test_TC_V1_OPEN_E005(void) {
    int fd_create = open("test_append", O_CREAT, 0644);
    close(fd_create);
    
    int fd = open("test_append", 02000, 0);
    TEST_ASSERT_EQUAL(-1, fd);
    TEST_ASSERT_EQUAL(EINVAL, errno);
}

// Test des combinaisons invalide
void test_TC_V1_OPEN_E006(void) {
    int fd;

    // Test 1: O_CREAT | O_RDONLY - invalide
    fd = open("test_creat_rdonly", O_CREAT | O_RDONLY, 0644);
    TEST_ASSERT_EQUAL(-1, fd);
    TEST_ASSERT_EQUAL(EINVAL, errno);

    // Test 2: O_CREAT | O_WRONLY - invalide
    fd = open("test_creat_wronly", O_CREAT | O_WRONLY, 0644);
    TEST_ASSERT_EQUAL(-1, fd);
    TEST_ASSERT_EQUAL(EINVAL, errno);

    // Test 3: O_RDONLY | O_WRONLY - invalide
    fd = open("test_rdonly_wronly", O_RDONLY | O_WRONLY, 0);
    TEST_ASSERT_EQUAL(-1, fd);
    TEST_ASSERT_EQUAL(EINVAL, errno);

    // Test 4: O_CREAT | O_RDONLY | O_WRONLY - invalide (3 flags)
    fd = open("test_3flags", O_CREAT | O_RDONLY | O_WRONLY, 0644);
    TEST_ASSERT_EQUAL(-1, fd);
    TEST_ASSERT_EQUAL(EINVAL, errno);

}

// Dépassement de la limite de subscribers (MAX_SUBSCRIBERS = 4)
void test_TC_V1_OPEN_E007(void) {
    int fd_pub = open("test_limit", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub);
    
    int fd_sub1 = open("test_limit", O_RDONLY, 0);
    int fd_sub2 = open("test_limit", O_RDONLY, 0);
    int fd_sub3 = open("test_limit", O_RDONLY, 0);
    int fd_sub4 = open("test_limit", O_RDONLY, 0);
    
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_sub1);
    
    // Le 5ème subscriber doit échouer
    int fd_sub5 = open("test_limit", O_RDONLY, 0);
    TEST_ASSERT_EQUAL(-1, fd_sub5);
    TEST_ASSERT_EQUAL(EUSERS, errno);
    
    close(fd_pub);
    close(fd_sub1);
    close(fd_sub2);
    close(fd_sub3);
    close(fd_sub4);
}

/* ROBUSTESSE */

// Nom de catégorie NULL
void test_TC_V1_OPEN_E008(void) {
    int fd = open(NULL, O_CREAT, 0644);
    TEST_ASSERT_EQUAL(-1, fd);
    TEST_ASSERT_EQUAL(EINVAL, errno);
}

// Nom de catégorie trop long (> 64 caractères)
void test_TC_V1_OPEN_E009(void) {
    char long_name[66];
    memset(long_name, 'A', 65);
    long_name[65] = '\0';
    
    int fd = open(long_name, O_CREAT, 0644);
    TEST_ASSERT_EQUAL(-1, fd);
    TEST_ASSERT_EQUAL(ENAMETOOLONG, errno);
}

// Test unicité du publisher par catégorie
void test_TC_V1_OPEN_E010(void) {
    int fd_pub1 = open("unique_pub", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd_pub1);
    
    // Tenter d'ouvrir un second publisher sur la même catégorie
    int fd_pub2 = open("unique_pub", O_WRONLY, 0);
    TEST_ASSERT_EQUAL(-1, fd_pub2);
    TEST_ASSERT_EQUAL(EBUSY, errno);
    
    close(fd_pub1);
}

/* CAS LIMITES - SUPPRIMÉ */
// TC-V1-OPEN-E010 est redondant avec les tests de close
// et sera testé dans test_TC_V1_CLOSE_003