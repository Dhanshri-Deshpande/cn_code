
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main()
{
    int s, n;
    char filename[100];
    char buffer[1024];

    struct sockaddr_in server, client;
    socklen_t len = sizeof(client);

    FILE *fp;

    s = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(9000);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (struct sockaddr *)&server, sizeof(server));

    printf("Server waiting for file...\n");

    // Receive filename
    n = recvfrom(s, filename, sizeof(filename), 0,
                 (struct sockaddr *)&client, &len);

    filename[n] = '\0';

    printf("Receiving file: %s\n", filename);

    fp = fopen(filename, "wb");

    if(fp == NULL)
    {
        printf("Cannot create file\n");
        close(s);
        return 1;
    }

    // Receive file data
    while(1)
    {
        n = recvfrom(s, buffer, sizeof(buffer), 0,
                     (struct sockaddr *)&client, &len);

        if(n == 0)
            break;

        if(n == 3 && memcmp(buffer, "END", 3) == 0)
            break;

        fwrite(buffer, 1, n, fp);
    }

    fclose(fp);

    printf("File received successfully!\n");

    close(s);

    return 0;
}
