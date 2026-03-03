#include <stdio.h>

#define X "Hello, class!"

int main() {
    #ifndef X
        printf("Hello, world!\n");
    #else
        printf("%s\n",X);
    #endif
}