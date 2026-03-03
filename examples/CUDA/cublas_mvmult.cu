#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <cublas_v2.h>
#include "timer.h"

/* function to perform matrix multiplication y=A*x */
void matmult(int m, int n, float *A, float *x, float *y) {

    for (int i=0; i<m; i++) {
        y[i] = 0;
        for (int j=0; j<n; j++) {
            y[i] += A[i*n+j] * x[j];
        }
    }

}

__device__ float Tree_Sum(int *values) {
    int i = threadIdx.x;
    for (int stride=1; stride<blockDim.x; stride<<=1) {
        int idx = i*stride*2;
        values[idx] += idx+stride<blockDim.x ? values[idx+stride] : 0;
        __syncthreads();
    }
    return values[i];
}

__global__ void matmult_kernel(int m, int n, float *A, float *x, float *y) {
    __shared__ int shared_values[1024];

    int row = blockIdx.x;
    int i = threadIdx.x;

    shared_values[i] = i<n ? A[row*n+i]*x[i] : 0;
    __syncthreads();

    float blk_sum = Tree_Sum(shared_values);
    if (threadIdx.x == 0) y[row] = blk_sum;

}

int main(int argc, char *argv[]) {
    double start, finish, elapsed;

    /* quick check that we got two arguments from the command line */
    if (argc<=2) {
        fprintf(stderr, "Usage: a.out <M> <N>\n");
        return -1;
    }

    /* read array dimensions from command line arguments */
    unsigned int M = atoi(argv[1]);
    unsigned int N = atoi(argv[2]);

    /* declare and allocate arrays */
    float *x, *y, *A;
    cudaMallocManaged(&y, M*sizeof(float));
    cudaMallocManaged(&x, N*sizeof(float));
    cudaMallocManaged(&A, M*N*sizeof(float));

    /* initialize matrix A and vector x */
    for (int i=0; i<M; i++) {
        for (int j=0; j<N; j++) {
            A[i*N+j] = 1 + j + i*N;
            x[j] = pow(-1,j);
            y[i] = 0.0;
        }
    }

    GET_TIME(start);
    cublasHandle_t handle;
    cublasCreate(&handle);
    float alpha = 1.0;
    float beta = 0.0;
    cublasSgemv(handle, CUBLAS_OP_T, N, M, &alpha, A, N, x, 1, &beta, y, 1);
    //matmult_kernel <<<M, N>>> (M, N, A, x, y);
    cudaDeviceSynchronize();
    GET_TIME(finish);
    elapsed = finish - start;

    printf("The matrix-vector multiplication took %f seconds.\n", elapsed);

    /* print result vector y */
    if (M <= 6) {
        printf("y = < %.0f, ",y[0]);
        for (int i=1; i<M-1; i++) {
            printf("%.0f, ", y[i]);
        }
        printf("%.0f >\n",y[M-1]);
    } else {
        printf("y = < %.0f, ",y[0]);
        for (int i=1; i<3; i++) {
            printf("%.0f, ", y[i]);
        }
        printf("..., ");
        for (int i=M-3; i<M-1; i++) {
            printf("%.0f, ", y[i]);
        }
        printf("%.0f >\n",y[M-1]);
    }

    float *y_ser = (float *)malloc(M*sizeof(float));
    matmult(M, N, A, x, y_ser);
    float maxError = 0.0;
    for (int i=0; i<M; i++) maxError = fmax(maxError, fabs(y[i]-y_ser[i]));
    printf("Max error: %f\n", maxError);
    free(y_ser);

    cudaFree(x);
    cudaFree(y);
    cudaFree(A);

}

    // cublasHandle_t handle;
    // cublasCreate(&handle);

    // float alpha = 1.0;
    // float beta = 0.0;

    // cublasSgemv(handle, CUBLAS_OP_T, N, M, &alpha, A, N, x, 1, &beta, y, 1);
    // cudaDeviceSynchronize();