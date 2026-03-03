#include <stdio.h>

typedef struct {
    unsigned int height;
    unsigned int width;
    float *elements;
} Matrix;

void PrintMat(const char title[], const Matrix M) {
    printf("%s = \n", title);
    for (int i = 0; i < M.height; i++) {
        for (int j = 0; j < M.width; j++) {
            printf("%.2f ", M.elements[i*M.width+j]);
        }
        printf("\n");
    }
    printf("\n");
}  /* PrintMat */

void RandMat(const Matrix M) {
    int m = M.height;
    int n = M.width;
    for (int i=0; i<m*n; i++) {
        M.elements[i] = random()/((double) RAND_MAX);
    }
} /* RandMat */

void MatMulSerial(const Matrix A, const Matrix B, Matrix C);

void CheckMatrix(const Matrix A, const Matrix B, const Matrix C) {
    Matrix Cs = { C.height, C.width, NULL };
    Cs.elements = (float *)malloc(C.height*C.width*sizeof(float));
    MatMulSerial(A, B, Cs);
    float maxError = 0.0;
    for (int i=0; i<C.height; i++)
        for (int j=0; j<C.width; j++)
            maxError = fmax(maxError, fabs(C.elements[i*C.width+j]-Cs.elements[i*C.width+j]));
    printf("Max error: %f\n", maxError);
    free(Cs.elements);
} /* CheckMatrix */

void MatMulSerial(const Matrix A, const Matrix B, Matrix C) {
    for (int i=0; i<C.height; i++) {
        for (int j=0; j<C.width; j++) {
            C.elements[i*C.width+j] = 0.0;
            for (int k=0; k<A.width; k++) {
                C.elements[i*C.width+j] += A.elements[i*A.width+k]*B.elements[k*B.width+j];
            }
        }
    }
} /* MatMulSerial */

__global__ void MatMul(const Matrix A, const Matrix B, Matrix C) {
    int i = blockIdx.y * blockDim.y + threadIdx.y;
    int j = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < C.height && j < C.width) {
        C.elements[i*C.width+j] = 0.0f;
        for (int k=0; k<A.width; k++) {
            C.elements[i*C.width+j] += A.elements[i*A.width+k]*B.elements[k*B.width+j];
        }
    }
    printf("I'm the kernel!\n");
} /* MatMul */

int main(int argc, char* argv[]) {
    unsigned int m, k, n;
    
    if (argc != 4) {
        fprintf(stderr, "usage: %s <m> <k> <n>\n", argv[0]);
        exit(0);
    } else {
        m = strtol(argv[1], NULL, 10);
        k = strtol(argv[2], NULL, 10);
        n = strtol(argv[3], NULL, 10);
    }

    Matrix A = { m, k, NULL };
    Matrix B = { k, n, NULL };
    Matrix C = { m, n, NULL };

    cudaMallocManaged(&A.elements, m*k*sizeof(float));
    cudaMallocManaged(&B.elements, k*n*sizeof(float));
    cudaMallocManaged(&C.elements, m*n*sizeof(float));

    srandom(12345);
    RandMat(A);
    RandMat(B);
    
    int blocksize = 32;
    dim3 th_per_blk(blocksize, blocksize);
    dim3 blk_ct((C.width + blocksize - 1)/blocksize, (C.height + blocksize - 1)/blocksize);
    MatMul <<<blk_ct, th_per_blk>>> (A, B, C);
    cudaDeviceSynchronize();

    CheckMatrix(A, B, C);

    cudaFree(A.elements);
    cudaFree(B.elements);
    cudaFree(C.elements);

    return 0;
} /* main */