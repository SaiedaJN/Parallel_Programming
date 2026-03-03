#include <stdio.h>

__global__ void Add(int x, int y, int *sum) {
    *sum = x + y;
}

int main(int argc, char *argv[]) {

    int *host_sum;
    host_sum = (int*)malloc(sizeof(int));
        
    int *device_sum;
    cudaMalloc(&device_sum, sizeof(int));

    Add <<<1, 1>>> (2, 3, device_sum);
    
    cudaMemcpy(host_sum, device_sum, sizeof(int), cudaMemcpyDeviceToHost);

    printf("Sum = %d\n", *host_sum);

    cudaFree(device_sum);
    free(host_sum);

    return 0;
}