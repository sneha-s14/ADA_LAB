0/1 KNAPSACK 

#include <stdio.h>
#include <stdlib.h>

long opcount = 0;

int max(int a,int b)
{
    return (a>b)?a:b;
}

int knapsack(int wt[],int val[],int n,int W)
{
    int dp[25][25];

    for(int i=0;i<=n;i++)
    {
        for(int j=0;j<=W;j++)
        {
            opcount++;

            if(i==0 || j==0)
                dp[i][j]=0;

            else if(wt[i-1]<=j)
                dp[i][j]=max(val[i-1]+dp[i-1][j-wt[i-1]],dp[i-1][j]);

            else
                dp[i][j]=dp[i-1][j];
        }
    }

    return dp[n][W];
}

void tester()
{
    int n,W,wt[20],val[20];

    printf("Enter number of items: ");
    scanf("%d",&n);

    printf("Enter weights:\n");
    for(int i=0;i<n;i++)
        scanf("%d",&wt[i]);

    printf("Enter profits:\n");
    for(int i=0;i<n;i++)
        scanf("%d",&val[i]);

    printf("Enter knapsack capacity: ");
    scanf("%d",&W);

    opcount=0;

    printf("Maximum Profit = %d\n",knapsack(wt,val,n,W));
    printf("Operation Count = %ld\n",opcount);
}

void plotter()
{
    FILE *fp=fopen("knapsack.txt","w");

    for(int n=2;n<=20;n++)
    {
        int wt[20],val[20];

        for(int i=0;i<n;i++)
        {
            wt[i]=rand()%10+1;
            val[i]=rand()%50+1;
        }

        opcount=0;
        knapsack(wt,val,n,20);

        fprintf(fp,"%d\t%ld\n",n,opcount);
    }

    fclose(fp);
}

int main()
{
    int ch;

    while(1)
    {
        printf("\n1.Tester\n2.Plotter\n3.Exit\n");
        scanf("%d",&ch);

        switch(ch)
        {
            case 1: tester(); break;
            case 2: plotter(); break;
            case 3: exit(0);
        }
    }
}






