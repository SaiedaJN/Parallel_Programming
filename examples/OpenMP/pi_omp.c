#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>

int main(int argc, char *argv[]) {
    long long n = strtoll(argv[1], NULL, 10);
    int thread_count = 1;
    double sum = 0.0;
    double factor = 1.0;
    
    #pragma omp parallel for reduction(+: sum) \
        default(none) private(factor) shared(n)       
    for (long long i=0; i<n; i++) {
        factor = (i%2 ==0) ? 1.0 : -1.0;
        sum += factor/(2*i+1);
    }
    sum = 4.0*sum;

    printf("With n = %lld terms and %d threads,\n", n, thread_count);
    printf("   Our estimate of pi = %.14f\n", sum);
    printf("                   pi = %.14f\n", 4.0*atan(1.0));

    return 0;
} /* main */