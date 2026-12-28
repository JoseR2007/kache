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
  char ip_str[INET_ADDRSTRLEN];
  inet_ntop(AF_INET, &resume->address.sin_addr, ip_str, sizeof(ip_str));

  printf("\nClient received at ");
  show_current_time();
  printf("IP: %s", ip_str);
  printf("\nStatus: %s\n", (resume->accept_successfuly == 1) ? "Accepted" : "Rejected");
  return;
}

void client_lost(accepted_client *resume)
{
  char ip_str[INET_ADDRSTRLEN];
  inet_ntop(AF_INET, &resume->address.sin_addr, ip_str, sizeof(ip_str));

  printf("Client lost at ");
  show_current_time();
  printf("\nIP: %s", ip_str);
  return;
}

void show_status_req(accepted_client *resume, status_req *status)
{
  char ip_str[INET_ADDRSTRLEN];
  inet_ntop(AF_INET, &resume->address.sin_addr, ip_str, sizeof(ip_str));

  printf("\nRequest received at ");
  show_current_time();
  printf("IP: %s", ip_str);
  printf("\nType: | Status: %d\n", status->status_code);
  return;
}