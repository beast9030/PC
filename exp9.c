#include <stdio.h>
#include <mpi.h>
int main(int argc, char *argv[])
{
    int rank, size, val;
    int sum, max, min, prod;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    val = rank + 1; // Each process has value: 1, 2, ..., n
    printf("Process %d has value %d\n", rank, val);
    // MPI_Reduce: result only at root
    MPI_Reduce(&val, &sum, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);
    MPI_Reduce(&val, &max, 1, MPI_INT, MPI_MAX, 0, MPI_COMM_WORLD);
    MPI_Reduce(&val, &min, 1, MPI_INT, MPI_MIN, 0, MPI_COMM_WORLD);
    MPI_Reduce(&val, &prod, 1, MPI_INT, MPI_PROD, 0, MPI_COMM_WORLD);
    if (rank == 0)
    {
        printf("\n[Using MPI_Reduce at Root Process]\n");
        printf("Sum = %d\n", sum);
        printf("Max = %d\n", max);
        printf("Min = %d\n", min);
        printf("Product = %d\n", prod);
    }
    // MPI_Allreduce: result available to all processes
    MPI_Allreduce(&val, &sum, 1, MPI_INT, MPI_SUM, MPI_COMM_WORLD);
    MPI_Allreduce(&val, &max, 1, MPI_INT, MPI_MAX, MPI_COMM_WORLD);
    MPI_Allreduce(&val, &min, 1, MPI_INT, MPI_MIN, MPI_COMM_WORLD);
    MPI_Allreduce(&val, &prod, 1, MPI_INT, MPI_PROD, MPI_COMM_WORLD);
    printf("\nProcess %d - [Using MPI_Allreduce]: Sum=%d Max=%d Min=%d Product=%d\n", rank, sum, max, min, prod);
    MPI_Finalize();
    return 0;
}
