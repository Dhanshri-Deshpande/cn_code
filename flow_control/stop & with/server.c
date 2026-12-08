#include <stdio.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main()
{
    int s, c;
    int frames, TT, TP;
    int frame, ack;
    int received[100] = {0};
    int total_received = 0;
    int total_time = 0;

    struct sockaddr_in addr;

    s = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(9000);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(s, (struct sockaddr *)&addr, sizeof(addr));

    listen(s, 5);

    printf("Waiting for sender...\n");

    c = accept(s, NULL, NULL);

    // Receive parameters
    recv(c, &frames, sizeof(int), MSG_WAITALL);
    recv(c, &TT, sizeof(int), MSG_WAITALL);
    recv(c, &TP, sizeof(int), MSG_WAITALL);

    printf("\nSTOP AND WAIT ARQ - RECEIVER\n");
    printf("===========================\n");

    printf("Number of Frames = %d\n", frames);
    printf("TT = %d ms\n", TT);
    printf("TP = %d ms\n", TP);

    while(1)
    {
        if(recv(c, &frame, sizeof(int), MSG_WAITALL)
           != sizeof(int))
        {
            break;
        }

        if(frame == -1)
            break;

        printf("\nReceived Frame: F%d\n", frame);

        if(frame >= 1 && frame <= frames)
        {
            if(!received[frame])
            {
                received[frame] = 1;
                total_received++;

                printf("Frame F%d accepted\n", frame);
            }
            else
            {
                printf("Duplicate Frame F%d\n", frame);
            }

            ack = frame;

            usleep(TP * 1000);

            send(c, &ack, sizeof(int), 0);

            printf("ACK %d sent\n", ack);

            total_time += 2 * TP;
        }

        printf("Received Frames: ");

        for(int i = 1; i <= frames; i++)
        {
            if(received[i])
                printf("F%d ", i);
        }

        printf("\nReceiver Total Time: %d ms\n",
               total_time);
    }

    printf("\nAll frames received successfully!\n");
    printf("Total Frames Received = %d\n", total_received);
    printf("FINAL RECEIVER TIME = %d ms\n", total_time);

    close(c);
    close(s);

    return 0;
}