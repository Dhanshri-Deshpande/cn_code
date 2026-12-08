
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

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
    int s, i, m;
    char data[17], poly[10];
    char dividend[32], crc[10], code[32];

    struct sockaddr_in addr;

    s = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(9000);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    connect(s, (struct sockaddr *)&addr, sizeof(addr));

    printf("Enter 16-bit data: ");
    scanf("%16s", data);

    if(strlen(data) != 16)
    {
        printf("Enter exactly 16 bits\n");
        close(s);
        return 1;
    }

    for(i = 0; i < 16; i++)
    {
        if(data[i] != '0' && data[i] != '1')
        {
            printf("Invalid data\n");
            close(s);
            return 1;
        }
    }

    printf("Enter generator polynomial: ");
    scanf("%9s", poly);

    m = strlen(poly);

    if(m < 2 || m > 9 || poly[0] != '1' ||
       poly[m-1] != '1')
    {
        printf("Invalid polynomial\n");
        close(s);
        return 1;
    }

    for(i = 0; i < m; i++)
    {
        if(poly[i] != '0' && poly[i] != '1')
        {
            printf("Invalid polynomial\n");
            close(s);
            return 1;
        }
    }

    // Append zeros
    strcpy(dividend, data);

    for(i = 0; i < m-1; i++)
        strcat(dividend, "0");

    // Calculate CRC
    divide(dividend, poly, crc);

    // Generate transmitted code
    strcpy(code, data);
    strcat(code, crc);

    printf("\nCRC: %s", crc);
    printf("\nTransmitted Code: %s\n", code);

    // Send data, polynomial and code
    send(s, data, sizeof(data), 0);
    send(s, poly, sizeof(poly), 0);
    send(s, code, sizeof(code), 0);

    close(s);

    return 0;
}
