/*
Computing a movie of zooming into a fractal in float type
*/

#include <stdlib.h>
#include <stdio.h>
#include "timer.h"
#include "fractal.h"
#include <math.h>

static const float Delta = 0.001f;
static const float xMid =  0.23701f;
static const float yMid =  0.521f;

/* Create a CUDA Curnal*/
__global__ void computeFractal(unsigned char *pic, int width, int height, int num_frames, float aspect_ratio) {
  /* Compute global thread index*/
  int frame = blockIdx.z * blockDim.z+ threadIdx.z;
  int row = blockIdx.y * blockDim.y+ threadIdx.y;
  int col = blockIdx.x * blockDim.x+ threadIdx.x; 
   

  /* Check if the thread has work to do*/
  if((frame < num_frames) && (row < height) && (col < width)){ 

  
  /* Compute deltal direcly*/
  float delta = Delta * powf(0.98, frame);
 
  /* Computing pixel coordinates*/ 
  const float x0 = xMid - delta * aspect_ratio;
  const float y0 = yMid - delta;
  const float dx = 2.0f * delta * aspect_ratio / width;
  const float dy = 2.0f * delta / height;
  const float cy = y0 + row * dy;
  const float cx = x0 + col * dx;
  
  /* Compute fractal value ---- this part stays the same as the serial version */
  float x = cx;
  float y = cy;
  int depth = 256;
  
  float x2, y2;
  do {
      x2 = x * x;
      y2 = y * y;
      y = 2 * x * y + cy;
      x = x2 - y2 + cx;
      depth--;
  } while ((depth > 0) && ((x2 + y2) < 5.0));

  /* Store the computed value*/ 
  pic[frame * height * width + row * width + col] = (unsigned char)depth;
}
}


int main(int argc, char *argv[]) {
  double start, end;

  printf("Fractal v1.6 [serial]\n");

  /* read command line arguments */
  if (argc != 4) {fprintf(stderr, "usage: %s height width num_frames\n", argv[0]); exit(-1);}
  int width = atoi(argv[1]);
  if (width < 10) {fprintf(stderr, "error: width must be at least 10\n"); exit(-1);}
  int height = atoi(argv[2]);
  if (height < 10) {fprintf(stderr, "error: height must be at least 10\n"); exit(-1);}
  int num_frames = atoi(argv[3]);
  if (num_frames < 1) {fprintf(stderr, "error: num_frames must be at least 1\n"); exit(-1);}
  printf("Computing %d frames of %d by %d fractal\n", num_frames, width, height);

  /* allocate image array on host (CPU) */
  unsigned char *host_pic = (unsigned char *) malloc(num_frames * height * width * sizeof(unsigned char));

  /*allocate image array on device (GPU)*/
  unsigned char *device_pic; 
  cudaMalloc((void **) &device_pic, num_frames * height * width * sizeof(unsigned char)); 

  /* start time */
  GET_TIME(start);
  const float aspect_ratio = (float)width/height;
  
  /* determine grid and block size*/
  dim3 threads_per_block(14,15,1);
  dim3 block_per_grid((width + threads_per_block.x -1) / threads_per_block.x , (height + threads_per_block.y -1)/ threads_per_block.y, (num_frames + threads_per_block.z -1)/ threads_per_block.z);
  
  /* launch the kernel*/
  computeFractal<<<block_per_grid, threads_per_block>>>(device_pic, width, height, num_frames, aspect_ratio);
  cudaDeviceSynchronize();
  /* end time */
  GET_TIME(end);

  /* copy results back to the host(CPU)*/
  cudaMemcpy(host_pic, device_pic, num_frames * height * width* sizeof(unsigned char), cudaMemcpyDeviceToHost);

 
  float elapsed = end - start;
  printf("Parallel compute time: %.6f s\n", elapsed);

  /* write frames to BMP files */
  if ((width <= 320) && (num_frames <= 100)) { /* do not write if images large or many */
    for (int frame = 0; frame < num_frames; frame++) {
      char name[32];
      sprintf(name, "fractal%d.bmp", frame + 1000);
      writeBMP(width, height, &host_pic[frame * height * width], name);
    }
  }

  free(host_pic);
  cudaFree(device_pic); 

  return 0;
} /* main */
