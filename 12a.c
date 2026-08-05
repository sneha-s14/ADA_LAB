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

