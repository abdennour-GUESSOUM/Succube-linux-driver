#ifndef UNITY_FRAMEWORK_H
#define UNITY_FRAMEWORK_H

#include <setjmp.h>
#include <stdio.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*UnityTestFunction)(void);

struct UNITY_STORAGE_T {
    const char* TestFile;
    const char* CurrentTestName;
    unsigned int CurrentTestLineNumber;
    int NumberOfTests;
    int TestFailures;
    int TestIgnores;
    jmp_buf AbortFrame;
};

extern struct UNITY_STORAGE_T Unity;

#define UNITY_BEGIN() UnityBegin(__FILE__)
#define UNITY_END() UnityEnd()
#define RUN_TEST(func) UnityDefaultTestRun(func, #func, __LINE__)

#define TEST_ASSERT(condition) \
    if (!(condition)) { \
        UnityFail("Expression Evaluated To FALSE", __LINE__); \
    }

#define TEST_ASSERT_TRUE(condition) TEST_ASSERT(condition)
#define TEST_ASSERT_FALSE(condition) TEST_ASSERT(!(condition))

#define TEST_ASSERT_EQUAL(expected, actual) \
    UnityAssertEqualNumber((expected), (actual), NULL, __LINE__, UNITY_DISPLAY_STYLE_INT)

#define TEST_ASSERT_EQUAL_INT(expected, actual) \
    UnityAssertEqualNumber((expected), (actual), NULL, __LINE__, UNITY_DISPLAY_STYLE_INT)

#define TEST_ASSERT_NOT_EQUAL(expected, actual) \
    if ((expected) == (actual)) { \
        UnityFail("Values Should Not Be Equal", __LINE__); \
    }

#define TEST_ASSERT_GREATER_OR_EQUAL(threshold, actual) \
    if ((actual) < (threshold)) { \
        UnityFail("Value Not Greater Or Equal", __LINE__); \
    }

#define TEST_ASSERT_LESS_THAN(threshold, actual) \
    if ((actual) >= (threshold)) { \
        UnityFail("Value Not Less Than", __LINE__); \
    }

#define TEST_ASSERT_NULL(pointer) \
    if ((pointer) != NULL) { \
        UnityFail("Expected NULL", __LINE__); \
    }

#define TEST_ASSERT_NOT_NULL(pointer) \
    if ((pointer) == NULL) { \
        UnityFail("Expected Non-NULL", __LINE__); \
    }

#define TEST_ASSERT_EQUAL_STRING(expected, actual) \
    UnityAssertEqualString((expected), (actual), NULL, __LINE__)

#define TEST_ASSERT_EQUAL_MEMORY(expected, actual, len) \
    if (memcmp((expected), (actual), (len)) != 0) { \
        UnityFail("Memory Not Equal", __LINE__); \
    }

#define TEST_FAIL_MESSAGE(message) UnityFail((message), __LINE__)
#define TEST_FAIL() UnityFail("Explicit Fail", __LINE__)
#define TEST_IGNORE_MESSAGE(message) UnityIgnore((message), __LINE__)
#define TEST_IGNORE() UnityIgnore(NULL, __LINE__)

typedef enum {
    UNITY_DISPLAY_STYLE_INT,
    UNITY_DISPLAY_STYLE_UINT,
    UNITY_DISPLAY_STYLE_HEX8,
    UNITY_DISPLAY_STYLE_HEX16,
    UNITY_DISPLAY_STYLE_HEX32
} UNITY_DISPLAY_STYLE_T;

void UnityBegin(const char* filename);
int UnityEnd(void);
void UnityDefaultTestRun(UnityTestFunction Func, const char* FuncName, const int FuncLineNum);
void UnityFail(const char* message, const int line);
void UnityIgnore(const char* message, const int line);
void UnityAssertEqualNumber(const int expected, const int actual, const char* msg, 
                            const unsigned short lineNumber, const UNITY_DISPLAY_STYLE_T style);
void UnityAssertEqualString(const char* expected, const char* actual, const char* msg,
                            const unsigned short lineNumber);

#ifdef __cplusplus
}
#endif

#endif
