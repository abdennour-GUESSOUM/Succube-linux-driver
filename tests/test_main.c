#include "Unity/src/unity.h"

// Déclarations des tests OPEN
void test_TC_V1_OPEN_001(void);
void test_TC_V1_OPEN_002(void);
void test_TC_V1_OPEN_003(void);
void test_TC_V1_OPEN_004(void);
void test_TC_V1_OPEN_005(void);
void test_TC_V1_OPEN_E001(void);
void test_TC_V1_OPEN_E002(void);
void test_TC_V1_OPEN_E003(void);
void test_TC_V1_OPEN_E004(void);
void test_TC_V1_OPEN_E005(void);
void test_TC_V1_OPEN_E006(void);
void test_TC_V1_OPEN_E007(void);
void test_TC_V1_OPEN_E008(void);
void test_TC_V1_OPEN_E009(void);
void test_TC_V1_OPEN_E010(void);

// Déclarations des tests WRITE
void test_TC_V1_WRITE_001(void);
void test_TC_V1_WRITE_002(void);
void test_TC_V1_WRITE_003(void);
void test_TC_V1_WRITE_004(void);
void test_TC_V1_WRITE_005(void);
void test_TC_V1_WRITE_E001(void);
void test_TC_V1_WRITE_E002(void);
void test_TC_V1_WRITE_E003(void);
void test_TC_V1_WRITE_E004(void);
void test_TC_V1_WRITE_E005(void);
void test_TC_V1_WRITE_E006(void);
void test_TC_V1_WRITE_E007(void);

int main(void) {
    UNITY_BEGIN();
    
    printf("\n╔═══════════════════════════════════════════╗\n");
    printf("║  TESTS OPEN() - VERSION 1                 ║\n");
    printf("║  Basé sur Plan_de_Test_Complet.xlsx       ║\n");
    printf("╚═══════════════════════════════════════════╝\n");
    
    printf("\n===== CAS NOMINAUX =====\n");
    RUN_TEST(test_TC_V1_OPEN_001);
    RUN_TEST(test_TC_V1_OPEN_002);
    RUN_TEST(test_TC_V1_OPEN_003);
    RUN_TEST(test_TC_V1_OPEN_004);
    RUN_TEST(test_TC_V1_OPEN_005);
    
    printf("\n===== GESTION D'ERREURS =====\n");
    RUN_TEST(test_TC_V1_OPEN_E001);
    RUN_TEST(test_TC_V1_OPEN_E002);
    RUN_TEST(test_TC_V1_OPEN_E003);
    RUN_TEST(test_TC_V1_OPEN_E004);
    RUN_TEST(test_TC_V1_OPEN_E005);
    RUN_TEST(test_TC_V1_OPEN_E006);
    RUN_TEST(test_TC_V1_OPEN_E007);
    
    printf("\n===== ROBUSTESSE =====\n");
    RUN_TEST(test_TC_V1_OPEN_E008);
    RUN_TEST(test_TC_V1_OPEN_E009);
    
    printf("\n===== CAS LIMITES =====\n");
    RUN_TEST(test_TC_V1_OPEN_E010);
    
    printf("\n\n╔═══════════════════════════════════════════╗\n");
    printf("║  TESTS WRITE() - VERSION 1                ║\n");
    printf("║  Basé sur Plan_de_Test_Complet.xlsx       ║\n");
    printf("╚═══════════════════════════════════════════╝\n");
    
    printf("\n===== CAS NOMINAUX =====\n");
    RUN_TEST(test_TC_V1_WRITE_001);
    RUN_TEST(test_TC_V1_WRITE_002);
    RUN_TEST(test_TC_V1_WRITE_003);
    RUN_TEST(test_TC_V1_WRITE_004);
    RUN_TEST(test_TC_V1_WRITE_005);
    
    printf("\n===== GESTION D'ERREURS =====\n");
    RUN_TEST(test_TC_V1_WRITE_E001);
    RUN_TEST(test_TC_V1_WRITE_E002);
    RUN_TEST(test_TC_V1_WRITE_E003);
    RUN_TEST(test_TC_V1_WRITE_E004);
    RUN_TEST(test_TC_V1_WRITE_E005);
    RUN_TEST(test_TC_V1_WRITE_E006);
    
    printf("\n===== ROBUSTESSE =====\n");
    RUN_TEST(test_TC_V1_WRITE_E007);
    
    return UNITY_END();
}