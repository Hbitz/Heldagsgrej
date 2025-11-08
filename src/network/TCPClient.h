#ifndef __TCPCLIENT_H_
#define __TCPCLIENT_H_

#include <stddef.h>
#include <stdint.h>

typedef struct {
    const char* host;
    int port;
    const char* message;
    size_t message_length;
    //int socket_fd; // Currently not using this, but could be useful for persistent connections in the future if we want to extend functionality by reusing sockets.
    // This would require more complex state management, such as tracking connection status, timeouts, etc.
} TCPClient;

void tcp_send_task(void* _Context, uint64_t _MonTime);

int tcp_connect(const char* host, int port);
int tcp_send(int sockfd, const char* data, size_t len);
int tcp_receive(int sockfd, char* buffer, size_t len);
void tcp_close(int sockfd);




#endif // __TCPCLIENT_H_
