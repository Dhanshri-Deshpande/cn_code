
#include <stdio.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main()
{
    int s, n, Tt, Tp;
    int ws = 4;
    int i, j, ack;
    int total = 0;
    int timer;

    struct sockaddr_in addr;

    s = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(9000);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    connect(s, (struct sockaddr *)&addr, sizeof(addr));

    printf("Enter number of frames: ");
    scanf("%d", &n);

    printf("Enter Tt: ");
    scanf("%d", &Tt);

    printf("Enter Tp: ");
    scanf("%d", &Tp);

    send(s, &n, sizeof(n), 0);

    printf("\nSender Window\n");

    i = 0;

    while(i < n)
    {
        printf("\nWindow starts from Frame %d\n", i);

        for(j = i; j < i + ws && j < n; j++)
        {
            printf("\nSending Frame: %d", j);

            send(s, &j, sizeof(j), 0);

            timer = Tt + 2 * Tp;

            printf("\nTimer for Frame %d = %d", j, timer);

            total = total + Tt;
        }

        for(j = i; j < i + ws && j < n; j++)
        {
            recv(s, &ack, sizeof(ack), 0);

            printf("\nACK Received: %d", ack);

            i++;

            total = total + 2 * Tp;
        }

        printf("\nSender Window Updated\n");
    }

    printf("\nTotal Time = %d\n", total);

    close(s);

    return 0;
}
