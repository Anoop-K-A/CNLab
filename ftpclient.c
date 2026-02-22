#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int client_sock;
    struct sockaddr_in server_addr;
    char input[BUFFER_SIZE];

    client_sock = socket(AF_INET, SOCK_STREAM, 0);
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(client_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("Connection failed");
        return 1;
    }

    while (1) {
        printf("Enter Command (get/put filename): "); 
        fgets(input, BUFFER_SIZE, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline

        send(client_sock, input, strlen(input), 0);

        char command[10], filename[100];
        sscanf(input, "%s %s", command, filename);

        if (strcmp(command, "put") == 0) {
            FILE *fp = fopen(filename, "rb");
            if (fp) {
                char buffer[BUFFER_SIZE];
                int bytes;
                while ((bytes = fread(buffer, 1, BUFFER_SIZE, fp)) > 0) {
                    send(client_sock, buffer, bytes, 0);
                }
                fclose(fp);
                printf("File uploaded\n"); 
            }
        } else if (strcmp(command, "get") == 0) {
            FILE *fp = fopen(filename, "wb");
            char buffer[BUFFER_SIZE];
            int bytes = recv(client_sock, buffer, BUFFER_SIZE, 0);
            fwrite(buffer, 1, bytes, fp);
            fclose(fp);
            printf("File downloaded\n"); 
        }
    }

    close(client_sock);
    return 0;
}