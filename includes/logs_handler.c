#include "logs_handler.h"

void show_current_time(void)
{
  time_t t = time(NULL);
  struct tm tm = *localtime(&t);
  printf("%d-%02d-%02d %02d:%02d:%02d\n", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday, tm.tm_hour, tm.tm_min, tm.tm_sec);
  return;
}

void client_accept(accepted_client *resume)
{
  printf("Client received at ");
  show_current_time();
  printf("\nIP: %s", resume->address.sin_addr);
  printf("\nStatus: %s", (resume->accept_successfuly == 1) ? "Accepted" : "Rejected");
  return;
}

void client_lost(accepted_client *resume)
{
  printf("Client lost at ");
  show_current_time();
  printf("\nIP: %s", resume->address.sin_addr);
  return;
}

void show_status_req(accepted_client *resume, status_req *status)
{
  printf("Request received at ");
  show_current_time();
  printf("\nIP: %s", resume->address.sin_addr);
  printf("\nType: %s | Status: %d", status->type, status->status_code);
  return;
}