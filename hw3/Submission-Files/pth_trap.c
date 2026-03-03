/* File:    pth_trap.c
 * Purpose: Calculate definite integral using trapezoidal 
 *          rule inparallel
 *
 * Input:   a, b, n
 * Output:  Estimate of integral from a to b of f(x)
 *          using n trapezoids.
 *
 * Compile: gcc -g -Wall -o pth_trap pth_trap.c -pthread
 * Usage:   ./pth_trap
 *
 */

 #include <stdio.h>
 #include <stdlib.h>
 #include <pthread.h>

 
/*Function Prototype*/
 double f(double x);
 void* Trap(void* rank); 

 double  a, b;       /* Left and right endpoints   */
 int     n;          /* Number of trapezoids       */
 double  h;          /* Height of trapezoids       */
 int thread_count;
 
 int main(void) {
    double  integral;   /* Store result in integral   */
    pthread_t* thread_handles;
    int thread;
    double* thread_result;


    printf("Enter a, b, and n\n");
    scanf("%lf", &a);
    scanf("%lf", &b);
    scanf("%d", &n);

    printf("Enter number of thread:\n");
    scanf("%d", &thread_count);

    h = (b-a)/n;
    thread_handles = (pthread_t*)malloc(thread_count* sizeof(pthread_t));

    for(thread = 0; thread< thread_count; thread++)
        pthread_create(&thread_handles[thread], NULL, &Trap, (void*)(long)thread);
    for(thread = 0; thread< thread_count; thread++){
        pthread_join(thread_handles[thread], (void*)&thread_result);
        integral += *thread_result;
        free(thread_result);}


    printf("with n = %d trapezoids, our estimate \n", n);
    printf("of the integral from %f to %f = %.15f \n", a, b, integral);

    free(thread_handles);
    return 0;
 }  /* main */
 
 /*------------------------------------------------------------------
  * Function:    Trap parallel
  * Purpose:     Estimate integral from a to b of f using trap rule and
  *              n trapezoids in parallel
  * Return val:  Estimate of the integral 
  */

 
  void* Trap(void* rank){
   long my_rank = (long)rank;
   double local_a, local_b, x;
   int k, local_n;
   
   double* local_integral = malloc(sizeof(double));
   
   local_n = n/thread_count;
   local_a = a + my_rank * local_n*h;
   local_b = local_a + local_n*h;

   *local_integral = (f(local_a) + f(local_b))/2.0;
    for (k = 1; k <= local_n-1; k++) {
      x = (local_a+k*h);
      *local_integral += f(x);
    }

    *local_integral *= h;
 
    return (void*)local_integral;
 }  /* Trap */
 
 /*------------------------------------------------------------------
  * Function:    f
  * Purpose:     Compute value of function to be integrated
  * Input args:  x
  */
 double f(double x) {
    double return_val;
 
    return_val = x*x;
    return return_val;
 }  /* f */
 