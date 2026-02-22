#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

int main() {
    // 1. Create a UDP socket (SOCK_DGRAM)
    int server_socket = socket(AF_INET, SOCK_DGRAM, 0);

    // 2. Define the server address
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(9002);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // 3. Bind the socket
    bind(server_socket, (struct sockaddr*) &server_address, sizeof(server_address));

    int data[2]; // Array to store two numbers
    struct sockaddr_in client_address;
    socklen_t client_len = sizeof(client_address);

    printf("UDP Server listening for numbers...\n");

    // 4. Receive numbers from client
    recvfrom(server_socket, data, sizeof(data), 0, (struct sockaddr*) &client_address, &client_len);

    int sum = data[0] + data[1];
    printf("Received: %d and %d. Sum: %d\n", data[0], data[1], sum);

    // 5. Send the result back to the client
    sendto(server_socket, &sum, sizeof(sum), 0, (struct sockaddr*) &client_address, client_len);

    close(server_socket);
    return 0;
}