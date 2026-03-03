#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <mpi.h>

void print_vector(int m, int *y) {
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
}

void get_input(int argc, char *argv[], int *n, int *m) {
    /* quick check that we got two arguments from the command line */
    if (argc<=2) {
        fprintf(stderr, "Usage: a.out <M> <N>\n");
        exit(-1);
    }

    /* read array dimensions from command line arguments */
    *m = atoi(argv[1]);
    *n = atoi(argv[2]);
}

void init_matrix_vector(int m, int n, int *Ap, int *x) {
    int (*A)[n] = (int (*)[])Ap;

    /* initialize matrix A and vector x */
    for (int i=0; i<m; i++) {
        for (int j=0; j<n; j++) {
            A[i][j]= 1 + j + i*n;
            x[j] = pow(-1,j);
        }
    }
}

void mvmult(int m, int n, int *Ap, int *x, int *y) {
    int (*A)[n] = (int (*)[])Ap;

    /* perform matrix multiplication y=A*x */
    for (int i=0; i<m; i++) {
        y[i] = 0;
        for (int j=0; j<n; j++) {
            y[i] += A[i][j] * x[j];
        }
    }

} /* mvmult */

int main(int argc, char *argv[]) {
    int m, n;
    int *A, *x, *y;

    MPI_Init(NULL, NULL);

    int comm_sz, my_rank;
    MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);

    if (my_rank == 0) {
        get_input(argc, argv, &n, &m);
    }
    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&m, 1, MPI_INT, 0, MPI_COMM_WORLD);

    /* declare and allocate arrays */
    A = malloc(m*n*sizeof(int));
    x = malloc(n*sizeof(int));
    y = malloc(m*sizeof(int));

    init_matrix_vector(m, n, A, x);

    int local_m = m/comm_sz;
    int *local_A = malloc(local_m*n*sizeof(int));
    int *local_y = malloc(local_m*sizeof(int));

    MPI_Scatter(A, local_m*n, MPI_INT, local_A, local_m*n, MPI_INT, 0, MPI_COMM_WORLD);

    mvmult(local_m, n, local_A, x, local_y);

    MPI_Gather(local_y, local_m, MPI_INT, y, local_m, MPI_INT, 0, MPI_COMM_WORLD);

    if (my_rank == 0) {
        print_vector(m, y);
    }
    
    free(local_A);
    free(local_y);

    free(y);
    free(x);
    free(A);

    MPI_Finalize();
    
} /* main */