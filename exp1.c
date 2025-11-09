#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <time.h>
#include <string.h>
void merge(int arr[], int l, int m, int r)
{
    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;
    int L[n1], R[n2];
    for (i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];
    i = 0;
    j = 0;
    k = l;
    while (i < n1 && j < n2)
        arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    while (i < n1)
        arr[k++] = L[i++];
    while (j < n2)
        arr[k++] = R[j++];
}
void mergesort(int arr[], int l, int r)
{
    if (l < r)
    {
        int m = (l + r) / 2;
        mergesort(arr, l, m);
        mergesort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}
void parallel_mergesort(int arr[], int l, int r)
{
    if (l < r)
    {
        int m = (l + r) / 2;
        #pragma omp parallel sections
        {
            #pragma omp section
            parallel_mergesort(arr, l, m);
            #pragma omp section
            parallel_mergesort(arr, m + 1, r);
        }
        merge(arr, l, m, r);
    }
}
int main()
{
    int n = 100000;
    int *arr = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++)
        arr[i] = rand() % 1000;
    int *copy = malloc(n * sizeof(int));
    memcpy(copy, arr, n * sizeof(int));
    double start, end;
    start = omp_get_wtime();
    mergesort(arr, 0, n - 1);
    end = omp_get_wtime();
    printf("Sequential Time: %f\n", end - start);
    memcpy(arr, copy, n * sizeof(int));
    start = omp_get_wtime();
    parallel_mergesort(arr, 0, n - 1);
    end = omp_get_wtime();
    printf("Parallel Time: %f\n", end - start);
    free(arr);
    free(copy);
    return 0;
}