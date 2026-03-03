#include <stdio.h>

void Print_vector(const char title[], const float x[], const int n) {
   printf("%s = ", title);
   for (int i = 0; i < n; i++)
      printf("%.2f ", x[i]);
   printf("\n");
}  /* Print_vector */

void Rand_vector(float x[], const int n) {
   for (int i = 0; i < n; i++)
      x[i] = random()/((double) RAND_MAX);
}  /* Rand_vector */

void Vec_add_serial(const float a[], const float b[], float c[], const int n) {
    for (int i=0; i<n; i++) {
        c[i] = a[i] + b[i];
    }
}

__global__ void Vec_add(const float a[], const float b[], float c[], const int n) {
    int index = blockIdx.x*blockDim.x+threadIdx.x;
    int stride = blockDim.x*gridDim.x;
    for (int i=index; i<n; i+=stride) {
        c[i] = a[i] + b[i];
    }
} /* Vec_add */
   
int main(int argc, char *argv[]) {
    int n;

    if (argc != 2) {
        fprintf(stderr, "usage: %s <n>\n", argv[0]);
        exit(0);
    } else {
        n = strtol(argv[1], NULL, 10);
    }

    float *a, *b, *c;
    cudaMallocManaged(&a, n*sizeof(float));
    cudaMallocManaged(&b, n*sizeof(float));
    cudaMallocManaged(&c, n*sizeof(float));

    srandom(12345);
    Rand_vector(a, n);
    Rand_vector(b, n);

    int th_per_blk = 64;
    int blk_ct = (n + th_per_blk - 1) / th_per_blk;

    Vec_add <<<blk_ct, th_per_blk>>> (a, b, c, n);
    cudaDeviceSynchronize();
    
    int n_per_thread = (n + th_per_blk*blk_ct - 1)/th_per_blk/blk_ct;
    printf("Used %d blocks with %d threads for array size %d\n", blk_ct, th_per_blk, n);
    printf("-> %d elements per thread -> %d elements per block -> %d elements total\n", n_per_thread, n_per_thread*th_per_blk, n_per_thread*th_per_blk*blk_ct);

    // Print_vector("a", a, n);
    // Print_vector("b", b, n);
    // Print_vector("c", c, n);

    float *cs = (float*)malloc(n*sizeof(float));
    Vec_add_serial(a, b, cs, n);

    float maxError = 0.0;
    for (int i = 0; i < n; i++)
        maxError = fmax(maxError, fabs(c[i]-cs[i]));
    printf("Max error: %f\n", maxError);

    free(cs);

    cudaFree(a);
    cudaFree(b);
    cudaFree(c);

    return 0;
} /* main */