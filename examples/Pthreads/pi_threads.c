#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

long long n;
long thread_count;
double sum;

double Serial_pi(long long n) {
    double factor = 1.0;
    for (long long i=0; i<n; i++, factor *= -1.0) {
        sum += factor/(2*i+1);
    }
    return 4.0*sum;
}

void *Thread_pi(void *arg) {
    long thread = (long)arg;
 
    /*** TODO ***/
 
    return NULL;
}

int main(int argc, char *argv[]) {
    n = strtoll(argv[1], NULL, 10);
    thread_count = strtol(argv[2], NULL, 10);

    printf("Pi is %.12f\n", 4.0*atan(1.0));

    { /* serial */
        double pi = Serial_pi(n);
        printf("Serial: pi is approximately %.12f\n", pi);
    }

    { /* parallel */
        sum = 0.0;

        pthread_t *thread_handles = malloc(thread_count*sizeof(pthread_t));
        for (long long i=0; i<thread_count; i++)
            pthread_create(&thread_handles[i], NULL, &Thread_pi, (void *)i);
        for (long long i=0; i<thread_count; i++)
            pthread_join(thread_handles[i], NULL);
        double pi = 4.0*sum;
        printf("Threaded: pi is approximately %.12f\n", pi);
    }

    return 0;
}