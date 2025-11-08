#ifndef HTTP_CLIENT_H
#define HTTP_CLIENT_H

#include <stddef.h>
#include <stdint.h>


int http_post(
    const char* host,
    int port,
    const char* path,
    const char* json_body
);


typedef struct
{
    const char* host;
    int port;
    const char* path;
    const char* device_id;
    float temperature;
    const char* timestamp;
} HTTPClient;

void http_post_task(void* _Context, uint64_t _MonTime);

#endif // HTTP_CLIENT_H
