
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main()
{
    int s, ns;
    char filename[100];
    char buffer[1024];
    int n;
    FILE *fp;

    struct sockaddr_in addr;

    s = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(9000);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(s, (struct sockaddr *)&addr, sizeof(addr));

    listen(s, 5);

    printf("Server waiting for client...\n");

    ns = accept(s, NULL, NULL);

    // Receive filename
    recv(ns, filename, sizeof(filename), 0);

    printf("Receiving file: %s\n", filename);

    fp = fopen(filename, "wb");

    if(fp == NULL)
    {
        printf("File cannot be created\n");
        close(ns);
        close(s);
        return 1;
    }

    // Receive file data
    while((n = recv(ns, buffer, sizeof(buffer), 0)) > 0)
    {
        fwrite(buffer, 1, n, fp);
    }

    fclose(fp);

    printf("File received successfully!\n");

    close(ns);
    close(s);

    return 0;
}
