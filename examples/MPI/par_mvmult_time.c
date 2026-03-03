#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <mpi.h>

/* function to perform matrix multiplication y=A*x */
void matmult(int m, int n, int *Ap, int *x, int *y) {
    int (*A)[n] = (int (*)[])Ap;

    for (int i=0; i<m; i++) {
        y[i] = 0;
        for (int j=0; j<n; j++) {
            y[i] += A[i][j] * x[j];
        }
    }

}

int main(int argc, char *argv[]) {
    int m, n;
    int *A, *x, *y;

    MPI_Init(&argc, &argv);
    MPI_Comm comm = MPI_COMM_WORLD;

    int numprocs, myrank;
    MPI_Comm_size(comm, &numprocs);
    MPI_Comm_rank(comm, &myrank); 

    if (myrank == 0) {
        /* quick check that we got two arguments from the command line */
        if (argc<=2) {
            fprintf(stderr, "Usage: a.out <M> <N>\n");
            exit(-1);
        }

        /* read array dimensions from command line arguments */
        m = atoi(argv[1]);
        n = atoi(argv[2]);
    }
    MPI_Bcast(&m, 1, MPI_INT, 0, comm);
    MPI_Bcast(&n, 1, MPI_INT, 0, comm);

    int local_m = m/numprocs;

    /* declare and allocate arrays */
    x = malloc(n*sizeof(int));
    y = malloc(m*sizeof(int));
    A = malloc(m*n*sizeof(int));

    int *local_A = malloc(local_m*n*sizeof(int));
    int *local_y = malloc(local_m*sizeof(int));

    {
        /* initialize matrix A and vector x */
        for (int i=0; i<m; i++) {
            for (int j=0; j<n; j++) {
                A[i*n+j] = 1 + j + i*n;
                x[j] = pow(-1,j);
            }
        }
    }

    MPI_Scatter(A, local_m*n, MPI_INT, local_A, local_m*n, MPI_INT, 0, comm);

    MPI_Barrier(comm);

    double start, finish, elapsed, local_elapsed;

    start = MPI_Wtime();
    matmult(local_m, n, local_A, x, local_y);
    finish = MPI_Wtime();
    local_elapsed = finish - start;

    MPI_Reduce(&local_elapsed, &elapsed, 1, MPI_DOUBLE, MPI_MAX, 0, comm);

    MPI_Gather(local_y, local_m, MPI_INT, y, local_m, MPI_INT, 0, comm);

    if (myrank == 0) {
        /* print result vector y */
        if (m <= 6) {
            printf("y = < %d, ",y[0]);
            for (int i=1; i<m-1; i++) {
                printf("%d, ", y[i]);
            }
            printf("%d >\n",y[m-1]);
        } else {
            printf("y = < %d, ",y[0]);
            for (int i=1; i<3; i++) {
                printf("%d, ", y[i]);
            }
            printf("..., ");
            for (int i=m-3; i<m-1; i++) {
                printf("%d, ", y[i]);
            }
            printf("%d >\n",y[m-1]);
        }

        printf("The matrix-vector multiplication took %f seconds.\n", elapsed);
    }


    free(local_y);
    free(local_A);

    free(x);
    free(y);
    free(A);

    MPI_Finalize();

}