#ifndef UTILS_H
#define UTILS_H

#include <errno.h>
#include <string.h>

#define O_RDONLY    0
#define O_WRONLY    1
#define O_RDWR      2
#define O_CREAT     0100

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


static category_t categories[MAX_CATEGORIES];

category_t* categ_find(const char* name);
category_t* categ_create(const char* name, int mode);
void categ_reset_read_flags(category_t* cat);

//------------------------------------

typedef struct {
    int used;
    category_t* cat;
    int is_publisher;          // 1 = publisher, 0 = subscriber
    int subscriber_index;      // 0..3 si subscriber, -1 si publisher
} fd_entry_t;

static fd_entry_t fd_table[MAX_FD];


int fd_alloc(category_t* cat, int is_pub, int sub_idx);
fd_entry_t* fd_get(int fd);
void fd_free(int fd);

#endif
