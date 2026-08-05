#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define INF 999

long opcount = 0;

void dijkstra(int cost[20][20], int n, int src)
{
    int dist[20], visited[20];

    for (int i = 0; i < n; i++)
    {
        dist[i] = INF;
        visited[i] = 0;
    }

    dist[src] = 0;

    for (int count = 0; count < n - 1; count++)
    {
        int min = INF, u = -1;

        for (int i = 0; i < n; i++)
        {
            opcount++;
            if (!visited[i] && dist[i] < min)
            {
                min = dist[i];
                u = i;
            }
        }

        if (u == -1)
            break;

        visited[u] = 1;

        for (int v = 0; v < n; v++)
        {
            opcount++;
            if (!visited[v] &&
                cost[u][v] != INF &&
                dist[u] + cost[u][v] < dist[v])
            {
                dist[v] = dist[u] + cost[u][v];
            }
        }
    }

    printf("\nShortest distances from vertex %d:\n", src);

    for (int i = 0; i < n; i++)
        printf("%d --> %d = %d\n", src, i, dist[i]);
}

void tester()
{
    int cost[20][20], n, src;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter cost matrix (999 for no edge):\n");

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &cost[i][j]);

    printf("Enter source vertex: ");
    scanf("%d", &src);

    opcount = 0;
    dijkstra(cost, n, src);

    printf("Operation Count = %ld\n", opcount);
}

void plotter()
{
    FILE *fp = fopen("dijkstra.txt", "w");

    for (int n = 2; n <= 20; n++)
    {
        int cost[20][20];

        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (i == j)
                    cost[i][j] = 0;
                else
                    cost[i][j] = rand() % 20 + 1;
            }
        }

        opcount = 0;
        dijkstra(cost, n, 0);

        fprintf(fp, "%d\t%ld\n", n, opcount);
    }

    fclose(fp);
    printf("dijkstra.txt generated successfully.\n");
}

int main()
{
    int ch;

    while (1)
    {
        printf("\n1.Tester\n2.Plotter\n3.Exit\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
        case 1:
            tester();
            break;

        case 2:
            plotter();
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid Choice\n");
        }
    }
}
