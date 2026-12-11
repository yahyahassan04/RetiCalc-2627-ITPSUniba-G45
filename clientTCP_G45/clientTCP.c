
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
    SOCKET client_fd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char ip[INET_ADDRSTRLEN];
    int port = PORT;
    int n1, n2, n3;
    int received;

    /* Initialize Winsock */
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("WSAStartup failed.\n");
        fflush(stdout);
        return 1;
    }

    printf("Enter server IP address: ");
    fflush(stdout);

    if (scanf("%15s", ip) != 1) {
        WSACleanup();
        return 1;
    }

    printf("Enter server port (default 5000): ");
    fflush(stdout);

    if (scanf("%d", &port) != 1 || port < 1 || port > 65535) {
        printf("Invalid port.\n");
        fflush(stdout);
        WSACleanup();
        return 1;
    }

    client_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if (client_fd == INVALID_SOCKET) {
        printf("Socket creation failed: %d\n", WSAGetLastError());
        fflush(stdout);
        WSACleanup();
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons((unsigned short)port);

    if (inet_pton(AF_INET, ip, &server_addr.sin_addr) != 1) {
        printf("Invalid IP address.\n");
        fflush(stdout);
        closesocket(client_fd);
        WSACleanup();
        return 1;
    }

    if (connect(client_fd, (struct sockaddr *)&server_addr,
                sizeof(server_addr)) == SOCKET_ERROR) {
        printf("Connection failed: %d\n", WSAGetLastError());
        fflush(stdout);
        closesocket(client_fd);
        WSACleanup();
        return 1;
    }

    printf("Connected to server.\n");
    fflush(stdout);

    received = receive_message(client_fd, buffer, sizeof(buffer));

    if (received <= 0) {
        printf("Server disconnected.\n");
        fflush(stdout);
        closesocket(client_fd);
        WSACleanup();
        return 1;
    }

    printf("%s\n", buffer);
    fflush(stdout);

    while (1) {
        printf("\nEnter n1:\n");
        fflush(stdout);
        if (scanf("%d", &n1) != 1) {
            printf("Invalid input.\n");
            fflush(stdout);
            break;
        }

        printf("Enter n2:\n");
        fflush(stdout);
        if (scanf("%d", &n2) != 1) {
            printf("Invalid input.\n");
            fflush(stdout);
            break;
        }

        printf("Enter n3:\n");
        fflush(stdout);
        if (scanf("%d", &n3) != 1) {
            printf("Invalid input.\n");
            fflush(stdout);
            break;
        }

        snprintf(buffer, sizeof(buffer), "%d %d %d", n1, n2, n3);

        if (!send_message(client_fd, buffer)) {
            printf("Sending failed: %d\n", WSAGetLastError());
            fflush(stdout);
            break;
        }

        received = receive_message(client_fd, buffer, sizeof(buffer));

        if (received <= 0) {
            printf("Server disconnected.\n");
            fflush(stdout);
            break;
        }

        if (strcmp(buffer, "QUIT") == 0) {
            printf("Received: QUIT\n");
            fflush(stdout);
            break;
        }

        printf("Result: %s\n", buffer);
        fflush(stdout);
    }

    closesocket(client_fd);
    WSACleanup();
    return 0;
}
