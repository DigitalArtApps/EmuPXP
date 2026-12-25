#ifndef RCHEEVOS_H
#define RCHEEVOS_H

#include <stdint.h>
#include <stddef.h>

#define RC_OK 0
#define RC_INVALID_STATE -1
#define RC_INVALID_CREDENTIALS -2
#define RC_EXPIRED_TOKEN -3
#define RC_ACCESS_DENIED -4
#define RC_NO_RESPONSE -5
#define RC_NO_GAME_LOADED -6
#define RC_API_FAILURE -7
#define RC_MISSING_VALUE -8
#define RC_INVALID_JSON -9
#define RC_ABORTED -10

#define RC_CONSOLE_PSP 41

#define RC_API_SERVER_RESPONSE_RETRYABLE_CLIENT_ERROR 400

typedef struct rc_api_request_t {
    const char *url;
    const char *post_data;
} rc_api_request_t;

typedef struct rc_api_server_response_t {
    int http_status_code;
    const char *body;
    size_t body_length;
} rc_api_server_response_t;

#endif
