#include "Unity/src/unity.h"
#include "utils.h"
#include "pubsub.h"
#include <errno.h>

/* CAS NOMINAL - ioctl non supporté en V1 */

void test_TC_V1_IOCTL_001(void) {
    // Tout appel ioctl retourne -1 en V1
    int fd = open("ioctl_cat1", O_CREAT, 0644);
    TEST_ASSERT_GREATER_OR_EQUAL(0, fd);
    
    int ret = ioctl(fd, 1, 2048);
    TEST_ASSERT_EQUAL(-1, ret);
    TEST_ASSERT_EQUAL(ENOSYS, errno);
    
    close(fd);
}