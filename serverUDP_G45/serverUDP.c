
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#else
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#endif

#define PORT "5051"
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

    struct addrinfo hints, *server_info, *p;
    int sockfd = -1;
    int result;

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_DGRAM;
    hints.ai_flags = AI_PASSIVE;

    result = getaddrinfo(NULL, PORT, &hints, &server_info);

    if (result != 0) {
        printf("Error getting server address: %d\n", result);

#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }

    for (p = server_info; p != NULL; p = p->ai_next) {
        sockfd = (int)socket(
            p->ai_family,
            p->ai_socktype,
            p->ai_protocol
        );

#ifdef _WIN32
        if (sockfd == (int)INVALID_SOCKET) {
            sockfd = -1;
            printf("Socket creation failed: %d\n", WSAGetLastError());
            continue;
        }
#else
        if (sockfd < 0) {
            perror("socket");
            continue;
        }
#endif

        if (bind(sockfd, p->ai_addr, (int)p->ai_addrlen) == 0) {
            break;
        }

#ifdef _WIN32
        printf("Bind failed. Error code: %d\n", WSAGetLastError());
        closesocket(sockfd);
#else
        perror("bind");
        close(sockfd);
#endif

        sockfd = -1;
    }

    freeaddrinfo(server_info);

    if (sockfd < 0) {
        printf("Could not bind socket. Server stopped.\n");

#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }

    printf("UDP Server listening on port %s...\n", PORT);
    fflush(stdout);

    while (1) {
        struct sockaddr_storage client_addr;
#ifdef _WIN32
        int client_len = (int)sizeof(client_addr);
#else
        socklen_t client_len = (socklen_t)sizeof(client_addr);
#endif

        char buffer[BUFFER_SIZE];
        char host[NI_MAXHOST];

        int n = (int)recvfrom(
            sockfd,
            buffer,
            BUFFER_SIZE - 1,
            0,
            (struct sockaddr *)&client_addr,
            &client_len
        );

        if (n < 0) {
#ifdef _WIN32
            printf("Error receiving message: %d\n", WSAGetLastError());
#else
            perror("recvfrom");
#endif
            continue;
        }

        buffer[n] = '\0';

        if (getnameinfo(
                (struct sockaddr *)&client_addr,
                client_len,
                host,
                sizeof(host),
                NULL,
                0,
                NI_NAMEREQD
            ) != 0) {
            strcpy(host, "unknown");
        }

        printf("\nMSG received from client host: %s\n", host);
        printf("Message received: %s\n", buffer);
        fflush(stdout);

        if (sendto(
                sockfd,
                "OK",
                2,
                0,
                (struct sockaddr *)&client_addr,
                client_len
            ) < 0) {
            printf("Error sending OK.\n");
            continue;
        }

        while (1) {
#ifdef _WIN32
            client_len = (int)sizeof(client_addr);
#else
            client_len = (socklen_t)sizeof(client_addr);
#endif

            n = (int)recvfrom(
                sockfd,
                buffer,
                BUFFER_SIZE - 1,
                0,
                (struct sockaddr *)&client_addr,
                &client_len
            );

            if (n < 0) {
                printf("Error receiving string.\n");
                break;
            }

            buffer[n] = '\0';

            /* An empty UDP datagram ends this client's session */
            if (n == 0) {
                break;
            }

            for (int i = 0; buffer[i] != '\0'; i++) {
                unsigned char c = (unsigned char)buffer[i];

                if (tolower(c) == 'a' ||
                    tolower(c) == 'e' ||
                    tolower(c) == 'i' ||
                    tolower(c) == 'o' ||
                    tolower(c) == 'u') {
                    buffer[i] = (char)toupper(c);
                }
            }

            printf("Modified string: %s\n", buffer);
            fflush(stdout);

            if (sendto(
                    sockfd,
                    buffer,
                    (int)strlen(buffer),
                    0,
                    (struct sockaddr *)&client_addr,
                    client_len
                ) < 0) {
                printf("Error sending modified string.\n");
                break;
            }
        }

        printf("Client session ended. Waiting for another message...\n");
        fflush(stdout);
    }

#ifdef _WIN32
    closesocket(sockfd);
    WSACleanup();
#else
    close(sockfd);
#endif

    return 0;
}
