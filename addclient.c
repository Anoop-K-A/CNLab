#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

int main() {
    // 1. Create a UDP socket
    int network_socket = socket(AF_INET, SOCK_DGRAM, 0);

    // 2. Specify the address for the server
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(9002);
    server_address.sin_addr.s_addr = INADDR_ANY;

    int numbers[2] ; // Numbers to sum
    int result;

    printf("Enter the numbers:");
    scanf("%d%d",&numbers[0],&numbers[1]);

    // 3. Send numbers to the server
    sendto(network_socket, numbers, sizeof(numbers), 0, (struct sockaddr*) &server_address, sizeof(server_address));
    printf("Sent numbers: %d, %d\n", numbers[0], numbers[1]);

    // 4. Receive the sum back
    recvfrom(network_socket, &result, sizeof(result), 0, NULL, NULL);
    printf("The server sent the sum: %d\n", result);

    close(network_socket);
    return 0;
}