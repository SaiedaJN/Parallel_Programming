/* File:  
 *    pth_busy_bar.c
 *
 * Purpose:
 *    Use busy wait barriers to synchronize threads.
 *
 * Input:
 *    none
 * Output:
 *    Time for BARRIER_COUNT barriers
 *
 * Compile:
 *    gcc -g -Wall -o pth_busy_bar pth_busy_bar.c -lpthread
 * Usage:
 *    ./pth_busy_bar <thread_count>
 *
 * Note:
 *    Compile flag DEBUG will print a message after each barrier    
 *
 * IPP2:  Section 4.8.1 (p. 188)
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include "timer.h"

#define BARRIER_COUNT 10

void Usage(char* prog_name);

int thread_count;
int barrier_count;
pthread_mutex_t mutex;
pthread_cond_t cond;

/*-------------------------------------------------------------------
 * Function:    Thread_work
 * Purpose:     Run BARRIER_COUNT barriers
 * In arg:      rank
 * Global var:  thread_count, barrier_thread_counts, barrier_mutex
 * Return val:  Ignored
 */
void *Thread_work(void* rank) {
#ifdef DEBUG
   long my_rank = (long) rank; 
#endif
   int i;

   for (i = 0; i < BARRIER_COUNT; i++) {
      pthread_mutex_lock(&mutex);
      if (barrier_count == thread_count-1) {
         barrier_count = 0;
         pthread_cond_broadcast(&cond);
      } else {
         barrier_count++;
         while (pthread_cond_wait(&cond, &mutex) != 0);
      }
      pthread_mutex_unlock(&mutex);

#ifdef DEBUG
      if (my_rank == 0) {
         printf("All threads entered barrier %d\n", i);
         fflush(stdout);
      }
#endif

   }

   return NULL;
}  /* Thread_work */


/*--------------------------------------------------------------------*/
int main(int argc, char* argv[]) {
   long       thread, i;
   pthread_t* thread_handles; 
   double start, finish;

   if (argc != 2) Usage(argv[0]);
   thread_count = strtol(argv[1], NULL, 10);

   pthread_mutex_init(&mutex, NULL);
   pthread_cond_init(&cond, NULL);
   
   thread_handles = malloc (thread_count*sizeof(pthread_t));

   GET_TIME(start);
   for (thread = 0; thread < thread_count; thread++)
      pthread_create(&thread_handles[thread], NULL,
          Thread_work, (void*) thread);

   for (thread = 0; thread < thread_count; thread++) {
      pthread_join(thread_handles[thread], NULL);
   }
   GET_TIME(finish);
   printf("Elapsed time = %e seconds\n", finish - start);

   free(thread_handles);

   pthread_mutex_destroy(&mutex);
   pthread_cond_destroy(&cond);

   return 0;
}  /* main */


/*--------------------------------------------------------------------
 * Function:    Usage
 * Purpose:     Print command line for function and terminate
 * In arg:      prog_name
 */
void Usage(char* prog_name) {

   fprintf(stderr, "usage: %s <number of threads>\n", prog_name);
   exit(0);
}  /* Usage */