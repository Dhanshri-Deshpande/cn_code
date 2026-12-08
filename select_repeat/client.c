
#include <stdio.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
    int s;
    int n, ws = 4;
    int Tt, Tp;
    int i, ack;
    int timer[20];
    int total = 0;

    struct sockaddr_in addr;

    s = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(9000);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    connect(s, (struct sockaddr *)&addr, sizeof(addr));

    printf("Enter number of frames: ");
    scanf("%d", &n);

    printf("Enter transmission time (Tt): ");
    scanf("%d", &Tt);

    printf("Enter propagation time (Tp): ");
    scanf("%d", &Tp);

    write(s, &n, sizeof(n));
    write(s, &Tt, sizeof(Tt));
    write(s, &Tp, sizeof(Tp));

    printf("\n--- SENDER SIDE ---\n");

    printf("Window size: %d\n", ws);

    for(i = 0; i < n; i++)
    {
        timer[i] = Tt + Tp;

        printf("\nSending Frame %d", i);

        printf("\nTimer: %d", timer[i]);

        write(s, &timer[i], sizeof(timer[i]));

        read(s, &ack, sizeof(ack));

        if(ack == i)
        {
            printf("\nACK received for Frame %d", ack);

            total = total + Tt + 2 * Tp;

            printf("\nSender total time: %d\n", total);
        }
    }

    printf("\nAll frames sent successfully.\n");

    close(s);

    return 0;
}
