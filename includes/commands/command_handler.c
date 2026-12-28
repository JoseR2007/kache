#include "command_handler.h"

/* Devuelve el tipo de solicitud de la request */
type_request get_type_req(const char *req)
{
  if (strncmp(req, GET_KEY, LEN_TYPE) == 0)
    return get_type;
  else if (strncmp(req, SET_KEY, LEN_TYPE) == 0)
    return set_type;
  else if (strncmp(req, DEL_KEY, LEN_TYPE) == 0)
    return del_type;
  else if (strncmp(req, SAV_KEY, LEN_TYPE) == 0)
    return sav_type;
  return unknown_type;
}

/*
Verifica que el campo recibido sea valido. Devuelve 1 si lo es, 0 sino. /r/n:3:"str"
- Si es valido devuelve la longitud del campo, si no -1, si hubo un error interno devuelve -2
*/
int is_valid_feild(const char *feild)
{
  if (!feild || strlen(feild + 1) == 0)
    return -1;
  if (!strstr(feild, DIVISION_MASK))
    return -1;

  char *general_buffer;
  if ((general_buffer = strchr(feild, ':')) == NULL)
    return -1;
  general_buffer++;

  int value_len = (int)strtol(general_buffer, &general_buffer, 10);
  if (value_len <= 0 || value_len > MAX_LEN_FEILD)
    return -1;

  char *value_buf;
  if ((value_buf = strchr(general_buffer, ':')) == NULL)
    return -1;

  value_buf += 2;
  int ind = 0;
  while (value_buf[ind] != '"')
    ind++;

  if (ind != value_len)
    return -1;
  return value_len;
}

/* Verifica que la request recibida es valida. Devuelve 1 si lo es, 0 sino */
valid_resume *is_valid_req(const char *req) // \todo Correr tests sobre esta funcion
{
  if (!req)
    return NULL;

  char *buffer = normalize_req(req);
  valid_resume *resume = calloc(1, sizeof(valid_resume));
  if (!resume || !buffer)
    return NULL;

  resume->is_valid_req = 1;
  if ((resume->type = get_type_req(buffer)) == unknown_type)
    resume->is_valid_req = 0;

  if (!strstr(buffer, CLOSE_MASK))
    resume->is_valid_req = 0;

  if (resume->type == get_type)
    resume->lenght_feilds = calloc(1, sizeof(int));
  else
    resume->lenght_feilds = calloc(2, sizeof(int));

  if (!resume->lenght_feilds)
    return NULL;

  if (resume->is_valid_req)
  {
    char *buffer_feild = strstr(buffer, DIVISION_MASK);
    if (resume->type == get_type)
    {
      if ((resume->lenght_feilds[0] = is_valid_feild(buffer_feild)) <= 0)
        resume->is_valid_req = 0;
    }
    else
    {
      char *second_buffer = strstr((buffer_feild + LEN_MASK), DIVISION_MASK);
      if ((resume->lenght_feilds[0] = is_valid_feild(buffer_feild)) <= 0 || (resume->lenght_feilds[1] = is_valid_feild(second_buffer)) <= 0)
        resume->is_valid_req = 0;
    }
  }

  free(buffer);
  return resume;
}

kvstore *get_data(const char *req, valid_resume *resume) // \todo: reconstruir esta funcion
{
  if (!req || !resume->is_valid_req)
    return NULL;

  char *buffer = normalize_req(req);
  if (!buffer)
    return NULL;

  kvstore *result = calloc(1, sizeof(kvstore));
  if (!result)
    return NULL;

  char *feild_id = strstr(buffer, DIVISION_MASK);
  result->key = get_feild_value(feild_id, resume->lenght_feilds[0]);

  if (resume->type == get_type)
    result->value = NULL;
  else
  {
    char *feild_value = strstr(feild_id + LEN_MASK, DIVISION_MASK);
    result->value = get_feild_value(feild_value, resume->lenght_feilds[1]);
  }

  free(buffer);
  return result;
}

/* Obtiene el valor que guarda un campo de la request: /r/n:3:"str" */
char *get_feild_value(const char *feild, int length)
{
  if (!feild)
    return NULL; // <- Puede devolver NULL, requiere validacion

  char *general_buf;
  if (!(general_buf = strstr(feild, "\"") + 1))
    return NULL;

  char *result = calloc(length + 1, sizeof(char));
  if (!result)
    return NULL;

  memcpy(result, general_buf, (size_t)length);
  result[length] = '\0';
  return result;
}

/* Elimina los espacios de la request. */
char *normalize_req(const char *req)
{
  char *result = NULL;
  int ind = 0, sup = 0, j = 0;

  result = (char *)malloc((strlen(req) + 1) * sizeof(char));
  if (!result)
    return NULL; // <- Puede devolver NULL, requiere validacion.

  while (req[ind] != '\0')
  {
    if (req[ind] == '\"')
    {
      sup = !sup;
      result[j] = req[ind];
      j++;
    }
    else if (req[ind] != ' ' || sup)
    {
      result[j] = req[ind];
      j++;
    }
    ind++;
  }
  result[j] = '\0';
  return result;
}

/*
Llama a la funcion correspondiete para la peticion
- Asume que *table no es NULL
*/
void *req_handle(const char *req, hash_table *table, status_req *result)
{
  if (req == NULL || strlen(req) == 0)
    return NULL; // <- Devuelve NULL por su uso en threads

  valid_resume *resume = is_valid_req(req);
  if (!resume->is_valid_req)
  {
    result->type = resume->type;
    get_message_status(-10, resume->type, result);
    return NULL;
  }

  kvstore *data = get_data(req, resume);
  if (!data)
    return NULL;
  result->key = data->key; // result siempre contiene los valores de data aunque falle
  result->type = resume->type;

  int status_code;
  if (resume->type == set_type)
    status_code = modif_key(table, data->key, data->value);
  else if (resume->type == get_type)
  {
    kvstore *data_search;
    data_search = search(data->key, table);
    status_code = (!data_search) ? -1 : 1;
  }
  else if (resume->type == del_type)
    status_code = delete_key(data->key, table);
  else if (resume->type == sav_type)
    status_code = hash_insert(data, table);

  get_message_status(status_code, resume->type, result);
  return NULL;
}

/*
Genera y guarda en la request el codigo de estatus y mensaje segun el resultado de la request.
- Asume que *req no es NULL
- Asume que status es un valor valido
*/
void get_message_status(int status, type_request type, status_req *req)
{
  char *message = NULL; // <- El tamaño del puntero depende del estado
  int error_code;

  if (status > 0)
  {
    req->response = NULL;
    req->status_code = 200;
    return;
  }

  if (status == -1) // Error interno del servido
  {
    message = (char *)calloc(LEN_RESPONSE_500, sizeof(char));
    if (!message)
      return;
    sprintf(message, "Server error");
    error_code = 500;
    req->len_response = LEN_RESPONSE_500;
    req->status_code = error_code;
    req->response = message;
    return;
  }

  if (status == -10) // Peticion mal realizada
  {
    message = (char *)calloc(LEN_RESPONSE_400, sizeof(char));
    if (!message)
      return;
    sprintf(message, "Bad request");
    error_code = 400;
    req->len_response = LEN_RESPONSE_400;
    req->status_code = error_code;
    req->response = message;
    return;
  }

  if (type == get_type || type == set_type || type == del_type)
  {
    if (status == -2)
    {
      message = (char *)calloc(LEN_RESPONSE_404, sizeof(char));
      if (!message)
        return;
      error_code = 404;
      sprintf(message, "Not found");
      req->len_response = LEN_RESPONSE_404;
    }
  }

  req->status_code = error_code;
  req->response = message;
  return;
}