// FTP Server - gcc ftp_server.c -o ftp_server
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 2121
#define BUF 1024

int main() {
    int sfd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in s = {AF_INET, htons(PORT), INADDR_ANY};
    int opt = 1;
    setsockopt(sfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    bind(sfd, (struct sockaddr*)&s, sizeof(s));
    listen(sfd, 5);
    printf("FTP Server listening on port %d\n", PORT);

    while (1) {
        int cfd = accept(sfd, NULL, NULL);
        char cmd[BUF], filename[256];
        recv(cfd, cmd, BUF, 0);
        sscanf(cmd, "%*s %s", filename);

        if (strncmp(cmd, "PUT", 3) == 0) {
            FILE *fp = fopen(filename, "wb");
            char buf[BUF]; int n;
            while ((n = recv(cfd, buf, BUF, 0)) > 0) fwrite(buf, 1, n, fp);
            fclose(fp);
            printf("Received: %s\n", filename);

        } else if (strncmp(cmd, "GET", 3) == 0) {
            FILE *fp = fopen(filename, "rb");
            if (!fp) { send(cfd, "ERROR", 5, 0); }
            else {
                char buf[BUF]; int n;
                while ((n = fread(buf, 1, BUF, fp)) > 0) send(cfd, buf, n, 0);
                fclose(fp);
                printf("Sent: %s\n", filename);
            }
        }
        close(cfd);
    }
}
