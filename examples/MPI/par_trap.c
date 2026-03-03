/* File:    trap.c
 * Purpose: Calculate definite integral using trapezoidal 
 *          rule.
 *
 * Input:   a, b, n
 * Output:  Estimate of integral from a to b of f(x)
 *          using n trapezoids.
 *
 * Compile: gcc -g -Wall -o trap trap.c
 * Usage:   ./trap
 *
 * Note:    The function f(x) is hardwired.
 *
 * IPP2:    Section 3.2.1 (pp. 94 and ff.) and 5.2 (p. 216)
 */

#include <stdio.h>
#include <mpi.h>

double f(double x);    /* Function we're integrating */
double Trap(double a, double b, int n, double h);

int main(void) {
   double  integral;     /* Store result in integral   */
   double  a=0.0, b=3.0; /* Left and right endpoints   */
   int     n=1024;       /* Number of trapezoids       */

   MPI_Init(NULL, NULL);

   int comm_sz, my_rank;
   MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);
   MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);

   if (my_rank == 0) {
      printf("Enter a, b, and n\n");
      scanf("%lf %lf %d", &a, &b, &n);
   }
   
   MPI_Bcast(&a, 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);
   MPI_Bcast(&b, 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);
   MPI_Bcast(&n, 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);

   double  h=(b-a)/n;    /* Height of trapezoids       */

   int local_n = n/comm_sz;
   double local_a = a + (my_rank*local_n)*h;
   double local_b = local_a + local_n*h;
   double local_integral;

   local_integral = (f(local_a) + f(local_b))/2.0;
   for (int k = 1; k <= local_n-1; k++) {
      local_integral += f(local_a+k*h);
   }
   local_integral = local_integral*h;

   MPI_Reduce(&local_integral, &integral, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

   if (my_rank == 0) {
      printf("With n = %d trapezoids, our estimate ", n);
      printf("of the integral from %f to %f = %.15f\n",
         a, b, integral);
   }

   MPI_Finalize();

   return 0;
}  /* main */

/*------------------------------------------------------------------
 * Function:    Trap
 * Purpose:     Estimate integral from a to b of f using trap rule and
 *              n trapezoids
 * Input args:  a, b, n, h
 * Return val:  Estimate of the integral 
 */
double Trap(double a, double b, int n, double h) {
   double integral;
   int k;

   integral = (f(a) + f(b))/2.0;
   for (k = 1; k <= n-1; k++) {
     integral += f(a+k*h);
   }
   integral = integral*h;

   return integral;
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