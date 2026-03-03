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

float Serial_Dot_prod(const float a[], const float b[], const int n) {
    float dp = 0.0;
    for (int i=0; i<n; i++) {
        dp += a[i] * b[i];
    }
    return dp;
} /* Dot_prod */

__device__ float Warp_Sum(float val) {
    unsigned mask = 0xffffffff;

    float sum = val;
    for (int stride=1; stride<warpSize; stride<<=1) {
        sum += __shfl_down_sync(mask, sum, stride);
    }

    return sum;

} /* Tree_sum */

__global__ void Device_Dot_prod(const float a[], const float b[], const int n, float *dp) {
    __shared__ float warp_sums[32];

    int i = blockIdx.x*blockDim.x+threadIdx.x;
    int warp = threadIdx.x / warpSize;
    int lane = threadIdx.x % warpSize;

    float val = (i < n) ? a[i]*b[i] : 0.0f;

    float warp_sum = Warp_Sum(val);
    if (lane == 0) warp_sums[warp] = warp_sum;
    __syncthreads();

    if (threadIdx.x >= blockDim.x/warpSize) warp_sums[threadIdx.x] = 0.0f;
    val = warp_sums[threadIdx.x];
    float blk_sum = Warp_Sum(val);

    if (threadIdx.x == 0)
        atomicAdd(dp, blk_sum);

} /* Dot_prod */

int main(int argc, char *argv[]) {
    int n;

    if (argc != 2) {
        fprintf(stderr, "usage: %s <n>\n", argv[0]);
        exit(0);
    } else {
        n = strtol(argv[1], NULL, 10);
        // blk_ct = strtol(argv[2], NULL, 10);
        // th_per_blk = strtol(argv[3], NULL, 10);
    }

    float *a;
    float *b;
    float *c;

    cudaMallocManaged(&a, n*sizeof(float));
    cudaMallocManaged(&b, n*sizeof(float));
    cudaMalloc(&c, n*sizeof(float));

    srandom(12345);
    Rand_vector(a, n);
    Rand_vector(b, n);

    float serial_dp = Serial_Dot_prod(a, b, n);
    // Print_vector("a", a, n);
    // Print_vector("b", b, n);
    printf("Serial dot product = %f\n", serial_dp);

    float *dp;
    cudaMallocManaged(&dp, sizeof(float));
    *dp = 0.0f;

    int blk_ct = 2;
    int th_per_blk = 64;
    Device_Dot_prod <<<blk_ct, th_per_blk>>>(a, b, n, dp);
    cudaDeviceSynchronize();

    printf("CUDA dot product = %f\n", *dp);
    printf("Error = %f\n", serial_dp-*dp);

    cudaFree(dp);
    cudaFree(a);
    cudaFree(b);
    cudaFree(c);

    return 0;
} /* main */