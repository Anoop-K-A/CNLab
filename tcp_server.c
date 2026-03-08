// TCP Server - gcc tcp_server.c -o tcp_server
// Wireshark filter: tcp.port == 9090  | Interface: lo (loopback)
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sfd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in s = {AF_INET, htons(9090), INADDR_ANY};
    int opt = 1;
    setsockopt(sfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    bind(sfd, (struct sockaddr*)&s, sizeof(s));
    listen(sfd, 1);
    printf("Server LISTENING on port 9090...\n");

    int cfd = accept(sfd, NULL, NULL);  // <-- 3-way handshake happens here
    printf("3-Way Handshake Complete! Connection ESTABLISHED.\n");
    printf("  Step 1: Received SYN from client\n");
    printf("  Step 2: Sent SYN-ACK to client\n");
    printf("  Step 3: Received ACK from client\n");

    char buf[100] = {0};
    recv(cfd, buf, 100, 0);
    printf("Data received: %s\n", buf);
    send(cfd, "Hello from server!", 18, 0);
    close(cfd); close(sfd);
}
