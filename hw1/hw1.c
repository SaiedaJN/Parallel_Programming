#include <stdio.h>
#include <stdlib.h>
#include <math.h>



void matrixArrayOfArrays(int m, int n) {
    //STEP A: declare and allocate arrays
    float **arr = (float **)malloc(m*sizeof(float*));
    
    for(int i=0; i<m; i++){
        arr[i] = (float *)malloc(n*sizeof(float));
    }

    //STEP B: fill in the array
    int x = 1;
    for(int i=0; i<m; i++){
        for(int j=0; j<n; j++){
            arr[i][j]= (float)x++;
        }
    }

    //STEP C: print the array
    for(int i = 0; i<m; i++){
        for(int j=0; j<n; j++){
            printf("%f\t",arr[i][j]);
        }
        printf("\n");
    }
    
    //STEP D: print transposed
    for(int i = 0; i<n; i++){
        for(int j=0; j<m; j++){
            printf("%f\t",arr[j][i]);
        }
        printf("\n");
    }    

     //STEP E: free arrays
    for(int i = 0; i<m; i++){
        free(arr[i]);
    }
    free(arr);
}


void matrixOneBigArray(int m, int n) {
    //STEP A: allocate arrays
    float **arr = (float **)malloc(m*sizeof(float*));
    *arr = (float *)malloc(m*n*sizeof(float));

    //STEP B: setting each pointer to the beginning of a row in the array
    for(int i=0; i<m; i++){
        arr[i] = *arr + i*n;
    }

    //STEP C: Fill the array
    int x = 1;
    for(int i=0; i<m; i++){
        for(int j=0; j<n; j++){
            arr[i][j]= (float)x++;
        }
    }

     //STEP C: print the array
    for(int i = 0; i<m; i++){
        for(int j=0; j<n; j++){
            printf("%f\t",arr[i][j]);
        }
        printf("\n");
    }
    
    //STEP D: print transposed
    for(int i = 0; i<n; i++){
        for(int j=0; j<m; j++){
            printf("%f\t",arr[j][i]);
        }
        printf("\n");
    }    

    
    //STEP F: free arrays
    free(*arr);
    free(arr);

}


int main(int argc, char *argv[]) {
    int m = 5, n = 6;
    matrixArrayOfArrays(m,n);
    matrixOneBigArray(m,n);
    return 0;
    
}


