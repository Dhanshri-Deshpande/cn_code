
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

    struct sockaddr_in server;

    FILE *fp;

    s = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(9000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    printf("Enter filename: ");
    scanf("%99s", filename);

    fp = fopen(filename, "rb");

    if(fp == NULL)
    {
        printf("File not found\n");
        close(s);
        return 1;
    }

    // Send filename
    sendto(s, filename, strlen(filename) + 1, 0,
           (struct sockaddr *)&server, sizeof(server));

    // Send file data
    while((n = fread(buffer, 1, sizeof(buffer), fp)) > 0)
    {
        sendto(s, buffer, n, 0,
               (struct sockaddr *)&server, sizeof(server));
    }

    // Send end message
    sendto(s, "END", 3, 0,
           (struct sockaddr *)&server, sizeof(server));

    printf("File sent successfully!\n");

    fclose(fp);
    close(s);

    return 0;
}
