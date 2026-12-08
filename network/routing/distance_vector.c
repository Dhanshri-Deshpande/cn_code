
#include <stdio.h>

#define INF 999

int main()
{
    int n, cost[10][10];
    int dist[10][10], next[10][10];
    int i, j, k, count;

    printf("Enter number of routers: ");
    scanf("%d", &n);

    printf("Enter cost matrix (999 for no connection):\n");

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            scanf("%d", &cost[i][j]);

            dist[i][j] = cost[i][j];
            next[i][j] = j;
        }
    }

    // Bellman-Ford Distance Vector Algorithm

    count = 1;

    while(count != 0)
    {
        count = 0;

        for(i = 0; i < n; i++)
        {
            for(j = 0; j < n; j++)
            {
                for(k = 0; k < n; k++)
                {
                    if(dist[i][k] != INF && cost[k][j] != INF)
                    {
                        if(dist[i][k] + cost[k][j] < dist[i][j])
                        {
                            dist[i][j] = dist[i][k] + cost[k][j];

                            next[i][j] = k;

                            count++;
                        }
                    }
                }
            }
        }
    }

    // Display routing tables

    for(i = 0; i < n; i++)
    {
        printf("\nRouting Table for Router %d\n", i);

        printf("Destination\tCost\tNext Hop\n");

        for(j = 0; j < n; j++)
        {
            if(dist[i][j] == INF)
                printf("%d\t\tINF\t-\n", j);
            else
                printf("%d\t\t%d\t%d\n",
                       j, dist[i][j], next[i][j]);
        }
    }

    return 0;
}
