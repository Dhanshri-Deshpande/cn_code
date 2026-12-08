
#include <stdio.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main()
{
    int s, c, i, p, error = 0;
    int code[22] = {0};
    int count;
    struct sockaddr_in addr;

    s = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(9000);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(s, (struct sockaddr *)&addr, sizeof(addr));

    listen(s, 5);

    printf("Server waiting...\n");

    c = accept(s, NULL, NULL);

    recv(c, code, sizeof(code), MSG_WAITALL);

    printf("\nReceived Hamming Code: ");

    for(i = 1; i <= 21; i++)
        printf("%d", code[i]);

    // Check parity bits
    for(p = 1; p <= 16; p = p * 2)
    {
        count = 0;

        for(i = 1; i <= 21; i++)
        {
            if(i & p)
                count += code[i];
        }

        if(count % 2 != 0)
            error += p;
    }

    // Check and correct error
    if(error == 0)
    {
        printf("\nNo error detected\n");
    }
    else
    {
        printf("\nError detected at position: %d\n", error);

        code[error] = !code[error];

        printf("Error corrected successfully\n");
    }

    // Display corrected data
    printf("\nCorrected 16-bit Data: ");

    for(i = 1; i <= 21; i++)
    {
        if(i == 1 || i == 2 || i == 4 ||
           i == 8 || i == 16)
            continue;

        printf("%d", code[i]);
    }

    printf("\n");

    close(c);
    close(s);

    return 0;
}
