#include <stdio.h>
#include <math.h>

#define MAX 10
#define MAXITER 50
#define EPS 0.00005

int main()
{
    int i, j, n, iter;
    double A[MAX][MAX + 1];
    double X[MAX] = {0};
    double oldX[MAX], sum, error;

    printf("Enter the number of variables: ");
    scanf("%d", &n);

    printf("Enter the augmented coefficient matrix:\n");

    for (i = 0; i < n; i++)
    {
        for (j = 0; j <= n; j++)
        {
            if (j == n)
                printf("b[%d] = ", i + 1);
            else
                printf("a[%d][%d] = ", i + 1, j + 1);

            scanf("%lf", &A[i][j]);
        }
    }
    
    // Check diagonal elements
    for (i = 0; i < n; i++)
    {
        if (fabs(A[i][i]) < EPS)
        {
            printf("Error: Diagonal element is approximately zero.\n");
            return 1;
        }
    }

    printf("\nIteration\t");

    for (i = 0; i < n; i++)
        printf("X%d\t\t", i + 1);

    printf("\n");

    for (iter = 1; iter <=MAXITER; iter++)
    {
        // Save previous values
        for (i = 0; i < n; i++)
            oldX[i] = X[i];

        // Gauss-Seidel Iteration
        for (i = 0; i < n; i++)
        {
            sum = A[i][n];

            for (j = 0; j < n; j++)
            {
                if (j != i)
                    sum -= A[i][j] * X[j];
            }

            X[i] = sum / A[i][i];
        }

        printf("%d\t\t", iter);

        for (i = 0; i < n; i++)
            printf("%.6lf\t", X[i]);

        printf("\n");

        // Convergence check
        error = 0;

        for (i = 0; i < n; i++)
        {
            if (fabs(X[i] - oldX[i]) > error)
                error = fabs(X[i] - oldX[i]);
        }

        if (error < EPS)
        {
            printf("\nSolution converged.\n");
            break;
        }
    }

    printf("\nFinal Solution:\n");

    for (i = 0; i < n; i++)
    {
        printf("X%d = %.6lf\n", i + 1, X[i]);
    }

    return 0;
}