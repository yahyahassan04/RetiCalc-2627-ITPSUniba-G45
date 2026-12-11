
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#define PORT 5000
#define BUFFER_SIZE 256

int send_message(SOCKET sock, const char *message)
{
    int length = (int)strlen(message) + 1;
    int sent = 0;

    while (sent < length) {
        int n = send(sock, message + sent, length - sent, 0);

        if (n <= 0)
            return 0;

        sent += n;
    }

    return 1;
}

int receive_message(SOCKET sock, char *buffer, int size)
{
    int i = 0;
    char c;
    int n;

    while (i < size - 1) {
        n = recv(sock, &c, 1, 0);

        if (n <= 0)
            return n;

        if (c == '\0') {
            buffer[i] = '\0';
            return i;
        }

        buffer[i++] = c;
    }

    buffer[i] = '\0';
    return i;
}

int main(void)
{
    WSADATA wsa;
    SOCKET server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    int client_len;
    char buffer[BUFFER_SIZE];
    int n1, n2, n3, result;
    int received;

    /* Initialize Winsock */
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("WSAStartup failed.\n");
        fflush(stdout);
        return 1;
    }

    /* Create server socket */
    server_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if (server_fd == INVALID_SOCKET) {
        printf("Socket failed: %d\n", WSAGetLastError());
        fflush(stdout);
        WSACleanup();
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    /* Bind */
    if (bind(server_fd, (struct sockaddr *)&server_addr,
             sizeof(server_addr)) == SOCKET_ERROR) {
        printf("Bind failed: %d\n", WSAGetLastError());
        fflush(stdout);
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    /* Listen */
    if (listen(server_fd, 5) == SOCKET_ERROR) {
        printf("Listen failed: %d\n", WSAGetLastError());
        fflush(stdout);
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    printf("Server listening on port %d...\n", PORT);
    fflush(stdout);

    /* Accept clients continuously */
    while (1) {
        client_len = sizeof(client_addr);

        client_fd = accept(server_fd,
                           (struct sockaddr *)&client_addr,
                           &client_len);

        if (client_fd == INVALID_SOCKET) {
            printf("Accept failed: %d\n", WSAGetLastError());
            fflush(stdout);
            continue;
        }

        printf("Connected with client IP: %s\n",
               inet_ntoa(client_addr.sin_addr));
        fflush(stdout);

        if (!send_message(client_fd, "connessione avvenuta")) {
            closesocket(client_fd);
            continue;
        }

        /* Receive numbers and calculate */
        while (1) {
            received = receive_message(client_fd, buffer,
                                       sizeof(buffer));

            if (received <= 0)
                break;

            if (sscanf(buffer, "%d %d %d", &n1, &n2, &n3) != 3) {
                printf("Invalid numbers received.\n");
                fflush(stdout);
                continue;
            }

            result = n1 + n2 - n3;

            printf("la somma di %d + %d - %d = %d\n",
                   n1, n2, n3, result);
            fflush(stdout);

            if (result == 100) {
                send_message(client_fd, "QUIT");
                break;
            }

            snprintf(buffer, sizeof(buffer), "%d", result);

            if (!send_message(client_fd, buffer))
                break;
        }

        closesocket(client_fd);
        printf("Client disconnected.\n");
        fflush(stdout);
    }

    closesocket(server_fd);
    WSACleanup();
    return 0;
}
