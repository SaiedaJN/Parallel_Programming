#include <stdlib.h>
#include <stdio.h>
#include "timer.h"
#include "fractal.h"

static const float Delta = 0.001f;
static const float xMid =  0.23701f;
static const float yMid =  0.521f;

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

  /* allocate image array */
  unsigned char *pic = malloc(num_frames * height * width * sizeof(unsigned char));

  /* start time */
  GET_TIME(start);

  /* compute frames */
  const float aspect_ratio = (float)width/height;
  float delta = Delta;
  for (int frame = 0; frame < num_frames; frame++) {

    const float x0 = xMid - delta * aspect_ratio;
    const float y0 = yMid - delta;
    const float dx = 2.0f * delta * aspect_ratio / width;
    const float dy = 2.0f * delta / height;
    
    for (int row = 0; row < height; row++) {

      const float cy = y0 + row * dy;
      
      for (int col = 0; col < width; col++) {

        const float cx = x0 + col * dx;
        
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
        
        pic[frame * height * width + row * width + col] = (unsigned char)depth;
      
      }

    }

    delta *= 0.98f;

  }

  /* end time */
  GET_TIME(end);
  float elapsed = end - start;
  printf("Serial compute time: %.4f s\n", elapsed);

  /* write frames to BMP files */
  if ((width <= 320) && (num_frames <= 100)) { /* do not write if images large or many */
    for (int frame = 0; frame < num_frames; frame++) {
      char name[32];
      sprintf(name, "fractal%d.bmp", frame + 1000);
      writeBMP(width, height, &pic[frame * height * width], name);
    }
  }

  free(pic);

  return 0;
} /* main */