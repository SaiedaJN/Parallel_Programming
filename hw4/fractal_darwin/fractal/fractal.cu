    /*
Computing a movie of zooming into a fractal

Original C++ code by Martin Burtscher, Texas State University

Reference: E. Ayguade et al., 
           "Peachy Parallel Assignments (EduHPC 2018)".
           2018 IEEE/ACM Workshop on Education for High-Performance Computing (EduHPC), pp. 78-85,
           doi: 10.1109/EduHPC.2018.00012

Copyright (c) 2018, Texas State University. All rights reserved.

Redistribution and usage in source and binary form, with or without
modification, is only permitted for educational use.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR
ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
(INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

Author: Martin Burtscher
*/

#include <stdlib.h>
#include <stdio.h>
#include "timer.h"
#include "fractal.h"
#include <math.h>

static const double Delta = 0.001;
static const double xMid =  0.23701;
static const double yMid =  0.521;

/* Create a CUDA Curnal*/
__global__ void computeFractal(unsigned char *pic, int width, int height, int num_frames, double aspect_ratio) {
 // const double aspect_ratio = (double)width/height;  
  /* Compute global thread index*/
  int frame = blockIdx.z * blockDim.z+ threadIdx.z;
  int row = blockIdx.y * blockDim.y+ threadIdx.y;
  int col = blockIdx.x * blockDim.x+ threadIdx.x; 
   

  /* Check if the thread has work to do*/
  if((frame < num_frames) && (row < height) && (col < width)){ 

  
  /* Compute deltal direcly*/
  double delta = Delta * pow(0.98, frame);
 
  /* Computing pixel coordinates*/ 
  const double x0 = xMid - delta * aspect_ratio;
  const double y0 = yMid - delta;
  const double dx = 2.0 * delta * aspect_ratio / width;
  const double dy = 2.0 * delta / height;
  const double cy = y0 + row * dy;
  const double cx = x0 + col * dx;
  
  /* Compute fractal value ---- this part stays the same as the serial version */
  double x = cx;
  double y = cy;
  int depth = 256;
  
  double x2, y2;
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

  cudaDeviceSynchronize();
  /* start time */
  GET_TIME(start);
  const double aspect_ratio = (double)width/height;
  
  /* determine grid and block size*/
  dim3 threads_per_block(16,32,1);
  dim3 block_per_grid((width + threads_per_block.x -1) / threads_per_block.x , (height + threads_per_block.y -1)/ threads_per_block.y, (num_frames + threads_per_block.z -1)/ threads_per_block.z);
  
  /* launch the kernel*/
  computeFractal<<<block_per_grid, threads_per_block>>>(device_pic, width, height, num_frames, aspect_ratio);
  cudaDeviceSynchronize();
  /* end time */
  GET_TIME(end);

  /* copy results back to the host(CPU)*/
  cudaMemcpy(host_pic, device_pic, num_frames * height * width* sizeof(unsigned char), cudaMemcpyDeviceToHost);

 
  double elapsed = end - start;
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
