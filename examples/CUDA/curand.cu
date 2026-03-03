#include <curand.h>
#include <curand_kernel.h>

__global__ void fillRandomKernel(float* array, long count,float min, float max){
    long position = gridDim.x*blockIdx.y*blockDim.x+blockIdx.x*blockDim.x+threadIdx.x;

    curandState_t state;
    curand_init((unsigned long long)clock() + position, 0, 0, &state);

    array[position]= curand_uniform(&state)*(max - min) + min;
}

int main() {

    int n = 1<<20;
    float min = 0;
    float max = 100;

    float *array;
    cudaMallocManaged(&array, n*sizeof(float));

    fillRandomKernel <<<1, 1>>>(array, n, min, max);
    cudaDeviceSynchronize();

    cudaFree(array);

    return 0;
}