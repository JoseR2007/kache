#include <stdlib.h>
#include "./includes/commands/command_handler.h"
#include "./includes/data_structs/hash_table.h"
#include "./includes/socket_utils.h"

#define PORT 2000
#define BACK_LOCK 20

int main()
{
  int socket_fd = create_ip4_socket();
  struct sockaddr_in *addr = create_ip4_addr(NULL, PORT);

  if ((bind(socket_fd, addr, sizeof(*addr))) == 0)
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
        // creates a thread to this client
      }
      else
      {
        // display erros
      }
    }
  }

  return 0;
}