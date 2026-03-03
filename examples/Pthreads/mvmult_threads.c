#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <pthread.h>

int m,n;
int threadcount;
int *A, *x, *y;

/* function to perform matrix multiplication y=A*x */
void* Mvmult(void *arg) {
    long thread = (long)arg;

    int local_m = m/threadcount;
    int mystart = thread*local_m;
    int myend = mystart + local_m;

    for (int i=mystart; i<myend; i++) {
        y[i] = 0;
        for (int j=0; j<n; j++) {
            y[i] += A[i*n+j] * x[j];
        }
    }

    return NULL;
}

int main(int argc, char *argv[]) {

    /* quick check that we got two arguments from the command line */
    if (argc<=3) {
        fprintf(stderr, "Usage: a.out <M> <N> <thread_count>\n");
        return -1;
    }

    /* read array dimensions from command line arguments */
    m = atoi(argv[1]);
    n = atoi(argv[2]);

    threadcount = atoi(argv[3]);

    /* declare and allocate arrays */
    x = malloc(n*sizeof(int));
    y = malloc(m*sizeof(int));
    A = malloc(m*n*sizeof(int));

    /* initialize matrix A and vector x */
    for (int i=0; i<m; i++) {
        for (int j=0; j<n; j++) {
            A[i*n+j] = 1 + j + i*n;
            x[j] = pow(-1,j);
        }
    }

    pthread_t *thread_handles = malloc(threadcount*sizeof(pthread_t));
    
    long thread;
    for (thread=0; thread<threadcount; thread++)
        pthread_create(&thread_handles[thread], NULL, &Mvmult, (void*)thread);

    //Mvmult(m, n, A, x, y);
    for (thread=0; thread<threadcount; thread++)
        pthread_join(thread_handles[thread], NULL);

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

    free(thread_handles);

    free(A);
    free(x);
    free(y);

}