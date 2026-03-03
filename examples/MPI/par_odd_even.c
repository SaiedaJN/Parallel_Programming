#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mpi.h>

const int RMAX = 100;

/*-------------------------------------------------------------------
 * Function:  Usage
 * Purpose:   Print command line to start program
 * In arg:    program:  name of executable
 * Note:      Purely local, run only by process 0;
 */
void Usage(char* program) {
   fprintf(stderr, "usage:  srun -n <p> %s <n>\n",
       program);
   fprintf(stderr, "   - p: the number of processes \n");
   fprintf(stderr, "   - n: number of elements in the list");
   fprintf(stderr, " (must be evenly divisible by p)\n");
   fflush(stderr);
}  /* Usage */


/*-------------------------------------------------------------------
 * Function:    Get_args
 * Purpose:     Get and check command line arguments
 * Input args:  argc, argv, my_rank, p, comm
 * Output args: global_n_p, my_n_p, gi_p
 */
#ifdef MPI_INCLUDED
void Get_args(int argc, char* argv[], int* global_n_p, int* local_n_p, int my_rank, int p, MPI_Comm comm) {

   if (my_rank == 0) {
     if (argc != 2) {
        Usage(argv[0]);
        *global_n_p = -1;  /* Bad args, quit */
     } else {
        *global_n_p = atoi(argv[1]);
        if (*global_n_p % p != 0) {
          Usage(argv[0]);
          *global_n_p = -1;
        }
     }
   }  /* my_rank == 0 */

   MPI_Bcast(global_n_p, 1, MPI_INT, 0, comm); 

   if (*global_n_p <= 0) {
      MPI_Finalize();
      exit(-1);
   }

   *local_n_p = *global_n_p/p;
#  ifdef DEBUG
   printf("Proc %d > gi = %c, global_n = %d, my_n = %d\n",
      my_rank, *gi_p, *global_n_p, *local_n_p);
   fflush(stdout);
#  endif

}  /* Get_args */
#endif

/*-------------------------------------------------------------------
 * Function:   Generate_list
 * Purpose:    Fill list with random ints
 * Input Args: my_n, my_rank
 * Output Arg: my_list
 */
void Generate_list(int my_list[], int my_n, int my_rank) {
   int i;

    srandom(my_rank+1);
    for (i = 0; i < my_n; i++)
       my_list[i] = random() % RMAX;

}  /* Generate_list */


/*-------------------------------------------------------------------
 * Function:   Print_global_list
 * Purpose:    Print the contents of the global list A
 * Input args:  
 *    n, the number of elements 
 *    A, the list
 * Note:       Purely local, called only by process 0
 */
#ifdef MPI_INCLUDED
void Print_global_list(int my_list[], int my_n, int my_rank, int p, MPI_Comm comm) {
   int* A;
   int i, n;

   if (my_rank == 0) {
      n = p*my_n;
      A = (int*) malloc(n*sizeof(int));
      MPI_Gather(my_list, my_n, MPI_INT, A, my_n, MPI_INT, 0, comm);
      printf("Global list:\n");
      for (i = 0; i < n; i++)
         printf("%d ", A[i]);
      printf("\n\n");
      free(A);
   } else {
      MPI_Gather(my_list, my_n, MPI_INT, A, my_n, MPI_INT, 0, comm);
   }

}  /* Print_global_list */
#endif

void Print_list(int my_list[], int my_n, int rank) {
   int i;
   printf("%d: ", rank);
   for (i = 0; i < my_n; i++)
      printf("%d ", my_list[i]);
   printf("\n");
}  /* Print_list */


/*-------------------------------------------------------------------
 * Function:   Print_local_lists
 * Purpose:    Print each process' current list contents
 * Input args: all
 * Notes:
 * 1.  Assumes all participating processes are contributing my_n 
 *     elements
 */
#ifdef MPI_INCLUDED
void Print_local_lists(int my_list[], int my_n, int my_rank, int p, MPI_Comm comm) {
   int*       A;
   int        q;
   MPI_Status status;

   if (my_rank == 0) {
      printf("Local lists:\n");
      A = (int*) malloc(my_n*sizeof(int));
      Print_list(my_list, my_n, my_rank);
      for (q = 1; q < p; q++) {
         MPI_Recv(A, my_n, MPI_INT, q, 0, comm, &status);
         Print_list(A, my_n, q);
      }
      printf("\n");
      free(A);
   } else {
      MPI_Send(my_list, my_n, MPI_INT, 0, 0, comm);
   }
}  /* Print_local_lists */
#endif


/*-------------------------------------------------------------------
 * Function:    Merge_low
 * Purpose:     Merge the smallest my_n elements in my_list
 *              and recv_list into temp_list.  Then copy temp_list
 *              back into my_list.
 * In args:     my_n, recv_list
 * In/out args: my_list
 * Scratch:     temp_list
 */
void Merge_low(
      int  my_list[],     /* in/out    */
      int  recv_list[],   /* in        */
      int  temp_list[],   /* scratch   */
      int  my_n        /* = n/p, in */) {
   int m_i, r_i, t_i;
   
   m_i = r_i = t_i = 0;
   while (t_i < my_n) {
      if (my_list[m_i] <= recv_list[r_i]) {
         temp_list[t_i] = my_list[m_i];
         t_i++; m_i++;
      } else {
         temp_list[t_i] = recv_list[r_i];
         t_i++; r_i++;
      }
   }

   memcpy(my_list, temp_list, my_n*sizeof(int));
}  /* Merge_low */


/*-------------------------------------------------------------------
 * Function:    Merge_high
 * Purpose:     Merge the largest my_n elements in my_list
 *              and recv_list into temp_list.  Then copy temp_list
 *              back into my_list.
 * In args:     my_n, recv_list
 * In/out args: my_list
 * Scratch:     temp_list
 */
void Merge_high(int my_list[], int recv_list[], int temp_list[], 
        int my_n) {
   int m_i, r_i, t_i;
   
   m_i = r_i = t_i = my_n-1;
   while (t_i >= 0) {
      if (my_list[m_i] >= recv_list[r_i]) {
         temp_list[t_i] = my_list[m_i];
         t_i--; m_i--;
      } else {
         temp_list[t_i] = recv_list[r_i];
         t_i--; r_i--;
      }
   }

   memcpy(my_list, temp_list, my_n*sizeof(int));
}  /* Merge_high */


/*-------------------------------------------------------------------
 * Function:    Compare
 * Purpose:     Compare 2 ints, return -1, 0, or 1, respectively, when
 *              the first int is less than, equal, or greater than
 *              the second.  Used by qsort.
 */
int Compare(const void* a_p, const void* b_p) {
   int a = *((int*)a_p);
   int b = *((int*)b_p);
   if (a < b)
      return -1;
   else if (a == b)
      return 0;
   else /* a > b */
      return 1;
}  /* Compare */


/*-------------------------------------------------------------------
 * Function:    Odd_even_iter
 * Purpose:     One iteration of Odd-even transposition sort
 * In args:     my_n, phase, my_rank, p, comm
 * In/out args: my_list,
 * Scratch:     recv_list, temp_list
 */
#ifdef MPI_INCLUDED
void Odd_even_iter(int my_list[], int recv_list[], int temp_list[],
        int my_n, int phase, int even_partner, int odd_partner,
        int my_rank, int p, MPI_Comm comm) {
   MPI_Status status;

   if (phase % 2 == 0) {
      if (even_partner >= 0) {
         MPI_Sendrecv(my_list, my_n, MPI_INT, even_partner, 0, recv_list, my_n, MPI_INT, even_partner, 0, comm, &status);
         if (my_rank % 2 != 0)
            Merge_high(my_list, recv_list, temp_list, my_n);
         else
            Merge_low(my_list, recv_list, temp_list, my_n);
      }
   } else { /* odd phase */
      if (odd_partner >= 0) {
         MPI_Sendrecv(my_list, my_n, MPI_INT, odd_partner, 0, recv_list, my_n, MPI_INT, odd_partner, 0, comm, &status);
         if (my_rank % 2 != 0)
            Merge_low(my_list, recv_list, temp_list, my_n);
         else
            Merge_high(my_list, recv_list, temp_list, my_n);
      }
   }
}  /* Odd_even_iter */
#endif


/*-------------------------------------------------------------------
 * Function:    Sort
 * Purpose:     Sort local list, use odd-even sort to sort
 *              global list.
 * Input args:  my_n, my_rank, p, comm
 * In/out args: my_list 
 */
#ifdef MPI_INCLUDED
void Sort(int my_list[], int my_n, int my_rank, int p, MPI_Comm comm) {
   int phase;
   int *recv_list, *temp_list;
   int even_partner;  /* phase is even or left-looking */
   int odd_partner;   /* phase is odd or right-looking */

   /* Temporary storage used in merge-split */
   recv_list = (int*) malloc(my_n*sizeof(int));
   temp_list = (int*) malloc(my_n*sizeof(int));

   /* Find partners:  negative rank => do nothing during phase */
   if (my_rank % 2 != 0) {
      even_partner = my_rank - 1;
      odd_partner = my_rank +1;
      if (odd_partner == p) odd_partner = MPI_PROC_NULL;  // Idle during odd phase
   } else {
      even_partner = my_rank + 1;
      odd_partner = my_rank - 1;
      if (even_partner == p) even_partner = MPI_PROC_NULL;  // Idle during even phase
   }

   /* Sort local list using built-in quick sort */
   qsort(my_list, my_n, sizeof(int), Compare);

#  ifdef DEBUG
   printf("Proc %d > before loop in sort\n", my_rank);
   fflush(stdout);
#  endif

   for (phase = 0; phase < p; phase++)
      Odd_even_iter(my_list, recv_list, temp_list, my_n, phase, 
             even_partner, odd_partner, my_rank, p, comm);

   free(recv_list);
   free(temp_list);
}  /* Sort */
#else
#define SWAP(x, y) do { typeof(x) temp = x; x = y; y = temp; } while (0)
void Sort(int A[], int n) {

   /* bubble sort
   for (int k=n; k>1; k--) {
      for (int i=0; i<k-1; i++) {
         if (A[i] > A[i+1]) SWAP(A[i],A[i+1]);
      }
   }
   */

   /* odd even transposition sort */
   for (int phase=0; phase<n; phase++) {
      if (phase%2 == 0) {
         for (int i=0; i<n-1; i+=2) {
            if (A[i] > A[i+1]) SWAP(A[i],A[i+1]);
         }
      } else {
         for (int i=1; i<n-1; i+=2) {
            if (A[i] > A[i+1]) SWAP(A[i],A[i+1]);
         }
      }

      
   }

}
#endif


/*-------------------------------------------------------------------*/
int main(int argc, char* argv[]) {
   int my_n;
   int *my_list;

   MPI_Init(NULL, NULL);

#ifdef MPI_INCLUDED
   int global_n, p, my_rank;
   MPI_Comm comm = MPI_COMM_WORLD;
   MPI_Comm_size(comm, &p);
   MPI_Comm_rank(comm, &my_rank);

   Get_args(argc, argv, &global_n, &my_n, my_rank, p, comm);
#else
   my_n = atoi(argv[1]);
#endif

   my_list = (int*) malloc(my_n*sizeof(int));

   Generate_list(my_list, my_n, my_rank);

#ifdef MPI_INCLUDED
   Print_global_list(my_list, my_n, my_rank, p, comm);
   Print_local_lists(my_list, my_n, my_rank, p, comm);
#else
   Print_list(my_list, my_n, 0);
#endif

#  ifdef DEBUG
   printf("Proc %d > Before Sort\n", my_rank);
   fflush(stdout);
#  endif

#ifdef MPI_INCLUDED
   Sort(my_list, my_n, my_rank, p, comm);
#else
   Sort(my_list, my_n);
#endif

#  ifdef DEBUG
   Print_local_lists(my_list, my_n, my_rank, p, comm);
   fflush(stdout);
#  endif

#ifdef MPI_INCLUDED
   Print_global_list(my_list, my_n, my_rank, p, comm);
#else
   Print_list(my_list, my_n, 0);
#endif

   free(my_list);

   MPI_Finalize();

   return 0;
}  /* main */