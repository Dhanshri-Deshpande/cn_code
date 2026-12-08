
#include <stdio.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main()
{
    int s, i, j, p;
    int data[16], code[22] = {0};
    struct sockaddr_in addr;

    s = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(9000);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    connect(s, (struct sockaddr *)&addr, sizeof(addr));

    printf("Enter 16 bits (0 or 1):\n");

    for(i = 0; i < 16; i++)
        scanf("%d", &data[i]);

    // Insert data bits
    j = 0;

    for(i = 1; i <= 21; i++)
    {
        if(i == 1 || i == 2 || i == 4 ||
           i == 8 || i == 16)
            continue;

        code[i] = data[j++];
    }

    // Calculate parity bits
    for(p = 1; p <= 16; p = p * 2)
    {
        int count = 0;

        for(i = 1; i <= 21; i++)
        {
            if((i & p) && i != p)
                count += code[i];
        }

        code[p] = count % 2;
    }

    printf("\nHamming Code: ");

    for(i = 1; i <= 21; i++)
        printf("%d", code[i]);

    // Send code to server
    send(s, code, sizeof(code), 0);

    close(s);

    return 0;
}
