
#include <stdio.h>

#define MAX 10

int main()
{
    int i, j, k, n;
    double A[MAX][MAX], L[MAX][MAX] = {0};
    double U[MAX][MAX] = {0};
    double sum;

    printf("Enter the order of matrix: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX)
    {
        printf("Invalid matrix order.\n");
        return 1;
    }

    printf("Enter the elements of matrix:\n");

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            scanf("%lf", &A[i][j]);
        }
    }

    // LU Factorization using Doolittle's Method

    for (i = 0; i < n; i++)
    {
        // Calculate Upper Triangular Matrix U
        for (j = i; j < n; j++)
        {
            sum = 0;

            for (k = 0; k < i; k++)
                sum += L[i][k] * U[k][j];

            U[i][j] = A[i][j] - sum;
        }

        // Calculate Lower Triangular Matrix L
        for (j = i; j < n; j++)
        {
            if (i == j)
                L[j][i] = 1;
            else
            {
                sum = 0;

                for (k = 0; k < i; k++)
                    sum += L[j][k] * U[k][i];

                if (U[i][i] == 0)
                {
                    printf("LU Factorization not possible.\n");
                    return 1;
                }

                L[j][i] = (A[j][i] - sum) / U[i][i];
            }
        }
    }

    // Display Lower Triangular Matrix L
    printf("\nLower Triangular Matrix L:\n");

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
            printf("%10.4lf", L[i][j]);

        printf("\n");
    }

    // Display Upper Triangular Matrix U
    printf("\nUpper Triangular Matrix U:\n");

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
            printf("%10.4lf", U[i][j]);

        printf("\n");
    }

    return 0;
}
