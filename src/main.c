#include <stdio.h>
#include "network/TCPClient.h"
#include "network/HTTPClient.h"
#include "smw/smw.h"
#include <time.h>

int main()
{
    smw_init();

    
    HTTPClient client = {
        .host = "httpbin.org",
        .port = 80,
        .path = "/post",
        .device_id = "123e4567-e89b-12d3-a456-426614174000",
        .temperature = 12.3f,
        .timestamp = "2025-11-08T12:00:00Z"
    };

    /*
    HTTPClient client = {
    .host = "example.com",
    .port = 80,
    .path = "/",
    .device_id = "test-device-001",
    .temperature = 23.5f,
    .timestamp = "2025-11-08T15:00:00Z"
    }; */


    smw_create_task(&client, http_post_task);

    printf("Scheduler running...\n");
    smw_work(0); // Kör endast en gång för test, kan loopas senare ifall vi vill periodvis köra

    smw_dispose();
    return 0;
}



/*
int main(void)
{
    int sock = tcp_connect("example.com", 80);
    if (sock == -1) {
        printf("Failed to connect.\n");
        return 1;
    }

    const char* msg = "HEAD / HTTP/1.1\r\nHost: example.com\r\n\r\n";
    tcp_send(sock, msg, strlen(msg));

    char buffer[1024];
    int bytes = tcp_receive(sock, buffer, sizeof(buffer)-1);
    if (bytes > 0) {
        buffer[bytes] = '\0';
        printf("Response:\n%s\n", buffer);
    }

    tcp_close(sock);
    return 0;
}
*/