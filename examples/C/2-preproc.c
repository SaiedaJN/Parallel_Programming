#include <stdio.h>

#define N 100

int a[N];

int main() {
    #ifdef DEBUG
        printf("Entering for loop with N=%d\n", N);
    #endif
    for (int i=0; i<N; i++)
        a[i] = i;
    #ifdef DEBUG
        printf("Exiting for loop.\n");
    #endif
}
//Compile with cc –DDEBUG file.c