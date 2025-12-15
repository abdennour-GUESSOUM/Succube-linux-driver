#ifndef PUBSUB_H
#define PUBSUB_H

#include <stddef.h>
#include <utils.h>


int open(char* p_categorie, int p_options, int p_mode);
int read(int p_fd, char* p_message, int p_size);
int write(int p_fd, char* p_message, int p_size);
int close(int p_fd);
int ioctl(int p_fd, int p_request, int p_options);

#endif
