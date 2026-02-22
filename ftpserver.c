#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_put(int sock, char* filename) {
    FILE *fp = fopen(filename, "wb");
    char buffer[BUFFER_SIZE];
    int bytes;
    // Simple logic: receive until client stops sending
    while ((bytes = recv(sock, buffer, BUFFER_SIZE, 0)) > 0) {
        fwrite(buffer, 1, bytes, fp);
        if (bytes < BUFFER_SIZE) break; 
    }
    fclose(fp);
}

void handle_get(int sock, char* filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) return;
    char buffer[BUFFER_SIZE];
    int bytes;
    while ((bytes = fread(buffer, 1, BUFFER_SIZE, fp)) > 0) {
        send(sock, buffer, bytes, 0);
    }
    fclose(fp);
}

int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size = sizeof(client_addr);
    char cmd_buffer[BUFFER_SIZE];

    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr));
    listen(server_sock, 5);

    printf("Server running\n"); // Matches your notes

    client_sock = accept(server_sock, (struct sockaddr*)&client_addr, &addr_size);

    while (1) {
        memset(cmd_buffer, 0, BUFFER_SIZE);
        if (recv(client_sock, cmd_buffer, BUFFER_SIZE, 0) <= 0) break;

        char command[10], filename[100];
        sscanf(cmd_buffer, "%s %s", command, filename);

        if (strcmp(command, "put") == 0) {
            handle_put(client_sock, filename);
        } else if (strcmp(command, "get") == 0) {
            handle_get(client_sock, filename);
        }
    }

    close(client_sock);
    close(server_sock);
    return 0;
}