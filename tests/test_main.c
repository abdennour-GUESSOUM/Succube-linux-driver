#include "unity/unity.h"
#include <stdio.h>

// tests OPEN V1
void test_TC_V1_OPEN_001(void);
void test_TC_V1_OPEN_002(void);
void test_TC_V1_OPEN_003(void);
void test_TC_V1_OPEN_004(void);
void test_TC_V1_OPEN_005(void);
void test_TC_V1_OPEN_006(void);
void test_TC_V1_OPEN_E001(void);
void test_TC_V1_OPEN_E002(void);
void test_TC_V1_OPEN_E003(void);
void test_TC_V1_OPEN_E004(void);
void test_TC_V1_OPEN_E005(void);
void test_TC_V1_OPEN_E006(void);
void test_TC_V1_OPEN_E007(void);
void test_TC_V1_OPEN_E008(void);
void test_TC_V1_OPEN_E009(void);

// tests WRITE V1
void test_TC_V1_WRITE_001(void);
void test_TC_V1_WRITE_002(void);
void test_TC_V1_WRITE_003(void);
void test_TC_V1_WRITE_004(void);
void test_TC_V1_WRITE_005(void);
void test_TC_V1_WRITE_006(void);
void test_TC_V1_WRITE_E001(void);
void test_TC_V1_WRITE_E002(void);
void test_TC_V1_WRITE_E003(void);
void test_TC_V1_WRITE_E004(void);
void test_TC_V1_WRITE_E005(void);
void test_TC_V1_WRITE_E006(void);
void test_TC_V1_WRITE_E007(void);

// tests READ V1
void test_TC_V1_READ_001(void);
void test_TC_V1_READ_002(void);
void test_TC_V1_READ_003(void);
void test_TC_V1_READ_004(void);
void test_TC_V1_READ_005(void);
void test_TC_V1_READ_006(void);
void test_TC_V1_READ_E001(void);
void test_TC_V1_READ_E002(void);
void test_TC_V1_READ_E003(void);
void test_TC_V1_READ_E004(void);
void test_TC_V1_READ_E005(void);
void test_TC_V1_READ_E006(void);
void test_TC_V1_READ_E007(void);
void test_TC_V1_READ_E008(void);

// tests CLOSE V1
void test_TC_V1_CLOSE_001(void);
void test_TC_V1_CLOSE_002(void);
void test_TC_V1_CLOSE_003(void);
void test_TC_V1_CLOSE_004(void);
void test_TC_V1_CLOSE_E001(void);
void test_TC_V1_CLOSE_E002(void);
void test_TC_V1_CLOSE_E003(void);

// tests SÉQUENCES V1
void test_TC_V1_SEQ_001(void);
void test_TC_V1_SEQ_002(void);
void test_TC_V1_SEQ_003(void);
void test_TC_V1_SEQ_004(void);
//void test_TC_V1_SEQ_005(void);
void test_TC_V1_SEQ_006(void);
void test_TC_V1_SEQ_007(void);
void test_TC_V1_SEQ_008(void);

// tests IOCTL V2 (pas de V1 car commenté)
void test_TC_V2_IOCTL_001(void);
void test_TC_V2_IOCTL_002(void);
void test_TC_V2_IOCTL_003(void);
void test_TC_V2_IOCTL_004(void);
void test_TC_V2_IOCTL_005(void);
void test_TC_V2_IOCTL_E001(void);
void test_TC_V2_IOCTL_E002(void);
void test_TC_V2_IOCTL_E003(void);
void test_TC_V2_IOCTL_E004(void);
void test_TC_V2_IOCTL_E005(void);
void test_TC_V2_IOCTL_E006(void);
void test_TC_V2_IOCTL_E007(void);

// tests OPEN V2
void test_TC_V2_OPEN_001(void);
void test_TC_V2_OPEN_002(void);
void test_TC_V2_OPEN_E001(void);
void test_TC_V2_OPEN_E002(void);

// tests WRITE V2
void test_TC_V2_WRITE_001(void);
void test_TC_V2_WRITE_E001(void);

// tests SÉQUENCES V2
void test_TC_V2_SEQ_001(void);
void test_TC_V2_SEQ_002(void);


// Déclarations tests V3
void test_TC_V3_FIFO_001(void);
void test_TC_V3_FIFO_002(void);
void test_TC_V3_FIFO_003(void);
void test_TC_V3_FIFO_004(void);
void test_TC_V3_FIFO_005(void);
void test_TC_V3_FIFO_006(void);
void test_TC_V3_FIFO_007(void);
void test_TC_V3_FIFO_E001(void);
void test_TC_V3_FIFO_E002(void);
void test_TC_V3_FIFO_E003(void);
void test_TC_V3_FIFO_E004(void);
void test_TC_V3_FIFO_E005(void);
void test_TC_V3_CONC_001(void);
void test_TC_V3_CONC_002(void);
void test_TC_V3_CONC_003(void);
void test_TC_V3_CONC_004(void);
void test_TC_V3_IOCTL_001(void);
void test_TC_V3_IOCTL_002(void);
void test_TC_V3_STRESS_001(void);
void test_TC_V3_STRESS_002(void);
void test_TC_V3_STRESS_003(void);
void test_TC_V3_SEQ_001(void);
void test_TC_V3_SEQ_002(void);
void test_TC_V3_SEQ_003(void);

int main(void) {
    UNITY_BEGIN();
    /*
    printf("\n╔═══════════════════════════════╗\n");
    printf("║  TESTS OPEN() - VERSION 1     ║\n");
    printf("╚═══════════════════════════════╝\n");
    
    printf("\n===== CAS NOMINAUX =====\n");
    RUN_TEST(test_TC_V1_OPEN_001);
    RUN_TEST(test_TC_V1_OPEN_002);
    RUN_TEST(test_TC_V1_OPEN_003);
    RUN_TEST(test_TC_V1_OPEN_004);
    RUN_TEST(test_TC_V1_OPEN_005);
    RUN_TEST(test_TC_V1_OPEN_006);
    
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
    */
    printf("\n╔═══════════════════════════════╗\n");
    printf("║  TESTS WRITE() - VERSION 1    ║\n");
    printf("╚═══════════════════════════════╝\n");
    
    printf("\n===== CAS NOMINAUX =====\n");
    RUN_TEST(test_TC_V1_WRITE_001);
    RUN_TEST(test_TC_V1_WRITE_002);
    RUN_TEST(test_TC_V1_WRITE_003);
    RUN_TEST(test_TC_V1_WRITE_004);
    RUN_TEST(test_TC_V1_WRITE_005);
    RUN_TEST(test_TC_V1_WRITE_006);
    
    printf("\n===== GESTION D'ERREURS =====\n");
    RUN_TEST(test_TC_V1_WRITE_E001);
    RUN_TEST(test_TC_V1_WRITE_E002);
    RUN_TEST(test_TC_V1_WRITE_E003);
    RUN_TEST(test_TC_V1_WRITE_E004);
    RUN_TEST(test_TC_V1_WRITE_E005);
    RUN_TEST(test_TC_V1_WRITE_E006);
    RUN_TEST(test_TC_V1_WRITE_E007);
    
    printf("\n╔═══════════════════════════════╗\n");
    printf("║  TESTS READ() - VERSION 1     ║\n");
    printf("╚═══════════════════════════════╝\n");

    printf("\n===== CAS NOMINAUX =====\n");
    RUN_TEST(test_TC_V1_READ_001);
    RUN_TEST(test_TC_V1_READ_002);
    RUN_TEST(test_TC_V1_READ_003);
    RUN_TEST(test_TC_V1_READ_004);
    RUN_TEST(test_TC_V1_READ_005);
    RUN_TEST(test_TC_V1_READ_006);

    printf("\n===== GESTION D'ERREURS =====\n");
    RUN_TEST(test_TC_V1_READ_E001); 
    RUN_TEST(test_TC_V1_READ_E002);
    RUN_TEST(test_TC_V1_READ_E003);
    RUN_TEST(test_TC_V1_READ_E004);
    RUN_TEST(test_TC_V1_READ_E005);
    RUN_TEST(test_TC_V1_READ_E006);
    RUN_TEST(test_TC_V1_READ_E007);

    printf("\n===== ROBUSTESSE =====\n");
    RUN_TEST(test_TC_V1_READ_E008);
    /*
    printf("\n╔═══════════════════════════════╗\n");
    printf("║  TESTS CLOSE() - VERSION 1    ║\n");
    printf("╚═══════════════════════════════╝\n");

    printf("\n===== CAS NOMINAUX =====\n");
    RUN_TEST(test_TC_V1_CLOSE_001);
    RUN_TEST(test_TC_V1_CLOSE_002);
    RUN_TEST(test_TC_V1_CLOSE_003);
    RUN_TEST(test_TC_V1_CLOSE_004);

    printf("\n===== GESTION D'ERREURS =====\n");
    RUN_TEST(test_TC_V1_CLOSE_E001);
    RUN_TEST(test_TC_V1_CLOSE_E002);
    RUN_TEST(test_TC_V1_CLOSE_E003);
    */
    /*
    printf("\n╔═══════════════════════════════╗\n");
    printf("║  TESTS SÉQUENCES - VERSION 1  ║\n");
    printf("╚═══════════════════════════════╝\n");

    printf("\n===== SÉQUENCES COMPLÈTES =====\n");
    RUN_TEST(test_TC_V1_SEQ_001);
    RUN_TEST(test_TC_V1_SEQ_002);
    RUN_TEST(test_TC_V1_SEQ_003);
    RUN_TEST(test_TC_V1_SEQ_004);
    RUN_TEST(test_TC_V1_SEQ_005);
    RUN_TEST(test_TC_V1_SEQ_006);
    RUN_TEST(test_TC_V1_SEQ_007);
    RUN_TEST(test_TC_V1_SEQ_008);
    */
    
    printf("\n\n");
    /*
    printf("╔═══════════════════════════════╗\n");
    printf("║  TESTS IOCTL() - VERSION 2    ║\n");
    printf("╚═══════════════════════════════╝\n");

    printf("\n===== CAS NOMINAUX =====\n");
    RUN_TEST(test_TC_V2_IOCTL_001);
    RUN_TEST(test_TC_V2_IOCTL_002);
    RUN_TEST(test_TC_V2_IOCTL_003);
    RUN_TEST(test_TC_V2_IOCTL_004);
    RUN_TEST(test_TC_V2_IOCTL_005);

    printf("\n===== GESTION D'ERREURS =====\n");
    RUN_TEST(test_TC_V2_IOCTL_E001);
    RUN_TEST(test_TC_V2_IOCTL_E002);
    RUN_TEST(test_TC_V2_IOCTL_E003);
    RUN_TEST(test_TC_V2_IOCTL_E004);
    RUN_TEST(test_TC_V2_IOCTL_E005);
    RUN_TEST(test_TC_V2_IOCTL_E006);
    RUN_TEST(test_TC_V2_IOCTL_E007);
    
    printf("\n╔═══════════════════════════════╗\n");
    printf("║  TESTS OPEN() - VERSION 2     ║\n");
    printf("╚═══════════════════════════════╝\n");

    printf("\n===== CAS NOMINAUX =====\n");
    RUN_TEST(test_TC_V2_OPEN_001);
    RUN_TEST(test_TC_V2_OPEN_002);

    printf("\n===== GESTION D'ERREURS =====\n");
    RUN_TEST(test_TC_V2_OPEN_E001);
    RUN_TEST(test_TC_V2_OPEN_E002);
    
    printf("\n╔═══════════════════════════════╗\n");
    printf("║  TESTS WRITE() - VERSION 2    ║\n");
    printf("╚═══════════════════════════════╝\n");

    printf("\n===== CAS NOMINAUX =====\n");
    RUN_TEST(test_TC_V2_WRITE_001);

    printf("\n===== GESTION D'ERREURS =====\n");
    RUN_TEST(test_TC_V2_WRITE_E001);
    
    printf("\n╔═══════════════════════════════╗\n");
    printf("║  TESTS SÉQUENCES - VERSION 2  ║\n");
    printf("╚═══════════════════════════════╝\n");

    printf("\n===== SÉQUENCES COMPLÈTES =====\n");
    RUN_TEST(test_TC_V2_SEQ_001);
    RUN_TEST(test_TC_V2_SEQ_002);
    */
    // Tests V3 FIFO
    printf("\n╔═══════════════════════════════╗\n");
    printf("║  TESTS FIFO V3                ║\n");
    printf("╚═══════════════════════════════╝\n");
    printf("===== CAS NOMINAUX =====\n");
    RUN_TEST(test_TC_V3_FIFO_001);
    RUN_TEST(test_TC_V3_FIFO_002);
    RUN_TEST(test_TC_V3_FIFO_003);
    RUN_TEST(test_TC_V3_FIFO_004);
    RUN_TEST(test_TC_V3_FIFO_005);
    RUN_TEST(test_TC_V3_FIFO_006);
    RUN_TEST(test_TC_V3_FIFO_007);
    
    printf("===== GESTION D'ERREURS =====\n");
    RUN_TEST(test_TC_V3_FIFO_E001);
    RUN_TEST(test_TC_V3_FIFO_E002);
    RUN_TEST(test_TC_V3_FIFO_E003);
    RUN_TEST(test_TC_V3_FIFO_E004);
    RUN_TEST(test_TC_V3_FIFO_E005);
    
    // Tests V3 CONCURRENCE
    printf("\n╔═══════════════════════════════╗\n");
    printf("║  TESTS CONCURRENCE V3         ║\n");
    printf("╚═══════════════════════════════╝\n");
    RUN_TEST(test_TC_V3_CONC_001);
    RUN_TEST(test_TC_V3_CONC_002);
    RUN_TEST(test_TC_V3_CONC_003);
    RUN_TEST(test_TC_V3_CONC_004);
    
    // Tests V3 IOCTL
    printf("\n╔═══════════════════════════════╗\n");
    printf("║  TESTS IOCTL V3               ║\n");
    printf("╚═══════════════════════════════╝\n");
    RUN_TEST(test_TC_V3_IOCTL_001);
    RUN_TEST(test_TC_V3_IOCTL_002);
    
    // Tests V3 STRESS
    printf("\n╔═══════════════════════════════╗\n");
    printf("║  TESTS STRESS V3              ║\n");
    printf("╚═══════════════════════════════╝\n");
    RUN_TEST(test_TC_V3_STRESS_001);
    RUN_TEST(test_TC_V3_STRESS_002);
    RUN_TEST(test_TC_V3_STRESS_003);
    
    // Tests V3 SÉQUENCES
    printf("\n╔═══════════════════════════════╗\n");
    printf("║  TESTS SÉQUENCES V3           ║\n");
    printf("╚═══════════════════════════════╝\n");
    RUN_TEST(test_TC_V3_SEQ_001);
    RUN_TEST(test_TC_V3_SEQ_002);
    RUN_TEST(test_TC_V3_SEQ_003);
    
    return UNITY_END();
}