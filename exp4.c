#include <stdio.h>
#include <omp.h>
#include <math.h>
int is_prime(int n)
{
    if (n < 2)
        return 0;
    for (int i = 2; i <= sqrt(n); i++)
        if (n % i == 0)
            return 0;
    return 1;
}
int main()
{
    int n;
    printf("Enter upper limit: ");
    scanf("%d", &n);
    double start = omp_get_wtime();
    for (int i = 2; i <= n; i++)
        if (is_prime(i))
            printf("%d ", i);
    double end = omp_get_wtime();
    printf("\nSerial Time: %f\n", end - start);
    start = omp_get_wtime();
    #pragma omp parallel for
    for (int i = 2; i <= n; i++)
    {
        if (is_prime(i))
            printf("%d ", i);
    }
    end = omp_get_wtime();
    printf("\nParallel Time: %f\n", end - start);
    return 0;
}
