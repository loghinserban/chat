#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    SOCKET server_socket, client_socket;
    struct sockaddr_in server, client;
    int c;
    char recv_buf[1024];
    char send_buf[1024];

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("WSAStartup failed: %d\n", WSAGetLastError());
        return 1;
    }

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == INVALID_SOCKET) {
        printf("Could not create socket: %d\n", WSAGetLastError());
        WSACleanup();
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8080);

    if (bind(server_socket, (struct sockaddr*)&server, sizeof(server)) == SOCKET_ERROR) {
        printf("Bind failed: %d\n", WSAGetLastError());
        closesocket(server_socket);
        WSACleanup();
        return 1;
    }

    listen(server_socket, 3);
    printf("Waiting for connection...\n");

    c = sizeof(struct sockaddr_in);
    client_socket = accept(server_socket, (struct sockaddr*)&client, &c);
    if (client_socket == INVALID_SOCKET) {
        printf("Accept failed: %d\n", WSAGetLastError());
        closesocket(server_socket);
        WSACleanup();
        return 1;
    }

    printf("Connected. Type 'exit' to quit.\n");

    while (1) {
        memset(recv_buf, 0, sizeof(recv_buf));
        int recv_size = recv(client_socket, recv_buf, sizeof(recv_buf) - 1, 0);

        if (recv_size <= 0) {
            printf("Disconnected.\n");
            break;
        }

        recv_buf[recv_size] = '\0';
        printf("Msg: %s\n", recv_buf);

        if (strcmp(recv_buf, "exit") == 0)
            break;

        printf("Me: ");
        fgets(send_buf, sizeof(send_buf), stdin);
        send_buf[strcspn(send_buf, "\n")] = '\0';

        if (send(client_socket, send_buf, strlen(send_buf), 0) < 0) {
            printf("Send failed.\n");
            break;
        }

        if (strcmp(send_buf, "exit") == 0)
            break;
    }

    closesocket(client_socket);
    closesocket(server_socket);
    WSACleanup();
    printf("Server closed.\n");
    return 0;
}
