
#include <stdio.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main()
{
    int s, ns;
    int n, ws = 4;
    int Tt, Tp;
    int i, ack;
    int total = 0;
    int timer[20];

    struct sockaddr_in addr;

    s = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(9000);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(s, (struct sockaddr *)&addr, sizeof(addr));

    listen(s, 5);

    printf("Waiting for client...\n");

    ns = accept(s, NULL, NULL);

    read(ns, &n, sizeof(n));
    read(ns, &Tt, sizeof(Tt));
    read(ns, &Tp, sizeof(Tp));

    printf("\n--- RECEIVER SIDE ---\n");

    printf("Total frames: %d\n", n);
    printf("Window size: %d\n", ws);

    for(i = 0; i < n; i++)
    {
        read(ns, &timer[i], sizeof(timer[i]));

        printf("\nFrame %d received", i);

        printf("\nTimer: %d", timer[i]);

        printf("\nACK sent for Frame %d", i);

        ack = i;
        write(ns, &ack, sizeof(ack));

        total = timer[i] + Tp;

        printf("\nReceiver total time: %d\n", total);
    }

    printf("\nAll frames received successfully.\n");

    close(ns);
    close(s);

    return 0;
}
