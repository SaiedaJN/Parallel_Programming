#include <stdio.h>

unsigned long int size_of_var(float **a) {
    return sizeof(a);
}

#define M 2
#define N 10

int main() {
    
    printf("sizeof(float) = %ld\n", sizeof(float));

    float (*a)[10];

    printf("sizeof(a) = %ld\n", sizeof(a));
    //printf("sizeofvar(a) = %ld\n", size_of_var(a));
    // for (int i=0; i<N; i++) {
    //     (*a)[i] = 0.;
    // }

}



    
    //printf("sizeof(b) = %ld\n", sizeof(b));
    //printf("size_of_var(a) = %ld\n", size_of_var(a));
    //printf("sizeof(a[][10]) = %ld\n", sizeof(a));
    //printf("sizeof(a[][10]) = %ld\n", size_of_array(a));

