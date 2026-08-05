 DAA 

LP10a

#include <stdio.h>
#include <stdlib.h>

long count = 0;

void warshall(int a[20][20], int n)
{
    int i, j, k;

    for(k = 0; k < n; k++)
    {
        for(i = 0; i < n; i++)
        {
            for(j = 0; j < n; j++)
            {
                count++;
                a[i][j] = a[i][j] || (a[i][k] && a[k][j]);
            }
        }
    }
}

void tester()
{
    int a[20][20], n;

    printf("\n===== WARSHALL TESTER =====\n");

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix:\n");

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            scanf("%d", &a[i][j]);
        }
    }

    count = 0;
    warshall(a, n);

    printf("\nTransitive Closure Matrix:\n");

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            printf("%d ", a[i][j]);
        }
        printf("\n");
    }

    printf("\nOperations = %ld\n", count);
}

void plotter()
{
    FILE *fp = fopen("warshall.txt", "w");

    for(int n = 2; n <= 20; n++)
    {
        int a[20][20];

        for(int i = 0; i < n; i++)
        {
            for(int j = 0; j < n; j++)
            {
                a[i][j] = rand() % 2;
            }
        }

        count = 0;
        warshall(a, n);

        fprintf(fp, "%d\t%ld\n", n, count);
    }

    fclose(fp);

    printf("warshall.txt generated successfully.\n");
}

int main()
{
    int ch;

    while(1)
    {
        printf("\n===== WARSHALL MENU =====\n");
        printf("1. Tester\n");
        printf("2. Plotter\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1: tester(); break;
            case 2: plotter(); break;
            case 3: exit(0);
            default: printf("Invalid Choice\n");
        }
    }
}

LP10b

#include <stdio.h>
#include <stdlib.h>

#define INF 999

long count = 0;

void floyd(int cost[20][20], int n)
{
    int i, j, k;

    for(k = 0; k < n; k++)
    {
        for(i = 0; i < n; i++)
        {
            for(j = 0; j < n; j++)
            {
                count++;

                if(cost[i][k] + cost[k][j] < cost[i][j])
                {
                    cost[i][j] = cost[i][k] + cost[k][j];
                }
            }
        }
    }
}

void tester()
{
    int cost[20][20], n;

    printf("\n===== FLOYD TESTER =====\n");

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter cost matrix:\n");

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            scanf("%d", &cost[i][j]);
        }
    }

    count = 0;
    floyd(cost, n);

    printf("\nAll Pair Shortest Path Matrix:\n");

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            printf("%d ", cost[i][j]);
        }
        printf("\n");
    }

    printf("\nOperations = %ld\n", count);
}

void plotter()
{
    FILE *fp = fopen("floyd.txt", "w");

    for(int n = 2; n <= 20; n++)
    {
        int cost[20][20];

        for(int i = 0; i < n; i++)
        {
            for(int j = 0; j < n; j++)
            {
                if(i == j)
                    cost[i][j] = 0;
                else
                    cost[i][j] = rand() % 20 + 1;
            }
        }

        count = 0;
        floyd(cost, n);

        fprintf(fp, "%d\t%ld\n", n, count);
    }

    fclose(fp);

    printf("floyd.txt generated successfully.\n");
}

int main()
{
    int ch;

    while(1)
    {
        printf("\n===== FLOYD MENU =====\n");
        printf("1. Tester\n");
        printf("2. Plotter\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1: tester(); break;
            case 2: plotter(); break;
            case 3: exit(0);
            default: printf("Invalid Choice\n");
        }
    }
}
