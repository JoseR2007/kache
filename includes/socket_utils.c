#include "socket_utils.h"

struct sockaddr_in *create_ip4_addr(char *ip, int port)
{
  struct sockaddr_in *address = malloc(sizeof(struct sockaddr_in));
  if (!address) // malloc fail
    return NULL;
  address->sin_family = AF_INET;
  address->sin_port = htons(port); // convert int 16 bits

  if (!ip || strlen(ip) == 0)
    address->sin_addr.s_addr = INADDR_ANY;
  else
    inet_pton(AF_INET, ip, &address->sin_addr);
  return address;
}

int create_ip4_socket(void)
{
  return socket(AF_INET, SOCK_STREAM, 0);
}

accepted_client *recive_client(int server_socket_fd)
{
  struct sockaddr_in address = {0};
  size_t size_address = sizeof address;
  int client_fd = accept(server_socket_fd, (struct sockaddr *)&address, (socklen_t *)&size_address);

  accepted_client *result = (accepted_client *)malloc(sizeof(accepted_client));
  if (!result)
    return NULL;

  result->accept_successfuly = (client_fd >= 0) ? 1 : 0;
  result->address = address;
  result->socket_fd = client_fd;
  if (result->accept_successfuly == 0)
    result->socket_error = client_fd;

  return result;
}

int response_client(accepted_client *client, status_req *status)
{
  size_t total = 0;
  while (total < status->len_response)
  {
    size_t n = send(client->socket_fd, status->response + total, (status->len_response - total), MSG_NOSIGNAL);
    if (n < 0)
    {
      if (errno == EINTR)
        continue;
      return -1;
    }

    total += n;
  }
  return 1;
}

void *client_thread(void *arg)
{
  client_arguments *data = (client_arguments *)arg;
  if (!data->client->accept_successfuly)
  {
    free(data);
    return NULL;
  }

  char buffer[BUFFER_LEN + 1];
  size_t used = 0;
  while (1)
  {
    if (used == BUFFER_LEN)
      break;

    ssize_t n = recv(data->client->socket_fd, buffer + used, BUFFER_LEN - used, 0);
    if (n == 0)
    {
      client_lost(data->client);
      break;
    }
    if (n < 0)
    {
      perror("recv");
      client_lost(data->client);
      break;
    }
    used += n;
    buffer[used] = '\0';

    char *start = buffer;
    char *end;
    while ((end = strstr(start, CLOSE_MASK)) != NULL)
    {
      *end = '\0';
      status_req *status = calloc(1, sizeof(status_req));
      req_handle(start, data->table, status);

      show_status_req(data->client, status);
      start = end + LEN_MASK;
      response_client(data->client, status);
      free(status);
    }

    used -= (start - buffer);
    memmove(buffer, start, used);
  }

  close(data->client->socket_fd);
  free(data);
  return NULL;
}