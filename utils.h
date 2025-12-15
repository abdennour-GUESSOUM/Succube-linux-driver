#ifndef UTILS_H
#define UTILS_H

#include <errno.h>
#include <string.h>
#include <sys/types.h>

#define O_RDONLY    0x01
#define O_WRONLY    0x02
#define O_RDWR      0x04
#define O_CREAT     0x08

#define MAX_CATEGORIES 64
#define MAX_SUBSCRIBERS 4
#define MAX_FD 256
#define MAX_MSG_SIZE 1024

typedef struct category {
    char name[64];
    int exists;
    
    char last_msg[MAX_MSG_SIZE];
    int last_msg_size;

    int publisher_fd;                   // -1 si aucun publisher
    int subscribers_count;
    int subscribers_fd[MAX_SUBSCRIBERS];
    int msg_read[MAX_SUBSCRIBERS];      // 0 = pas lu, 1 = lu

    int mode;                           // permissions
} category_t;


category_t* categ_find(const char* name);
category_t* categ_create(const char* name, int mode);
void categ_reset_read_flags(category_t* cat);

//------------------------------------

int fd_alloc(category_t* cat);
category_t* fd_get_category(int fd);
void fd_free(int fd);

#endif
