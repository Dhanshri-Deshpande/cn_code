
#include <stdio.h>

#define INF 999

int main()
{
    int n, cost[10][10];
    int dist[10], visited[10], parent[10];
    int i, j, k, min, u, src;

    printf("Enter number of routers: ");
    scanf("%d", &n);

    printf("Enter cost matrix:\n");

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            scanf("%d", &cost[i][j]);
        }
    }

    printf("Enter source router: ");
    scanf("%d", &src);

    for(i = 0; i < n; i++)
    {
        dist[i] = cost[src][i];
        visited[i] = 0;
        parent[i] = src;
    }

    dist[src] = 0;
    visited[src] = 1;
    parent[src] = -1;

    for(k = 1; k < n; k++)
    {
        min = INF;
        u = -1;

        for(i = 0; i < n; i++)
        {
            if(!visited[i] && dist[i] < min)
            {
                min = dist[i];
                u = i;
            }
        }

        if(u == -1)
            break;

        visited[u] = 1;

        for(j = 0; j < n; j++)
        {
            if(!visited[j] && cost[u][j] != INF)
            {
                if(dist[u] + cost[u][j] < dist[j])
                {
                    dist[j] = dist[u] + cost[u][j];
                    parent[j] = u;
                }
            }
        }
    }

    printf("\nDestination\tCost\tPath\n");

    for(i = 0; i < n; i++)
    {
        printf("%d\t\t", i);

        if(dist[i] == INF)
        {
            printf("INF\tNo path\n");
        }
        else
        {
            printf("%d\t", dist[i]);

            int path[10], count = 0;
            int temp = i;

            while(temp != -1)
            {
                path[count++] = temp;
                temp = parent[temp];
            }

            for(j = count - 1; j >= 0; j--)
            {
                printf("%d", path[j]);

                if(j > 0)
                    printf(" -> ");
            }

            printf("\n");
        }
    }

    return 0;
}
