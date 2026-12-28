#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include "./includes/commands/command_handler.h"
#include "./includes/data_structs/hash_table.h"
#include "./includes/socket_utils.h"
#include "./includes/logs_handler.h"

#define PORT 2000
#define BACK_LOCK 20

int main()
{
  hash_table *table = creat_hash_table();
  int socket_fd = create_ip4_socket();
  struct sockaddr_in *addr = create_ip4_addr(NULL, PORT);

  if ((bind(socket_fd, (struct sockaddr *)addr, sizeof(*addr))) == 0)
    printf("Socked was bound\n");

  int listen_result;
  if ((listen_result = listen(socket_fd, BACK_LOCK)) == 0)
  {
    printf("Server listening.. \n");
    while (1)
    {
      accepted_client *resume = recive_client(socket_fd);
      if (resume->accept_successfuly)
      {
        client_accept(resume);
        pthread_t thread;
        client_arguments *arg = malloc(1 * sizeof(client_arguments));
        arg->client = resume;
        arg->table = table;

        pthread_create(&thread, NULL, client_thread, arg);
        pthread_join(thread, NULL);
      }
      else
      {
        // display erros
      }
    }
  }

  close(socket_fd);
  ht_destroy(table);
  return 0;
}