#ifndef LOGS_HANDLER_H
#define LOGS_HANDLER_H

#include <stdlib.h>
#include "./commands/command_handler.h"
#include "socket_utils.h"
#include <time.h>

void show_current_time(void);
void client_accept(accepted_client *);
void client_lost(accepted_client *);
void show_status_req(accepted_client *, status_req *);

#endif