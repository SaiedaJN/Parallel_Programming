#include <stdlib.h>
#include <stdio.h>

#define ELEM(b,i,j) (b[i*(M)+j])

int main() {

    // allocate...
    int *b = (int*)malloc(N*M*sizeof(int));
    int **a = (int**)malloc(N*sizeof(int*));
    for (int i=0; i<N; i++)
        a[i] = (int*)malloc(M*sizeof(int));
    
    // initialize...
    for (int i=0; i<N; i++)
        for (int j=0; j<M; j++) {
            a[i][j] = i*M+j;
            ELEM(b,i,j) = a[i][j];
        }
    // print...
    for (int i=0; i<N; i++) {
        for (int j=0; j<M; j++)
            printf("%2d ", a[i][j]);
        printf("\n");
    }

    for (int i=0; i<N; i++) {
        for (int j=0; j<M; j++)
            printf("%2d ", ELEM(b,i,j));
        printf("\n");
    }

    // free...
    for (int i=0; i<N; i++)
        free(a[i]);
    free(a);
    free(b);

}