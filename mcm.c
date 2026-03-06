#include <stdio.h>
#include <limits.h>

int split[50][50];

int mcmTabulation(int p[], int n)
{
    int m[50][50];
    int i, j, k, L, q;

    for (i = 1; i < n; i++)
        m[i][i] = 0;

    for (L = 2; L < n; L++)
    {
        for (i = 1; i < n - L + 1; i++)
        {
            j = i + L - 1;
            m[i][j] = INT_MAX;

            for (k = i; k < j; k++)
            {
                q = m[i][k] + m[k + 1][j] +
                    p[i - 1] * p[k] * p[j];

                if (q < m[i][j])
                {
                    m[i][j] = q;
                    split[i][j] = k;
                }
            }
        }
    }

    return m[1][n - 1];
}

void printOptimal(int i, int j)
{
    if (i == j)
        printf("A%d", i);
    else
    {
        printf("(");
        printOptimal(i, split[i][j]);
        printOptimal(split[i][j] + 1, j);
        printf(")");
    }
}

int main()
{
    int n;
    int p[50];

    printf("Enter number of matrices: ");
    scanf("%d", &n);

    printf("Enter the dimensions array(Size %d):\n", n + 1);
    for (int i = 0; i <= n; i++)
        scanf("%d", &p[i]);

    int result = mcmTabulation(p, n + 1);

    printf("Min Multiplication Cost: %d\n", result);
    printf("Optimal Parenthesis: ");
    printOptimal(1, n);

    return 0;
}