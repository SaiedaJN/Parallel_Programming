#include <stdio.h>

#define N 10

int main() {

	int a[N];

	for (int i=0; i<N; i++) {
		a[i] = i;
	}

	int sum = 0;

	for (int i=0; i<N; i++) {
		sum += a[i];
    }

	printf("The sum is %d\n", sum);

}