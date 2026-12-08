
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

void divide(char bits[], char poly[], char rem[])
{
    char temp[32];
    int i, j;
    int n = strlen(bits);
    int m = strlen(poly);

    strcpy(temp, bits);

    for(i = 0; i <= n-m; i++)
    {
        if(temp[i] == '1')
        {
            for(j = 0; j < m; j++)
            {
                if(temp[i+j] == poly[j])
                    temp[i+j] = '0';
                else
                    temp[i+j] = '1';
            }
        }
    }

    for(i = 0; i < m-1; i++)
        rem[i] = temp[n-m+1+i];

    rem[m-1] = '\0';
}

int main()
{
    int s, c, i, m, error = 0;
    char data[17], poly[10];
    char code[32], rem[10];

    struct sockaddr_in addr;

    s = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(9000);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(s, (struct sockaddr *)&addr, sizeof(addr));

    listen(s, 5);

    printf("Server waiting...\n");

    c = accept(s, NULL, NULL);

    // Receive data, polynomial and code
    recv(c, data, sizeof(data), MSG_WAITALL);
    recv(c, poly, sizeof(poly), MSG_WAITALL);
    recv(c, code, sizeof(code), MSG_WAITALL);

    m = strlen(poly);

    printf("\nReceived Data: %s", data);
    printf("\nGenerator Polynomial: %s", poly);
    printf("\nReceived Code: %s\n", code);

    // Check CRC
    divide(code, poly, rem);

    printf("Remainder: %s\n", rem);

    for(i = 0; i < m-1; i++)
    {
        if(rem[i] != '0')
            error = 1;
    }

    if(error == 0)
        printf("No error detected\n");
    else
        printf("Error detected\n");

    close(c);
    close(s);

    return 0;
}
