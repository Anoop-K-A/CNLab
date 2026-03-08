// FTP Client - gcc ftp_client.c -o ftp_client
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 2121
#define BUF 1024

int main() {
    char cmd[BUF], filename[256];
    printf("Commands: PUT <file> | GET <file>\nftp> ");

    while (fgets(cmd, BUF, stdin)) {
        cmd[strcspn(cmd, "\n")] = 0;
        sscanf(cmd, "%*s %s", filename);

        int sock = socket(AF_INET, SOCK_STREAM, 0);
        struct sockaddr_in s = {AF_INET, htons(PORT)};
        inet_pton(AF_INET, "127.0.0.1", &s.sin_addr);
        connect(sock, (struct sockaddr*)&s, sizeof(s));
        send(sock, cmd, strlen(cmd), 0);
        sleep(1);

        if (strncmp(cmd, "PUT", 3) == 0) {
            FILE *fp = fopen(filename, "rb");
            char buf[BUF]; int n;
            while ((n = fread(buf, 1, BUF, fp)) > 0) send(sock, buf, n, 0);
            fclose(fp);
            printf("Uploaded: %s\n", filename);

        } else if (strncmp(cmd, "GET", 3) == 0) {
            char out[300]; snprintf(out, sizeof(out), "got_%s", filename);
            FILE *fp = fopen(out, "wb");
            char buf[BUF]; int n;
            while ((n = recv(sock, buf, BUF, 0)) > 0) fwrite(buf, 1, n, fp);
            fclose(fp);
            printf("Downloaded as: %s\n", out);
        }
        close(sock);
        printf("ftp> ");
    }
}
