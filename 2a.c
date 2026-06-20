#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int count;

// Linear Search
int linearSearch(int a[], int n, int key)
{
    count = 0;

    for (int i = 0; i < n; i++)
    {
        count++;
        if (a[i] == key)
            return i;
    }

    return -1;
}

// Tester
void tester()
{
    int n, key;

    printf("Enter array size: ");
    scanf("%d", &n);

    int a[n];

    printf("Enter array elements: ");
    for (int i = 0; i < n; i++)
        scanf("%d", &a[i]);

    printf("Enter key: ");
    scanf("%d", &key);

    int pos = linearSearch(a, n, key);

    if (pos == -1)
        printf("Key not found\n");
    else
        printf("Key found at index %d\n", pos);
}

// Plotter
void plotter()
{
    FILE *best = fopen("linearbest.txt", "w");
    FILE *avg = fopen("linearavg.txt", "w");
    FILE *worst = fopen("linearworst.txt", "w");

    srand(time(NULL));

    for (int n = 2; n <= 1024; n *= 2)
    {
        int a[n];

        // Best Case
        for (int i = 0; i < n; i++)
            a[i] = 1;

        linearSearch(a, n, 1);
        fprintf(best, "%d\t%d\n", n, count);

        // Average Case
        for (int i = 0; i < n; i++)
            a[i] = rand() % n;

        linearSearch(a, n, rand() % n);
        fprintf(avg, "%d\t%d\n", n, count);

        // Worst Case
        for (int i = 0; i < n; i++)
            a[i] = 0;

        linearSearch(a, n, 1);
        fprintf(worst, "%d\t%d\n", n, count);
    }

    fclose(best);
    fclose(avg);
    fclose(worst);

    printf("Files generated successfully.\n");
}

int main()
{
    int ch;

    printf("1. Tester\n2. Plotter\nEnter choice: ");
    scanf("%d", &ch);

    if (ch == 1)
        tester();
    else if (ch == 2)
        plotter();
    else
        printf("Invalid Choice\n");

    return 0;
}