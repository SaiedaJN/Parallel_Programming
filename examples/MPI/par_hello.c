#include <stdio.h>
#include <string.h>
#include <mpi.h>

#define MAX_STRING 100

int main(void) {

    MPI_Init(NULL, NULL);

    int my_rank, comm_sz;

    MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);

    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);

    char greeting[100];
    sprintf(greeting,"Hello, world, I am process %d! There are %d of us in MPI_COMM_WORLD.\n", my_rank, comm_sz);

    if (my_rank != 0) {
        MPI_Send(greeting, strlen(greeting)+1, MPI_CHAR, 0, 0, MPI_COMM_WORLD);
    } else {
        printf("%s", greeting);
        for (int p=1; p<comm_sz; ++p) {
            MPI_Status status;
            MPI_Recv(greeting, 100, MPI_CHAR, MPI_ANY_SOURCE, 0, MPI_COMM_WORLD, &status);
            int count;
            MPI_Get_count(&status, MPI_CHAR, &count);
            printf("Received %d from process %d: %s", count, status.MPI_SOURCE, greeting);
        }
    }

    MPI_Finalize();

    return 0;
}