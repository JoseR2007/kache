#ifndef COMMAND_HANDLER_H
#define COMMAND_HANDLER_H

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include "../data_structs/linked_list.h"
#include "../data_structs/hash_table.h"

#define GET_KEY "GET"
#define SET_KEY "SET"
#define DEL_KEY "DEL"
#define SAV_KEY "SAV"

#define UNK_KEY "UNK"

// Partes clave de las solicitudes
#define DIVISION_MASK "/r/n"
#define CLOSE_MASK "/r/c"

#define LEN_MASK 4
#define LEN_TYPE 3
#define MAX_LEN_FEILD 65536

// Logitudes de respuestas
#define LEN_RESPONSE_400 13 // Bad request
#define LEN_RESPONSE_404 15 // Not found
#define LEN_RESPONSE_500 13 // Server errror

typedef enum
{
  get_type,
  set_type,
  del_type,
  sav_type,
  unknown_type
} type_request;

typedef struct
{
  type_request type;
  char *key;
  int status_code;
  char *response;
  int len_response;
} status_req;

typedef struct
{
  type_request type;
  int is_valid_req;
  int *lenght_feilds;
} valid_resume;

type_request get_type_req(const char *);
valid_resume *is_valid_req(const char *);
int is_valid_feild(const char *);
kvstore *get_data(const char *, valid_resume *); // <- asume que la request se valido antes
char *normalize_req(const char *);
void *req_handle(const char *, hash_table *, status_req *);
char *get_feild_value(const char *, int);

void get_message_status(int, type_request, status_req *);

#endif