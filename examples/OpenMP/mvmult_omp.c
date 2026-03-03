#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>
#include "timer.h"

int thread_count;

omp_sched_t kind;
int chunk_size;

/* function to perform matrix multiplication y=A*x */
void matmult_seq(int m, int n, int *Ap, int *x, int *y) {
    int (*A)[n] = (int (*)[])Ap;

    for (int i=0; i<m; i++) {
        y[i] = 0;
        for (int j=0; j<n; j++) {
            y[i] += A[i][j] * x[j];
        }
    }

}

/* function to perform matrix multiplication y=A*x */
void matmult(int m, int n, int *Ap, int *x, int *y) {
    int (*A)[n] = (int (*)[])Ap;
    
    #pragma omp parallel for num_threads(thread_count)
    for (int i=0; i<m; i++) {
        y[i] = 0;
        for (int j=0; j<n; j++) {
            y[i] += A[i][j] * x[j];
        }
    }

}

int main(int argc, char *argv[]) {
    double start, finish, elapsed_seq, elapsed_omp;

    /* quick check that we got two arguments from the command line */
    if (argc<=3) {
        fprintf(stderr, "Usage: a.out <M> <N> <thread_count>\n");
        return -1;
    }
    thread_count = strtol(argv[3], NULL, 10);
    
    /* read array dimensions from command line arguments */
    unsigned int M = atoi(argv[1]);
    unsigned int N = atoi(argv[2]);

    /* declare and allocate arrays */
    int *x = malloc(N*sizeof(int));
    int *y = malloc(M*sizeof(int));

    /* allocate MxN matrix A */
    int *A = malloc(M*N*sizeof(int));

    /* initialize matrix A and vector x */
    for (int i=0; i<M; i++) {
        for (int j=0; j<N; j++) {
            A[i*N+j] = 1 + j + i*N;
            x[j] = pow(-1,j);
        }
    }

    GET_TIME(start);
    matmult_seq(M, N, A, x, y);
    GET_TIME(finish);
    elapsed_seq = finish - start;

    GET_TIME(start);
    matmult(M, N, A, x, y);
    GET_TIME(finish);
    elapsed_omp = finish - start;

    /* print result vector y */
    if (M <= 6) {
        printf("y = < %d, ",y[0]);
        for (int i=1; i<M-1; i++) {
            printf("%d, ", y[i]);
        }
        printf("%d >\n",y[M-1]);
    } else {
        printf("y = < %d, ",y[0]);
        for (int i=1; i<3; i++) {
            printf("%d, ", y[i]);
        }
        printf("..., ");
        for (int i=M-3; i<M-1; i++) {
            printf("%d, ", y[i]);
        }
        printf("%d >\n",y[M-1]);
    }

    printf("------------------------------------------------------------------------------------------------------\n");
    printf("Performance:\t\tRuntime(s)\n");
    printf("------------------------------------------------------------------------------------------------------\n");
    printf("sequential:\t\t%.2f\n", elapsed_seq);
    printf("omp (%d threads):\t%.2f\n", thread_count, elapsed_omp);
    printf("------------------------------------------------------------------------------------------------------\n");
    printf("speedup:\t%.2f\n", elapsed_seq/elapsed_omp);
    printf("efficiency:\t%.2f\n", elapsed_seq/elapsed_omp/thread_count);

    free(x);
    free(y);
    free(A);

}