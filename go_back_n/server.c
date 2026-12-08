
#include <stdio.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main()
{
    int s, c, n, i, frame;
    int ack;
    struct sockaddr_in addr;

    s = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(9000);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(s, (struct sockaddr *)&addr, sizeof(addr));

    listen(s, 5);

    printf("Waiting for client...\n");

    c = accept(s, NULL, NULL);

    recv(c, &n, sizeof(n), 0);

    printf("\nReceiver Window\n");

    i = 0;

    while(i < n)
    {
        recv(c, &frame, sizeof(frame), 0);

        printf("\nReceived Frame: %d", frame);

        ack = frame;

        send(c, &ack, sizeof(ack), 0);

        printf("\nACK Sent: %d\n", ack);

        i++;
    }

    printf("\nAll Frames Received Successfully\n");

    close(c);
    close(s);

    return 0;
}
