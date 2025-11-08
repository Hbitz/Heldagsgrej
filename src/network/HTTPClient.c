#include "HTTPClient.h"
#include "TCPClient.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int http_post(const char* host, int port, const char* path, const char* json_body)
{
    int sock = tcp_connect(host, port);
    if (sock < 0) return -1;

    char request[1024];
    int content_len = (int)strlen(json_body);

    snprintf(request, sizeof(request),
        "POST %s HTTP/1.1\r\n"
        "Host: %s\r\n"
        "Content-Type: application/json\r\n"
        "Content-Length: %d\r\n"
        "Connection: close\r\n\r\n"
        "%s",
        path, host, content_len, json_body);

    if (tcp_send(sock, request, strlen(request)) < 0) {
        fprintf(stderr, "http_post: failed to send request\n");
        tcp_close(sock);
        return -2;
    }

    char buffer[2048];
    int bytes = tcp_receive(sock, buffer, sizeof(buffer) - 1);
    if (bytes > 0) {
        buffer[bytes] = '\0';
        printf("[HTTP Response]\n%s\n", buffer);
    } else {
        fprintf(stderr, "http_post: no response or recv error\n");
    }

    tcp_close(sock);
    return 0;
}

void http_post_task(void* _Context, uint64_t _MonTime)
{
    if (_Context == NULL) return;
    HTTPClient* context = (HTTPClient*)_Context;

    char json_body[256];
    snprintf(json_body, sizeof(json_body),
        "{ \"device\": \"%s\", \"time\": \"%s\", \"temperature\": \"%.2f°C\" }",
        context->device_id, context->timestamp, context->temperature);

    printf("[HTTP Task] Sending POST request...\n");
    http_post(context->host, context->port, context->path, json_body);
}
