#include <stdio.h>
#include <limits.h>

int count;

// Euclid Method
int gcdEuclid(int a, int b)
{
    count = 0;
    while (b)
    {
        int t = a % b;
        a = b;
        b = t;
        count++;
    }
    return a;
}

// Consecutive Integer Check
int gcdConsecutive(int a, int b)
{
    count = 0;
    int min = (a < b) ? a : b;

    for (int i = min; i >= 1; i--)
    {
        count++;
        if (a % i == 0 && b % i == 0)
            return i;
    }
    return 1;
}

// Repeated Subtraction
int gcdSubtraction(int a, int b)
{
    count = 0;

    while (a != b)
    {
        count++;
        if (a > b)
            a -= b;
        else
            b -= a;
    }
    return a;
}

// Tester
void tester()
{
    int a, b;

    printf("Enter two numbers: ");
    scanf("%d%d", &a, &b);

    printf("Euclid GCD = %d\n", gcdEuclid(a, b));
    printf("Consecutive GCD = %d\n", gcdConsecutive(a, b));
    printf("Subtraction GCD = %d\n", gcdSubtraction(a, b));
}

// Generic Plot Function
void generate(int (*gcd)(int, int), char *bestFile, char *worstFile)
{
    FILE *best = fopen(bestFile, "w");
    FILE *worst = fopen(worstFile, "w");

    for (int n = 10; n <= 100; n += 10)
    {
        int min = INT_MAX, max = INT_MIN;

        for (int i = 2; i <= n; i++)
        {
            for (int j = 2; j <= n; j++)
            {
                gcd(i, j);

                if (count < min) min = count;
                if (count > max) max = count;
            }
        }

        fprintf(best, "%d\t%d\n", n, min);
        fprintf(worst, "%d\t%d\n", n, max);
    }

    fclose(best);
    fclose(worst);
}

// Plotter
void plotter()
{
    generate(gcdEuclid, "euclidBest.txt", "euclidWorst.txt");
    generate(gcdConsecutive, "consecBest.txt", "consecWorst.txt");
    generate(gcdSubtraction, "modifiedBest.txt", "modifiedWorst.txt");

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
        printf("Invalid choice");

    return 0;
}