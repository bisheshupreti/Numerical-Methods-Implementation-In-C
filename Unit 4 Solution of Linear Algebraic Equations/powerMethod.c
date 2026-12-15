
#include <stdio.h>
#include <math.h>

#define MAX 10
#define EPS 0.00005
#define MAXITER 50

int main()
{
    int i, j, n, iter;
    double A[MAX][MAX], X[MAX], Y[MAX];
    double max, eigenvalue, error;

    printf("Enter the order of matrix: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX)
    {
        printf("Invalid matrix order.\n");
        return 1;
    }

    printf("Enter the matrix row by row:\n");

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
            scanf("%lf", &A[i][j]);
    }

    // Initial eigenvector
    for (i = 0; i < n; i++)
        X[i] = 1;

    // Power Iteration
    for (iter = 1; iter <= MAXITER; iter++)
    {
        // Matrix multiplication
        for (i = 0; i < n; i++)
        {
            Y[i] = 0;

            for (j = 0; j < n; j++)
                Y[i] += A[i][j] * X[j];
        }

        // Find maximum absolute value
        max = fabs(Y[0]);

        for (i = 1; i < n; i++)
        {
            if (fabs(Y[i]) > max)
                max = fabs(Y[i]);
        }

        if (max < EPS)
        {
            printf("Power Method failed.\n");
            return 1;
        }

        // Normalize eigenvector
        for (i = 0; i < n; i++)
            Y[i] /= max;

        // Calculate error
        error = 0;

        for (i = 0; i < n; i++)
        {
            if (fabs(Y[i] - X[i]) > error)
                error = fabs(Y[i] - X[i]);
        }

        // Update eigenvector
        for (i = 0; i < n; i++)
            X[i] = Y[i];

        eigenvalue = max;

        if (error < EPS)
            break;
    }

    printf("\nNumber of iterations performed = %d\n",
           (iter <= MAXITER) ? iter : MAXITER);

    if (iter <= MAXITER)
        printf("\nSolution converged.\n");
    else
        printf("\nMaximum iterations reached.\n");

    printf("\nDominant Eigenvalue = %.6lf\n", eigenvalue);

    printf("\nCorresponding Eigenvector:\n");

    for (i = 0; i < n; i++)
        printf("X%d = %.6lf\n", i + 1, X[i]);

    return 0;
}
