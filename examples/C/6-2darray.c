#include <stdio.h>

#define M 2
#define N 3

int a[N][M];

int main() {
    // initialize...
    for (int i=0; i<M; i++)
        for (int j=0; j<N; j++)
            a[i][j] = i*N+j;
    // print...
    for (int i=0; i<M; i++) {
        for (int j=0; j<N; j++)
            printf("%d ", a[i][j]);
        printf("\n");
    }
}