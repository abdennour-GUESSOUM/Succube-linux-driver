#include <stdio.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>

int main(void)
{
    int fd;

    printf("Opening /dev/succube0 with O_CREAT | O_WRONLY...\n");

    fd = open("/dev/succube0", O_WRONLY, 0666);
    if (fd < 0) {
        printf("open failed: %s\n", strerror(errno));
        return 1;
    }

    printf("open succeeded (fd=%d)\n", fd);
    return 0;
}
