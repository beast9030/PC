#include<stdio.h>
#include<mpi.h>
int main(int argc, char *argv[])
{
    int rank, size;
    int data[4], recv;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    if (rank == 0)
    {
        data[0] = 10;
        data[1] = 20;
        data[2] = 30;
        data[3] = 40;
        printf("Root process has array: ");
        for (int i = 0; i < 4; i++)
            printf("%d ", data[i]);
        printf("\n");
    }
    MPI_Scatter(data, 1, MPI_INT, &recv, 1, MPI_INT, 0, MPI_COMM_WORLD);
    printf("Process %d received %d\n", rank, recv);
    recv = recv * 2;
    MPI_Gather(&recv, 1, MPI_INT, data, 1, MPI_INT, 0, MPI_COMM_WORLD);
    if (rank == 0)
    {
        printf("Root process gathered array: ");
        for (int i = 0; i < 4; i++)
            printf("%d ", data[i]);
        printf("\n");
    }
    MPI_Finalize();
    return 0;
}
