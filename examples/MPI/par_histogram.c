#include <stdio.h>
#include <stdlib.h>
/*** TODO #1  ***/
#include <mpi.h>

/*---------------------------------------------------------------------
 * Function:  Print_histo
 * Purpose:   Print a histogram.  The number of elements in each
 *            bin is shown by an array of X's.
 * In args:   bin_maxes:   the max value for each bin
 *            bin_counts:  the number of elements in each bin
 *            bin_count:   the number of bins
 *            min_meas:    the minimum possible measurment
 */
void Print_histo(
        float  bin_maxes[]   /* in */, 
        int    bin_counts[]  /* in */, 
        int    bin_count     /* in */, 
        float  min_meas      /* in */) {
   int i, j;
   float bin_max, bin_min;

   for (i = 0; i < bin_count; i++) {
      bin_max = bin_maxes[i];
      bin_min = (i == 0) ? min_meas: bin_maxes[i-1];
      printf("%.3f-%.3f:\t", bin_min, bin_max);
      for (j = 0; j < bin_counts[i]; j++)
         printf("X");
      printf("(%d) \n",bin_counts[i]);
   }
}  /* Print_histo */

int Which_bin(float data, float bin_maxes[], int bin_count, float min_meas) {
   int bottom = 0, top =  bin_count-1, mid;
   float bin_max, bin_min;

   while (bottom <= top) {
      mid = (bottom + top)/2;
      bin_max = bin_maxes[mid];
      bin_min = (mid == 0) ? min_meas : bin_maxes[mid-1];
      if (data >= bin_max) 
         bottom = mid+1;
      else if (data < bin_min)
         top = mid-1;
      else
         return mid;
   }

   /* Whoops! */
   fprintf(stderr, "Data = %f doesn't belong to a bin!\n", data);
   fprintf(stderr, "Quitting\n");
   exit(-1);
}  /* Which_bin */

int main(int argc, char* argv[]) {
   int bin_count, data_count;
   int* bin_counts;
   float min_meas, max_meas, bin_width;
   float *data, *bin_maxes;

   /*** TODO #2 ***/
   MPI_Init(&argc, &argv);
     
   /*** TODO #3 ***/
   int numprocs, myrank;
   MPI_Comm_size(MPI_COMM_WORLD, &numprocs);
   MPI_Comm_rank(MPI_COMM_WORLD, &myrank);

   /* Check and get command line args */
   /*** TODO #4 ***/
   if (myrank == 0) {
     printf("Enter <bin_count> <min_meas> <max_meas> <data_count>\n");
     scanf("%d %f %f %d", &bin_count, &min_meas, &max_meas, &data_count);
   }

   /*** TODO #5 ***/
   MPI_Bcast(&bin_count, 1, MPI_INT, 0, MPI_COMM_WORLD);
   MPI_Bcast(&data_count, 1, MPI_INT, 0, MPI_COMM_WORLD);
   MPI_Bcast(&min_meas, 1, MPI_FLOAT, 0, MPI_COMM_WORLD);
   MPI_Bcast(&max_meas, 1, MPI_FLOAT, 0, MPI_COMM_WORLD);

   /* Allocate arrays needed */
   bin_maxes = malloc(bin_count*sizeof(float));
   bin_counts = malloc(bin_count*sizeof(int));
   data = malloc(data_count*sizeof(float));
   
   /*** TODO #6 ***/
   int local_data_count = data_count/numprocs;
   int *global_bin_counts = malloc(bin_count*sizeof(int));
   float *local_data = malloc(local_data_count*sizeof(float));

   /* Generate the data */
   srandom(0);
   for (int i = 0; i < data_count; i++)
      data[i] = min_meas + (max_meas - min_meas)*random()/((double) RAND_MAX);

   /*** TODO #7 ***/
   MPI_Scatter(data, local_data_count, MPI_FLOAT, local_data, local_data_count, MPI_FLOAT, 0, MPI_COMM_WORLD);

   /* Create bins for storing counts */
   bin_width = (max_meas - min_meas)/bin_count;
   for (int i = 0; i < bin_count; i++) {
      bin_maxes[i] = min_meas + (i+1)*bin_width;
      bin_counts[i] = 0;
   }

   /* Count number of values in each bin */
   /*** TODO #8 ***/
   for (int i = 0; i < local_data_count; i++) {
      int bin = Which_bin(local_data[i], bin_maxes, bin_count, min_meas);
      bin_counts[bin]++;
   }

   /*** TODO #9 ***/
   MPI_Reduce(bin_counts, global_bin_counts, bin_count, MPI_FLOAT, MPI_SUM, 0, MPI_COMM_WORLD);

   /* Print the histogram */
   /*** TODO #10 ***/
   if (myrank == 0) {
     Print_histo(bin_maxes, global_bin_counts, bin_count, min_meas);
   }

   free(data);
   free(local_data);
   free(bin_maxes);
   free(bin_counts);
   free(global_bin_counts);
   
   /*** TODO #11 ***/
   MPI_Finalize();

   return 0;

}  /* main */