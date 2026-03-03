#include <stdio.h>
#include <string.h>
#include <mpi.h>

int main(int argc, char *argv[]) {
    
    MPI_Comm comm = MPI_COMM_WORLD;

    MPI_Init(&argc, &argv);

    int my_rank;
    int comm_sz;
    MPI_Comm_rank(comm, &my_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);

    char greeting[100];
    
    if (my_rank != 0) {
        sprintf(greeting, "Hello from process %d of %d\n", my_rank, comm_sz);
        MPI_Send(greeting, strlen(greeting)+1, MPI_CHAR, 0, 0, MPI_COMM_WORLD);
    } else {
        printf("Hello from process %d of %d\n", my_rank, comm_sz);
        for (int i=1; i<comm_sz; i++) {
            MPI_Recv(greeting, 100, MPI_CHAR, i, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);  
            printf("%s", greeting);
        }
    }


    MPI_Finalize();

    return 0;

}