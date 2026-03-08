// TCP Client - gcc tcp_client.c -o tcp_client
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in s = {AF_INET, htons(9090)};
    inet_pton(AF_INET, "127.0.0.1", &s.sin_addr);

    printf("Sending SYN...\n");
    connect(sock, (struct sockaddr*)&s, sizeof(s)); // <-- handshake here
    printf("Received SYN-ACK. Sent ACK.\n");
    printf("Connection ESTABLISHED!\n");

    send(sock, "Hello from client!", 18, 0);
    char buf[100] = {0};
    recv(sock, buf, 100, 0);
    printf("Server replied: %s\n", buf);
    close(sock);
}
