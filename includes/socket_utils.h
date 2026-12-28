#ifndef SOCKET_UTILS_H
#define SOCKET_UTILS_H

#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>
#include <errno.h>
#include "./data_structs/hash_table.h"

#define BUFFER_LEN 1024

typedef struct
{
  int socket_fd;
  struct sockaddr_in address;
  int socket_error; // 0 -> no errors
  int accept_successfuly;
} accepted_client;

#include "./logs_handler.h"
typedef struct
{
  accepted_client *client;
  hash_table *table;
} client_arguments;

struct sockaddr_in *create_ip4_addr(char *, int);
int create_ip4_socket(void);
accepted_client *recive_client(int);
int response_client(accepted_client *, status_req *);
void *client_thread(void *);

#endif