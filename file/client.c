
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main()
{
    int s, n;
    char filename[100];
    char buffer[1024];
    FILE *fp;

    struct sockaddr_in addr;

    s = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(9000);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (struct sockaddr *)&addr, sizeof(addr));

    printf("Enter file name: ");
    scanf("%99s", filename);

    fp = fopen(filename, "rb");

    if(fp == NULL)
    {
        printf("File not found\n");
        close(s);
        return 1;
    }

    // Send filename
    send(s, filename, strlen(filename) + 1, 0);

    // Send file data
    while((n = fread(buffer, 1, sizeof(buffer), fp)) > 0)
    {
        send(s, buffer, n, 0);
    }

    printf("File sent successfully!\n");

    fclose(fp);
    close(s);

    return 0;
}
