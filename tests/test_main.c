#include "Unity/src/unity.h"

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
    
    return UNITY_END();
}