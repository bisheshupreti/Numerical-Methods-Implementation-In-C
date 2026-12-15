
#include <stdio.h>
#include <math.h>

#define MAX 10
#define EPS 0.00005
#define MAXITER 50

int main()
{
    int i, j, n, iter;
    double A[MAX][MAX + 1];
    double X[MAX] = {0}, oldX[MAX];
    double sum, error;

    printf("Enter the order of matrix: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX)
    {
        printf("Invalid matrix order.\n");
        return 1;
    }

    printf("Enter the augmented matrix row by row:\n");

    for (i = 0; i < n; i++)
    {
        for (j = 0; j <= n; j++)
        {
            scanf("%lf", &A[i][j]);
        }
    }

    // Check diagonal elements
    for (i = 0; i < n; i++)
    {
        if (fabs(A[i][i]) < EPS)
        {
            printf("Diagonal element cannot be zero.\n");
            return 1;
        }
    }

    // Jacobi Iteration
    for (iter = 1; iter <= MAXITER; iter++)
    {
        for (i = 0; i < n; i++)
            oldX[i] = X[i];

        for (i = 0; i < n; i++)
        {
            sum = A[i][n];

            for (j = 0; j < n; j++)
            {
                if (j != i)
                    sum -= A[i][j] * oldX[j];
            }

            X[i] = sum / A[i][i];
        }

        error = 0;

        for (i = 0; i < n; i++)
        {
            if (fabs(X[i] - oldX[i]) > error)
                error = fabs(X[i] - oldX[i]);
        }

        if (error < EPS)
            break;
    }

    printf("\nNumber of iterations performed = %d\n",
           (iter <= MAXITER) ? iter : MAXITER);

    if (iter <= MAXITER)
        printf("\nSolution converged.\n");
    else
        printf("\nMaximum iterations reached. Solution may not have converged.\n");

    printf("\nFinal Solution:\n");

    for (i = 0; i < n; i++)
        printf("X%d = %.6lf\n", i + 1, X[i]);

    return 0;
}
