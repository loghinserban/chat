#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>

int sock;
int running = 1;

void* receive_handler(void* arg) {
    char buffer[1024];
    while (running) {
        memset(buffer, 0, sizeof(buffer));
        int recv_size = recv(sock, buffer, sizeof(buffer) - 1, 0);
        if (recv_size <= 0) {
            printf("\nDisconnected\n");
            running = 0;
            break;
        }
        buffer[recv_size] = '\0';
        printf("\nServer: %s\nMe: ", buffer);
        fflush(stdout);
        if (strcmp(buffer, "exit") == 0) {
            running = 0;
            break;
        }
    }
    return NULL;
}

int main() {
    struct sockaddr_in server;
    char message[1024];
    char server_ip[64];

    printf("IP: ");
    scanf("%63s", server_ip);
    getchar(); 

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("Could not create socket");
        exit(1);
    }

    server.sin_addr.s_addr = inet_addr(server_ip);
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);

    if (connect(sock, (struct sockaddr*)&server, sizeof(server)) < 0) {
        perror("Connect failed");
        close(sock);
        exit(1);
    }

    printf("Connected. Type 'exit' to quit.\nMe: ");

    pthread_t recv_thread;
    pthread_create(&recv_thread, NULL, receive_handler, NULL);

    while (running) {
        fgets(message, sizeof(message), stdin);
        message[strcspn(message, "\n")] = '\0';
        send(sock, message, strlen(message), 0);
        if (strcmp(message, "exit") == 0) {
            running = 0;
            break;
        }
    }

    pthread_join(recv_thread, NULL);
    close(sock);
    printf("Disconected\n");
    return 0;
}
