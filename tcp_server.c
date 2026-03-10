// ============================================================
//  FTP SERVER - Supports GET and PUT commands
//  Compile: gcc ftp_server.c -o ftp_server
//  Run:     ./ftp_server
// ============================================================

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT        9002
#define BUFFER_SIZE 1024

// ── Send a file to the client (handles GET) ──────────────────
void send_file(int client_socket, const char *filename) {
    char buffer[BUFFER_SIZE];
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        send(client_socket, "ERROR: File not found on server.\n", 33, 0);
        printf("[SERVER] File '%s' not found.\n", filename);
        return;
    }

    printf("[SERVER] Sending file '%s' to client...\n", filename);

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        send(client_socket, buffer, strlen(buffer), 0);
        memset(buffer, 0, sizeof(buffer));
    }

    fclose(file);
    // Send END marker so client knows transfer is complete
    send(client_socket, "<<END>>", 7, 0);
    printf("[SERVER] File '%s' sent successfully.\n", filename);
}

// ── Receive a file from the client (handles PUT) ─────────────
void receive_file(int client_socket, const char *filename) {
    char buffer[BUFFER_SIZE];
    FILE *file = fopen(filename, "w");

    if (file == NULL) {
        printf("[SERVER] Could not create file '%s'.\n", filename);
        return;
    }

    printf("[SERVER] Receiving file '%s' from client...\n", filename);

    int bytes_received;
    while ((bytes_received = recv(client_socket, buffer, sizeof(buffer) - 1, 0)) > 0) {
        buffer[bytes_received] = '\0';

        // Check for END marker
        char *end_marker = strstr(buffer, "<<END>>");
        if (end_marker != NULL) {
            *end_marker = '\0';
            if (strlen(buffer) > 0)
                fprintf(file, "%s", buffer);
            break;
        }
        fprintf(file, "%s", buffer);
        memset(buffer, 0, sizeof(buffer));
    }

    fclose(file);
    printf("[SERVER] File '%s' saved successfully.\n", filename);
}

// ── Main ─────────────────────────────────────────────────────
int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_address, client_address;
    socklen_t client_len = sizeof(client_address);
    char command_buffer[BUFFER_SIZE];

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) { perror("Socket creation failed"); exit(1); }

    int opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_address.sin_family      = AF_INET;
    server_address.sin_port        = htons(PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Bind failed"); exit(1);
    }

    listen(server_socket, 5);
    printf("========================================\n");
    printf("  FTP Server listening on port %d...\n", PORT);
    printf("  Commands: GET <file>  |  PUT <file>  |  QUIT\n");
    printf("========================================\n");

    client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_len);
    if (client_socket < 0) { perror("Accept failed"); exit(1); }
    printf("[SERVER] Client connected: %s\n", inet_ntoa(client_address.sin_addr));

    // Command loop
    while (1) {
        memset(command_buffer, 0, sizeof(command_buffer));
        int bytes = recv(client_socket, command_buffer, sizeof(command_buffer) - 1, 0);
        if (bytes <= 0) { printf("[SERVER] Client disconnected.\n"); break; }

        command_buffer[bytes] = '\0';
        command_buffer[strcspn(command_buffer, "\n")] = '\0';
        printf("[SERVER] Command received: '%s'\n", command_buffer);

        char cmd[16], filename[256];
        if (sscanf(command_buffer, "%s %s", cmd, filename) < 2) {
            send(client_socket, "ERROR: Use: GET <file> or PUT <file>\n", 37, 0);
            continue;
        }

        if (strcasecmp(cmd, "GET") == 0) {
            send_file(client_socket, filename);

        } else if (strcasecmp(cmd, "PUT") == 0) {
            send(client_socket, "READY", 5, 0);   // Signal client to start sending
            receive_file(client_socket, filename);

        } else if (strcasecmp(cmd, "QUIT") == 0) {
            printf("[SERVER] Client quit.\n");
            break;
        } else {
            send(client_socket, "ERROR: Unknown command.\n", 24, 0);
        }
    }

    close(client_socket);
    close(server_socket);
    printf("[SERVER] Shut down.\n");
    return 0;
}
