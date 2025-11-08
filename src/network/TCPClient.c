#define _POSIX_C_SOURCE 200112L

#include "TCPClient.h"
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>



void tcp_send_task(void* _Context, uint64_t monTime)
{
    if(_Context == NULL) return;

    TCPClient* context = (TCPClient*)_Context;

    int sock = tcp_connect(context->host, context->port);
    if(sock < 0) return;

    if(tcp_send(sock, context->message, context->message_length) < 0) {
        fprintf(stderr, "tcp_send_task: failed to send data\n");
    } else {
        char buffer[1024];
        int bytes = tcp_receive(sock, buffer, sizeof(buffer)-1);
        if(bytes > 0) {
            buffer[bytes] = '\0';
            printf("[TCP Task] Response:\n%s\n", buffer);
        }
    }

    tcp_close(sock);
}

int tcp_connect(const char* host, int port)
{
    struct addrinfo hints, *res, *rp;
    int sockfd;
    char port_str[6];
    snprintf(port_str, sizeof(port_str), "%d", port);

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;      // Allow IPv4 or IPv6
    hints.ai_socktype = SOCK_STREAM;  // TCP

    if (getaddrinfo(host, port_str, &hints, &res) != 0) {
        perror("getaddrinfo");
        return -1;
    }

    for (rp = res; rp != NULL; rp = rp->ai_next) {
        sockfd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
        if (sockfd == -1)
            continue;

        if (connect(sockfd, rp->ai_addr, rp->ai_addrlen) == 0)
            break; // success

        close(sockfd);
    }

    freeaddrinfo(res);

    if (rp == NULL) {
        fprintf(stderr, "tcp_connect: failed to connect to %s:%d\n", host, port);
        return -1;
    }

    return sockfd;
}

int tcp_send(int sockfd, const char* data, size_t len)
{
    ssize_t sent = send(sockfd, data, len, 0);
    if (sent == -1)
        perror("send");
    return (int)sent;
}

int tcp_receive(int sockfd, char* buffer, size_t len)
{
    ssize_t recvd = recv(sockfd, buffer, len, 0);
    if (recvd == -1)
        perror("recv");
    return (int)recvd;
}

void tcp_close(int sockfd)
{
    close(sockfd);
}
