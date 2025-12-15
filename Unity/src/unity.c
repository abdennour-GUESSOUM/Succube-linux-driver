#include "unity.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct UNITY_STORAGE_T Unity;

void UnityBegin(const char* filename) {
    Unity.TestFile = filename;
    Unity.CurrentTestName = NULL;
    Unity.CurrentTestLineNumber = 0;
    Unity.NumberOfTests = 0;
    Unity.TestFailures = 0;
    Unity.TestIgnores = 0;
    printf("\n--------------------\n");
    printf("Unity Test Framework\n");
    printf("--------------------\n");
}

int UnityEnd(void) {
    printf("\n--------------------\n");
    printf("%d Tests %d Failures %d Ignored\n", 
           Unity.NumberOfTests, Unity.TestFailures, Unity.TestIgnores);
    
    if (Unity.TestFailures == 0) {
        printf("OK\n");
    } else {
        printf("FAIL\n");
    }
    printf("--------------------\n");
    
    return (Unity.TestFailures == 0) ? 0 : 1;
}

void UnityDefaultTestRun(UnityTestFunction Func, const char* FuncName, const int FuncLineNum) {
    Unity.CurrentTestName = FuncName;
    Unity.CurrentTestLineNumber = FuncLineNum;
    Unity.NumberOfTests++;
    
    printf("\nTEST(%s)", FuncName);
    
    if (setjmp(Unity.AbortFrame) == 0) {
        Func();
        printf(" PASS\n");
    }
}

void UnityFail(const char* message, const int line) {
    Unity.TestFailures++;
    printf(" FAIL\n");
    printf("  %s:%d: %s: %s\n", 
           Unity.TestFile, 
           line,
           Unity.CurrentTestName,
           message);
    longjmp(Unity.AbortFrame, 1);
}

void UnityIgnore(const char* message, const int line) {
    Unity.TestIgnores++;
    printf(" IGNORED\n");
    if (message != NULL) {
        printf("  %s:%d: %s\n", Unity.TestFile, line, message);
    }
    longjmp(Unity.AbortFrame, 1);
}

void UnityAssertEqualNumber(const int expected, const int actual, const char* msg, 
                            const unsigned short lineNumber, const UNITY_DISPLAY_STYLE_T style) {
    (void)style;
    if (expected != actual) {
        char buffer[100];
        snprintf(buffer, sizeof(buffer), 
                "Expected %d Was %d%s%s", 
                expected, actual,
                msg ? ": " : "",
                msg ? msg : "");
        UnityFail(buffer, lineNumber);
    }
}

void UnityAssertEqualString(const char* expected, const char* actual, const char* msg,
                            const unsigned short lineNumber) {
    if (expected == NULL && actual == NULL) {
        return;
    }
    
    if (expected == NULL || actual == NULL) {
        char buffer[100];
        snprintf(buffer, sizeof(buffer), 
                "Expected %s Was %s%s%s",
                expected ? expected : "NULL",
                actual ? actual : "NULL",
                msg ? ": " : "",
                msg ? msg : "");
        UnityFail(buffer, lineNumber);
        return;
    }
    
    if (strcmp(expected, actual) != 0) {
        char buffer[200];
        snprintf(buffer, sizeof(buffer), 
                "Expected '%s' Was '%s'%s%s",
                expected, actual,
                msg ? ": " : "",
                msg ? msg : "");
        UnityFail(buffer, lineNumber);
    }
}
