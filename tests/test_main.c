#include "Unity/src/unity.h"

// Déclarations des tests OPEN
void test_TC_V1_OPEN_001(void);
void test_TC_V1_OPEN_002(void);
void test_TC_V1_OPEN_003(void);
void test_TC_V1_OPEN_004(void);
void test_TC_V1_OPEN_005(void);
void test_TC_V1_OPEN_006(void);  // AJOUT: Test unicité publisher
void test_TC_V1_OPEN_E001(void);
void test_TC_V1_OPEN_E002(void);
void test_TC_V1_OPEN_E003(void);
void test_TC_V1_OPEN_E004(void);
void test_TC_V1_OPEN_E005(void);
void test_TC_V1_OPEN_E006(void);
void test_TC_V1_OPEN_E007(void);
void test_TC_V1_OPEN_E008(void);
void test_TC_V1_OPEN_E009(void);
// SUPPRESSION: test_TC_V1_OPEN_E010 (redondant avec CLOSE_003)

// Déclarations des tests WRITE
void test_TC_V1_WRITE_001(void);
void test_TC_V1_WRITE_002(void);
void test_TC_V1_WRITE_003(void);
void test_TC_V1_WRITE_004(void);
void test_TC_V1_WRITE_005(void);  // MODIFIÉ: Test p_size ≠ strlen
void test_TC_V1_WRITE_006(void);  // AJOUT: Test écrasement puis lecture
void test_TC_V1_WRITE_E001(void); // MODIFIÉ: Fusionné avec E002
void test_TC_V1_WRITE_E002(void); // MODIFIÉ: Maintenant FD fermé
void test_TC_V1_WRITE_E003(void); // MODIFIÉ: Maintenant FD négatif
void test_TC_V1_WRITE_E004(void); // MODIFIÉ: Maintenant FD en lecture
void test_TC_V1_WRITE_E005(void); // MODIFIÉ: Maintenant Message NULL
void test_TC_V1_WRITE_E006(void); // AJOUT: Tests robustesse p_size invalides
void test_TC_V1_WRITE_E007(void);

// Déclarations des tests READ
void test_TC_V1_READ_001(void);
void test_TC_V1_READ_002(void);  // MODIFIÉ: Buffer plus grand (acceptable)
void test_TC_V1_READ_003(void);
void test_TC_V1_READ_004(void);
void test_TC_V1_READ_005(void);
void test_TC_V1_READ_006(void);
void test_TC_V1_READ_E001(void); // MODIFIÉ: Fusionné avec E002
void test_TC_V1_READ_E002(void); // MODIFIÉ: Maintenant buffer trop petit
void test_TC_V1_READ_E003(void);
void test_TC_V1_READ_E004(void);
void test_TC_V1_READ_E005(void);
void test_TC_V1_READ_E006(void); // MODIFIÉ: Documentation ENOMSG ajoutée
void test_TC_V1_READ_E007(void); // MODIFIÉ: Documentation EAGAIN ajoutée
void test_TC_V1_READ_E008(void);

// Déclarations des tests CLOSE
void test_TC_V1_CLOSE_001(void); // MODIFIÉ: Test libération publisher étendu
void test_TC_V1_CLOSE_002(void);
void test_TC_V1_CLOSE_003(void);
void test_TC_V1_CLOSE_004(void);
void test_TC_V1_CLOSE_E001(void);
void test_TC_V1_CLOSE_E002(void);
void test_TC_V1_CLOSE_E003(void);

// Déclarations des tests IOCTL
void test_TC_V1_IOCTL_001(void);

// Déclarations des tests SÉQUENCES
void test_TC_V1_SEQ_001(void);
void test_TC_V1_SEQ_002(void);
void test_TC_V1_SEQ_003(void);
void test_TC_V1_SEQ_004(void);
void test_TC_V1_SEQ_005(void);
void test_TC_V1_SEQ_006(void);
void test_TC_V1_SEQ_007(void);
void test_TC_V1_SEQ_008(void);


int main(void) {
    UNITY_BEGIN();
    
    printf("\n╔═══════════════════════════════════════════╗\n");
    printf("║  TESTS OPEN() - VERSION 1 CORRIGÉE       ║\n");
    printf("║  Basé sur Plan_de_Test_Complet.xlsx       ║\n");
    printf("╚═══════════════════════════════════════════╝\n");
    
    printf("\n===== CAS NOMINAUX =====\n");
    RUN_TEST(test_TC_V1_OPEN_001);
    RUN_TEST(test_TC_V1_OPEN_002);
    RUN_TEST(test_TC_V1_OPEN_003);
    RUN_TEST(test_TC_V1_OPEN_004);
    RUN_TEST(test_TC_V1_OPEN_005);
    RUN_TEST(test_TC_V1_OPEN_006);  // AJOUT: Test unicité publisher
    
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
    
    // SUPPRESSION: test_TC_V1_OPEN_E010 car redondant avec test_TC_V1_CLOSE_003
    
    printf("\n\n╔═══════════════════════════════════════════╗\n");
    printf("║  TESTS WRITE() - VERSION 1 CORRIGÉE      ║\n");
    printf("║  Basé sur Plan_de_Test_Complet.xlsx       ║\n");
    printf("╚═══════════════════════════════════════════╝\n");
    
    printf("\n===== CAS NOMINAUX =====\n");
    RUN_TEST(test_TC_V1_WRITE_001);
    RUN_TEST(test_TC_V1_WRITE_002);
    RUN_TEST(test_TC_V1_WRITE_003);
    RUN_TEST(test_TC_V1_WRITE_004);
    RUN_TEST(test_TC_V1_WRITE_005);  // MODIFIÉ: Test p_size ≠ strlen
    RUN_TEST(test_TC_V1_WRITE_006);  // AJOUT: Test écrasement puis lecture
    
    printf("\n===== GESTION D'ERREURS =====\n");
    RUN_TEST(test_TC_V1_WRITE_E001);  // MODIFIÉ: Fusionné avec ancien E002
    RUN_TEST(test_TC_V1_WRITE_E002);  // MODIFIÉ: Maintenant FD fermé
    RUN_TEST(test_TC_V1_WRITE_E003);  // MODIFIÉ: Maintenant FD négatif
    RUN_TEST(test_TC_V1_WRITE_E004);  // MODIFIÉ: Maintenant FD en lecture
    RUN_TEST(test_TC_V1_WRITE_E005);  // MODIFIÉ: Maintenant Message NULL
    RUN_TEST(test_TC_V1_WRITE_E006);  
    RUN_TEST(test_TC_V1_WRITE_E007);// AJOUT: Tests robustesse p_size invalides
    
    printf("\n\n╔═══════════════════════════════════════════╗\n");
    printf("║  TESTS READ() - VERSION 1 CORRIGÉE       ║\n");
    printf("║  Basé sur Plan_de_Test_Complet.xlsx       ║\n");
    printf("╚═══════════════════════════════════════════╝\n");

    printf("\n===== CAS NOMINAUX =====\n");
    RUN_TEST(test_TC_V1_READ_001);
    RUN_TEST(test_TC_V1_READ_002);  // MODIFIÉ: Buffer plus grand (acceptable)
    RUN_TEST(test_TC_V1_READ_003);
    RUN_TEST(test_TC_V1_READ_004);
    RUN_TEST(test_TC_V1_READ_005);
    RUN_TEST(test_TC_V1_READ_006);

    printf("\n===== GESTION D'ERREURS =====\n");
    RUN_TEST(test_TC_V1_READ_E001);  // MODIFIÉ: Fusionné avec ancien E002
    RUN_TEST(test_TC_V1_READ_E002);  // MODIFIÉ: Maintenant buffer trop petit
    RUN_TEST(test_TC_V1_READ_E003);
    RUN_TEST(test_TC_V1_READ_E004);
    RUN_TEST(test_TC_V1_READ_E005);
    RUN_TEST(test_TC_V1_READ_E006);  // MODIFIÉ: Documentation ENOMSG
    RUN_TEST(test_TC_V1_READ_E007);  // MODIFIÉ: Documentation EAGAIN

    printf("\n===== ROBUSTESSE =====\n");
    RUN_TEST(test_TC_V1_READ_E008);

    printf("\n\n╔═══════════════════════════════════════════╗\n");
    printf("║  TESTS CLOSE() - VERSION 1 CORRIGÉE      ║\n");
    printf("║  Basé sur Plan_de_Test_Complet.xlsx       ║\n");
    printf("╚═══════════════════════════════════════════╝\n");

    printf("\n===== CAS NOMINAUX =====\n");
    RUN_TEST(test_TC_V1_CLOSE_001);  // MODIFIÉ: Test libération publisher
    RUN_TEST(test_TC_V1_CLOSE_002);
    RUN_TEST(test_TC_V1_CLOSE_003);
    RUN_TEST(test_TC_V1_CLOSE_004);

    printf("\n===== GESTION D'ERREURS =====\n");
    RUN_TEST(test_TC_V1_CLOSE_E001);
    RUN_TEST(test_TC_V1_CLOSE_E002);
    RUN_TEST(test_TC_V1_CLOSE_E003);

    printf("\n\n╔═══════════════════════════════════════════╗\n");
    printf("║  TESTS IOCTL() - VERSION 1                ║\n");
    printf("║  Basé sur Plan_de_Test_Complet.xlsx       ║\n");
    printf("╚═══════════════════════════════════════════╝\n");

    printf("\n===== CAS NOMINAL (Non supporté en V1) =====\n");
    RUN_TEST(test_TC_V1_IOCTL_001);

    printf("\n\n╔═══════════════════════════════════════════╗\n");
    printf("║  TESTS SÉQUENCES - VERSION 1              ║\n");
    printf("║  Basé sur Plan_de_Test_Complet.xlsx       ║\n");
    printf("╚═══════════════════════════════════════════╝\n");

    printf("\n===== SÉQUENCES COMPLÈTES =====\n");
    RUN_TEST(test_TC_V1_SEQ_001);
    RUN_TEST(test_TC_V1_SEQ_002);
    RUN_TEST(test_TC_V1_SEQ_003);
    RUN_TEST(test_TC_V1_SEQ_004);
    RUN_TEST(test_TC_V1_SEQ_005);
    RUN_TEST(test_TC_V1_SEQ_006);
    RUN_TEST(test_TC_V1_SEQ_007);
    RUN_TEST(test_TC_V1_SEQ_008);

    return UNITY_END();
}