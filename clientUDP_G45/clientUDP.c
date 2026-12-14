
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#endif

#define BUFFER_SIZE 1024

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);

#ifdef _WIN32
    WSADATA wsa;

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("WSAStartup failed.\n");
        return 1;
    }
#endif

    char server_host[256];
    char server_port[16];
    char buffer[BUFFER_SIZE];

    printf("Enter server host (e.g. 127.0.0.1): ");

    if (fgets(server_host, sizeof(server_host), stdin) == NULL)
        return 1;

    server_host[strcspn(server_host, "\r\n")] = '\0';

    printf("Enter server port (e.g. 5051): ");

    if (fgets(server_port, sizeof(server_port), stdin) == NULL)
        return 1;

    server_port[strcspn(server_port, "\r\n")] = '\0';

    struct addrinfo hints, *server_info;

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_DGRAM;

    if (getaddrinfo(server_host, server_port, &hints, &server_info) != 0) {
        printf("Error getting server address.\n");

#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }

    int sockfd = (int)socket(
        server_info->ai_family,
        server_info->ai_socktype,
        server_info->ai_protocol
    );

#ifdef _WIN32
    if (sockfd == (int)INVALID_SOCKET) {
#else
    if (sockfd < 0) {
#endif
        printf("Error creating socket.\n");
        freeaddrinfo(server_info);

#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }

    printf("Sending initial message to server...\n");

    const char *initial_message = "Hello from UDP client";

    if (sendto(
            sockfd,
            initial_message,
            (int)strlen(initial_message),
            0,
            server_info->ai_addr,
            (int)server_info->ai_addrlen
        ) < 0) {

        printf("Error sending initial message.\n");
        freeaddrinfo(server_info);

#ifdef _WIN32
        closesocket(sockfd);
        WSACleanup();
#else
        close(sockfd);
#endif
        return 1;
    }

    struct sockaddr_storage server_addr;

#ifdef _WIN32
    int server_addr_len = (int)server_info->ai_addrlen;
#else
    socklen_t server_addr_len = (socklen_t)server_info->ai_addrlen;
#endif

    memcpy(&server_addr, server_info->ai_addr, server_info->ai_addrlen);

    freeaddrinfo(server_info);

    int n = (int)recvfrom(
        sockfd,
        buffer,
        BUFFER_SIZE - 1,
        0,
        NULL,
        NULL
    );

    if (n < 0) {
        printf("Error receiving server response.\n");

#ifdef _WIN32
        closesocket(sockfd);
        WSACleanup();
#else
        close(sockfd);
#endif
        return 1;
    }

    buffer[n] = '\0';

    printf("Server response: %s\n", buffer);

    while (1) {
        printf("Enter a string (press Enter on an empty line to quit): ");

        if (fgets(buffer, sizeof(buffer), stdin) == NULL)
            break;

        buffer[strcspn(buffer, "\r\n")] = '\0';

        if (strlen(buffer) == 0) {
            /* Send an empty UDP datagram to end the session */
            sendto(
                sockfd,
                "",
                0,
                0,
                (struct sockaddr *)&server_addr,
                server_addr_len
            );

            break;
        }

        if (sendto(
                sockfd,
                buffer,
                (int)strlen(buffer),
                0,
                (struct sockaddr *)&server_addr,
                server_addr_len
            ) < 0) {

            printf("Error sending string.\n");
            break;
        }

        n = (int)recvfrom(
            sockfd,
            buffer,
            BUFFER_SIZE - 1,
            0,
            NULL,
            NULL
        );

        if (n < 0) {
            printf("Error receiving modified string.\n");
            break;
        }

        buffer[n] = '\0';

        printf("Modified string from server: %s\n", buffer);
    }

#ifdef _WIN32
    closesocket(sockfd);
    WSACleanup();
#else
    close(sockfd);
#endif

    printf("Client stopped.\n");

    return 0;
}
