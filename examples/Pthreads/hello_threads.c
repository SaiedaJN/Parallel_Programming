#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

long threadcount;

void* Hello(void *arg) {
    printf("Hello from thread %ld of %ld\n",(long)arg, threadcount);
    return NULL;
}

int main(int argc, char *argv[]) {

    threadcount = atoi(argv[1]);
    long thread;
    pthread_t *thread_handles = malloc(threadcount*sizeof(pthread_t));
    for (thread=0; thread<threadcount; thread++) 
        pthread_create(&thread_handles[thread], NULL, &Hello, (void *)thread);

    printf("Hello from the parent thread!\n");

    for (thread=0; thread<threadcount; thread++)
        pthread_join(thread_handles[thread], NULL);

    free(thread_handles);

    return 0;
}