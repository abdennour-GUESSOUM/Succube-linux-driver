#include "pubsub.h"
#include <stdio.h>
#include <fcntl.h>   


int main() {
    int fd_pub = open("sport", O_CREAT, 0644);
    write(fd_pub, "Football", 8);

    int fd_sub = open("sport", O_RDONLY, 0);
    char buffer[20];

    int n = read(fd_sub, buffer, 8);
    printf("Lu : %s (%d octets)\n", buffer, n);

    close(fd_pub);
    close(fd_sub);
}
