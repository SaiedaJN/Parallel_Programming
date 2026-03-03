#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "timer.h"

#define REAL float /* define for single or double precision */
#define DEFAULT_DIMSIZE 256

/************************************************************
 * program to solve a finite difference
 * discretization of the Helmholtz equation
 * (d2/dx2)u + (d2/dy2)u - alpha u = f
 * using Jacobi's iterative method.
 *
 * Input:   n - grid dimension in x direction
 *          m - grid dimension in y direction
 *          alpha - Helmholtz constant (always greater than 0.0)
 *          tol   - error tolerance for iterative solver
 *          relax - Successice over relaxation parameter
 *          mits  - Maximum iterations for iterative solver
 *
 * On output
 *       : u(n,m) - Dependent variable (solutions)
 *       : f(n,m) - Right hand side function
 *************************************************************/

/* subroutine initialize (n,m,alpha,dx,dy,u,f)
 ******************************************************
 * Initializes u and f
 * Assumes exact solution is u(x,y) = (1-x^2)*(1-y^2)
 ******************************************************/
void initialize(long n, long m, REAL alpha, REAL dx, REAL dy, REAL *u_p, REAL *f_p) {
    REAL (*u)[m] = (REAL(*)[m])u_p;
    REAL (*f)[m] = (REAL(*)[m])f_p;
	REAL x, y;

	/* Initialize initial condition and RHS */
	for (long i = 0; i < n; i++) {
		for (long j = 0; j < m; j++) {
			x = -1.0 + (i-1)*dx;
			y = -1.0 + (j-1)*dy;
			u[i][j] = 0.0;
			f[i][j] = -2.0*(1.0 - x*x) - 2.0*(1.0 - y*y) - alpha * (1.0 - x*x) * (1.0 - y*y);
		}
	}

}

/* subroutine error_check (n,m,alpha,dx,dy,u,f)
 ******************************************************
 * Checks error between numerical and exact solution
 ******************************************************/
double error_check(long n, long m, REAL alpha, REAL dx, REAL dy, REAL * u_p, REAL * f_p) {
	REAL (*u)[m] = (REAL(*)[m])u_p;
	REAL x, y;
	REAL resid;
	double error = 0.0;

	for (long i = 0; i < n; i++) {
		for (long j = 0; j < m; j++) {
			x = -1.0 + (i-1)*dx;
			y = -1.0 + (j-1)*dy;
			resid = u[i][j] - (1.0 - x*x) * (1.0 - y*y);
			error = error + resid * resid;
		}
	}
	error = sqrt(error) / (n*m);

	return error;
}

/* subroutine jacobi (n,m,dx,dy,alpha,omega,u,f,tol,mits)
 ******************************************************************
 * Solves poisson equation on rectangular grid assuming:
 * (1) Uniform discretization in each direction, and
 * (2) Dirichlect boundary conditions
 *
 * Jacobi method is used in this routine
 *
 * Input:  n,m   Number of grid points in the X/Y directions
 *         dx,dy Grid spacing in the X/Y directions
 *         alpha Helmholtz eqn. coefficient
 *         omega Relaxation factor
 *         f(n,m) Right hand side function
 *         u(n,m) Dependent variable/Solution
 *         tol    Tolerance for iterative solver
 *         mits  Maximum number of iterations
 *
 * Output: u(n,m) - Solution
 *****************************************************************/
void jacobi_seq(long n, long m, REAL dx, REAL dy, REAL alpha, REAL omega, REAL tol, long mits, REAL *u_p, REAL *f_p) {
    REAL (*u)[m] = (REAL(*)[m])u_p;
    REAL (*f)[m] = (REAL(*)[m])f_p;
	REAL uold[n][m];

	REAL resid, error;

	/* Initialize coefficients */
	REAL ax = 1.0 / (dx*dx); // x-direction coef
	REAL ay = 1.0 / (dy*dy); // y-direction coeff
	REAL b = -2.0 / (dx*dx) - 2.0 / (dy*dy) - alpha; // central coeff

	/* Jacobi iteration */
	error = (10.0 * tol);
	long k = 1;

	while ((k <= mits) && (error > tol)) {
		error = 0.0;

		/* Copy new solution into old */
		for (long i = 0; i < n; i++) {
			for (long j = 0; j < m; j++) {
				uold[i][j] = u[i][j];
			}
		}

		for (long i = 1; i < n-1; i++) {
			for (long j = 1; j < m-1; j++) {
				resid = (ax * (uold[i-1][j] + uold[i+1][j]) + ay * (uold[i][j-1] + uold[i][j+1]) + b * uold[i][j] - f[i][j]) / b;
				u[i][j] = uold[i][j] - omega * resid;
				error += resid * resid;
			}
		}
		error = sqrt(error) / (n*m);
	
		/* Error check */
		if (k % 500 == 0)
		printf("Finished %ld iterations with error: %g\n", k, error);
	
		k = k + 1;
	} /*  End iteration loop */
	
	printf("Total Number of Iterations: %ld\n", k);
	printf("Residual: %.15g\n", error);

}

#ifdef DEBUG
void print_array(char *title, char *name, REAL *A, long n, long m) {
	printf("%s:\n", title);
    for (long i = 0; i<n; i++) {
        for (long j = 0; j<m; j++) {
            printf("%s[%ld][%ld]:%f  ", name, i, j, A[i * m + j]);
        }
        printf("\n");
    }
    printf("\n");
}
#endif

int main(int argc, char * argv[]) {

	/* default values */
    long n = DEFAULT_DIMSIZE;
    long m = DEFAULT_DIMSIZE;
    REAL alpha = 0.0543;
    REAL tol = 0.0000000001;
    REAL relax = 1.0;
    int mits = 5000;

	fprintf(stderr,"Usage: jacobi [<n> <m> <alpha> <tol> <relax> <mits>]\n");
	fprintf(stderr, "\tn - grid dimension in x direction, default: %ld\n", n);
	fprintf(stderr, "\tm - grid dimension in y direction, default: n if provided or %ld\n", m);
	fprintf(stderr, "\talpha - Helmholtz constant (always greater than 0.0), default: %g\n", alpha);
	fprintf(stderr, "\ttol   - error tolerance for iterative solver, default: %g\n", tol);
	fprintf(stderr, "\trelax - Successice over relaxation parameter, default: %g\n", relax);
	fprintf(stderr, "\tmits  - Maximum iterations for iterative solver, default: %d\n", mits);

	if (argc == 2)      { sscanf(argv[1], "%ld", &n); m = n; }
	else if (argc == 3) { sscanf(argv[1], "%ld", &n); sscanf(argv[2], "%ld", &m); }
	else if (argc == 4) { sscanf(argv[1], "%ld", &n); sscanf(argv[2], "%ld", &m); sscanf(argv[3], "%g", &alpha); }
	else if (argc == 5) { sscanf(argv[1], "%ld", &n); sscanf(argv[2], "%ld", &m); sscanf(argv[3], "%g", &alpha); sscanf(argv[4], "%g", &tol); }
	else if (argc == 6) { sscanf(argv[1], "%ld", &n); sscanf(argv[2], "%ld", &m); sscanf(argv[3], "%g", &alpha); sscanf(argv[4], "%g", &tol); sscanf(argv[5], "%g", &relax); }
	else if (argc == 7) { sscanf(argv[1], "%ld", &n); sscanf(argv[2], "%ld", &m); sscanf(argv[3], "%g", &alpha); sscanf(argv[4], "%g", &tol); sscanf(argv[5], "%g", &relax); sscanf(argv[6], "%d", &mits); }
	else {
		/* any remaining command line arguments are ignored */
	}
		
	printf("\njacobi %ld %ld %g %g %g %d\n\n", n, m, alpha, tol, relax, mits);

	REAL dx = 2.0 / (n-1); /* grid spacing in x direction */
    REAL dy = 2.0 / (m-1); /* grid spacing in y direction */

	REAL *u = malloc(n*m*sizeof(REAL));
	REAL *f = malloc(n*m*sizeof(REAL));

	initialize(n, m, alpha, dx, dy, u, f);

	double start, finish;
	GET_TIME(start);
	jacobi_seq(n, m, dx, dy, alpha, relax, tol, mits, u, f);
	GET_TIME(finish);

	double elapsed = finish-start;
	double flops = mits*(n-2)*(m-2)*13;

#if DEBUG
	print_array("Sequential Run", "u", u, n, m);
#endif

	printf("------------------------------------------------------------------------------------------------------\n");
   	printf("Performance:\tRuntime(s)\tGFLOPS\t\tError\n");
   	printf("------------------------------------------------------------------------------------------------------\n");
   	printf("sequential:\t%.2f\t\t%.3f\t\t%g\n", elapsed, flops / (1.0e9 * elapsed), error_check(n, m, alpha, dx, dy, u, f));

	free(u);
	free(f);

    return 0;
}
