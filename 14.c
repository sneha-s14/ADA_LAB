#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int opcount = 0;

void prim(int cost[20][20], int n)
{
    int parent[20], key[20], visited[20];

    for (int i = 0; i < n; i++)
    {
        key[i] = INT_MAX;
        visited[i] = 0;
    }

    key[0] = 0;
    parent[0] = -1;

    for (int count = 0; count < n - 1; count++)
    {
        int min = INT_MAX, u;

        for (int v = 0; v < n; v++)
        {
            opcount++;
            if (!visited[v] && key[v] < min)
            {
                min = key[v];
                u = v;
            }
        }

        visited[u] = 1;

        for (int v = 0; v < n; v++)
        {
            opcount++;
            if (cost[u][v] && !visited[v] && cost[u][v] < key[v])
            {
                parent[v] = u;
                key[v] = cost[u][v];
            }
        }
    }

    int total = 0;
    printf("\nEdges in MST:\n");
    for (int i = 1; i < n; i++)
    {
        printf("%d - %d : %d\n", parent[i], i, cost[i][parent[i]]);
        total += cost[i][parent[i]];
    }
    printf("Total Cost = %d\n", total);
}

void tester()
{
    int n, cost[20][20];

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter cost adjacency matrix (0 if no edge):\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &cost[i][j]);

    opcount = 0;
    prim(cost, n);
    printf("Operation Count = %d\n", opcount);
}

void plotter()
{
    FILE *fp = fopen("prim.txt", "w");

    for (int n = 10; n <= 100; n += 10)
    {
        int cost[20][20];

        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (i == j)
                    cost[i][j] = 0;
                else
                    cost[i][j] = rand() % 50 + 1;
            }
        }

        opcount = 0;
        prim(cost, n);
        fprintf(fp, "%d\t%d\n", n, opcount);
    }

    fclose(fp);
    printf("Data stored in prim.txt\n");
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
