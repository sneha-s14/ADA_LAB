#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int count;

void bubbleSort(int a[], int n)
{
    count = 0;

    for (int i = 0; i < n - 1; i++)
    {
        int flag = 0;

        for (int j = 0; j < n - i - 1; j++)
        {
            count++;

            if (a[j] > a[j + 1])
            {
                int t = a[j];
                a[j] = a[j + 1];
                a[j + 1] = t;
                flag = 1;
            }
        }

        if (!flag)
            break;
    }
}

void insertionSort(int a[], int n)
{
    count = 0;

    for (int i = 1; i < n; i++)
    {
        int key = a[i];
        int j = i - 1;

        while (j >= 0 && ++count && a[j] > key)
        {
            a[j + 1] = a[j];
            j--;
        }

        a[j + 1] = key;
    }
}

void selectionSort(int a[], int n)
{
    count = 0;

    for (int i = 0; i < n - 1; i++)
    {
        int min = i;

        for (int j = i + 1; j < n; j++)
        {
            count++;

            if (a[j] < a[min])
                min = j;
        }

        int t = a[i];
        a[i] = a[min];
        a[min] = t;
    }
}

void generate(void (*sort)(int[], int), char *best, char *worst, char *avg)
{
    FILE *f1 = fopen(best, "w");
    FILE *f2 = fopen(worst, "w");
    FILE *f3 = fopen(avg, "w");

    for (int n = 10; n <= 30000;)
    {
        int *a = malloc(n * sizeof(int));

        for (int i = 0; i < n; i++)
            a[i] = i + 1;

        sort(a, n);
        fprintf(f1, "%d\t%d\n", n, count);

        for (int i = 0; i < n; i++)
            a[i] = n - i;

        sort(a, n);
        fprintf(f2, "%d\t%d\n", n, count);

        for (int i = 0; i < n; i++)
            a[i] = rand() % n;

        sort(a, n);
        fprintf(f3, "%d\t%d\n", n, count);

        free(a);

        if (n < 10000)
            n *= 10;
        else
            n += 10000;
    }

    fclose(f1);
    fclose(f2);
    fclose(f3);
}

void plotter()
{
    int ch;

    printf("1.Bubble\n2.Insertion\n3.Selection\n");
    scanf("%d", &ch);

    if (ch == 1)
        generate(bubbleSort, "Bubblebest.txt", "Bubbleworst.txt", "Bubbleavg.txt");
    else if (ch == 2)
        generate(insertionSort, "Insertionbest.txt", "Insertionworst.txt", "Insertionavg.txt");
    else if (ch == 3)
        generate(selectionSort, "Selectionbest.txt", "Selectionworst.txt", "Selectionavg.txt");
}

void tester()
{
    int n, ch;

    printf("Enter size: ");
    scanf("%d", &n);

    int a[n];

    printf("Enter elements: ");
    for (int i = 0; i < n; i++)
        scanf("%d", &a[i]);

    printf("1.Bubble\n2.Insertion\n3.Selection\n");
    scanf("%d", &ch);

    if (ch == 1)
        bubbleSort(a, n);
    else if (ch == 2)
        insertionSort(a, n);
    else if (ch == 3)
        selectionSort(a, n);

    printf("Sorted Array:\n");

    for (int i = 0; i < n; i++)
        printf("%d ", a[i]);
}

int main()
{
    int ch;

    printf("1.Tester\n2.Plotter\n");
    scanf("%d", &ch);

    if (ch == 1)
        tester();
    else if (ch == 2)
        plotter();
    else
        printf("Invalid Choice");

    return 0;
}