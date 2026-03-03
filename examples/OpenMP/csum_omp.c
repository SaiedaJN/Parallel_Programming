#include <stdlib.h>
#include <stdio.h>
#include <omp.h>

int main(int argc, char *argv[]) {
    int n = strtol(argv[1], NULL, 10);

    /* initialize values [ 1, 2, 3, ... ] */
    int *a = malloc(n*sizeof(int));
    for (int i=0; i<n; i++) {
        a[i] = i+1;
    }

    int thread_count = 3;

    /* calculate the cumulative sum */
    int *csum = malloc(n*sizeof(int));
    int *thread_sum = malloc((thread_count+1)*sizeof(int));
    int sum = 0;
    thread_sum[0] = 0;

    #pragma omp parallel for num_threads(thread_count) schedule(static) \
        firstprivate(sum) 
    for (int i=0; i<n; i++) {
        sum += a[i];
        csum[i] = sum;
        thread_sum[omp_get_thread_num()+1] = sum;
    }

    for (int i=1; i<thread_count; i++) {
        thread_sum[i] += thread_sum[i-1];
    }

    #pragma omp parallel for num_threads(thread_count) schedule(static)
    for (int i=0; i<n; i++) {
        csum[i] += thread_sum[omp_get_thread_num()];
    }

    /* output */
    printf("Values: [");
    for (int i=0; i<n-1; i++) {
        printf(" %d,", a[i]);
    }
    printf(" %d ]\n", a[n-1]);

    printf("Cumulative sum: [");
    for (int i=0; i<n-1; i++) {
        printf(" %d,", csum[i]);
    }
    printf(" %d ]\n", csum[n-1]);

    free(csum);
    free(a);

    return 0;
}