#include <stdio.h>

__global__ void Hello(void) {
    printf("Hello from thread %d of %d in block %d of %d\n", threadIdx.x, blockDim.x, blockIdx.x, gridDim.x);
}

int main(int argc, char *argv[]) {

    int blk_ct = strtol(argv[1], NULL, 10);
    int th_per_blk = strtol(argv[2], NULL, 10);;

    Hello <<<blk_ct, th_per_blk>>> ();
    
    cudaDeviceSynchronize();

    return 0;
}