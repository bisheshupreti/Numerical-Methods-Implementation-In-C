
#include <stdio.h>
#include <math.h>

#define MAX 50
#define E 0.0001

// Function on the right-hand side of Poisson's equation
double F(double x, double y)
{
    return 2 * x * x * y * y;
}

int main()
{
    int i, j, n, m, iteration = 0;
    double a, b, c, d, h;
    double x, y, error, old;

    double U[MAX][MAX] = {0};

    // Input domain limits
    printf("Enter domain limits (a b c d): ");
    scanf("%lf %lf %lf %lf", &a, &b, &c, &d);

    // Input step size
    printf("Enter step size h: ");
    scanf("%lf", &h);

    if (h <= 0 || b <= a || d <= c)
    {
        printf("Invalid domain or step size.\n");
        return 1;
    }

    n = (int)((b - a) / h + 0.5);
    m = (int)((d - c) / h + 0.5);

    if (n < 1 || m < 1 ||
        fabs(a + n * h - b) > E ||
        fabs(c + m * h - d) > E ||
        n + 1 >= MAX || m + 1 >= MAX)
    {
        printf("Invalid step size for the given domain.\n");
        return 1;
    }

    // Input boundary values
    printf("\nEnter bottom boundary values:\n");
    for (i = 0; i <= n; i++)
        scanf("%lf", &U[0][i]);

    printf("\nEnter top boundary values:\n");
    for (i = 0; i <= n; i++)
        scanf("%lf", &U[m][i]);

    printf("\nEnter left boundary values (excluding corners):\n");
    for (j = 1; j < m; j++)
        scanf("%lf", &U[j][0]);

    printf("\nEnter right boundary values (excluding corners):\n");
    for (j = 1; j < m; j++)
        scanf("%lf", &U[j][n]);

    // Gauss-Seidel iteration
    do
    {
        error = 0;

        for (j = 1; j < m; j++)
        {
            for (i = 1; i < n; i++)
            {
                old = U[j][i];

                x = a + i * h;
                y = c + j * h;

                // Correct finite-difference formula for Laplacian U = F(x,y)
                U[j][i] = 0.25 * (U[j][i + 1] +
                                  U[j][i - 1] +
                                  U[j + 1][i] +
                                  U[j - 1][i] -
                                  h * h * F(x, y));

                if (fabs(U[j][i] - old) > error)
                    error = fabs(U[j][i] - old);
            }
        }

        iteration++;

    } while (error > E && iteration < 10000);

    // Display results
    printf("\nNumber of iterations performed = %d\n", iteration);

    if (iteration >= 10000)
        printf("Solution did not converge.\n");
    else
        printf("Solution converged.\n");

    printf("\nSolution Matrix:\n");

    // Display from top to bottom
    for (j = m; j >= 0; j--)
    {
        for (i = 0; i <= n; i++)
            printf("%10.4lf", U[j][i]);

        printf("\n");
    }

    return 0;
}
