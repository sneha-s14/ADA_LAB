#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int count;

int binarySearch(int a[], int low, int high, int key)
{
    count++;
    if (low > high)
        return -1;

    int mid = (low + high) / 2;

    if (a[mid] == key)
        return mid;
    else if (key < a[mid])
        return binarySearch(a, low, mid - 1, key);
    else
        return binarySearch(a, mid + 1, high, key);
}

void tester()
{
    int n, key;

    printf("Enter array size: ");
    scanf("%d", &n);

    int a[n];

    printf("Enter sorted array elements: ");
    for (int i = 0; i < n; i++)
        scanf("%d", &a[i]);

    printf("Enter key: ");
    scanf("%d", &key);

    int pos = binarySearch(a, 0, n - 1, key);

    if (pos == -1)
        printf("Key not found\n");
    else
        printf("Key found at index %d\n", pos);
}

void plotter()
{
    FILE *best = fopen("binarybest.txt", "w");
    FILE *avg = fopen("binaryavg.txt", "w");
    FILE *worst = fopen("binaryworst.txt", "w");

    srand(time(NULL));

    for (int n = 2; n <= 1024; n *= 2)
    {
        int a[n];

        for (int i = 0; i < n; i++)
            a[i] = i;

        count = 0;
        binarySearch(a, 0, n - 1, a[(n - 1) / 2]);
        fprintf(best, "%d\t%d\n", n, count);

        count = 0;
        binarySearch(a, 0, n - 1, rand() % n);
        fprintf(avg, "%d\t%d\n", n, count);

        count = 0;
        binarySearch(a, 0, n - 1, -1);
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

    printf("1.Tester\n2.Plotter\nEnter choice: ");
    scanf("%d", &ch);

    if (ch == 1)
        tester();
    else if (ch == 2)
        plotter();
    else
        printf("Invalid Choice\n");

    return 0;
}