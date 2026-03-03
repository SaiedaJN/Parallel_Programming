#include <stdio.h>

struct _show {
    int channel; // this is an int field
    char * name; // this is a string field
    double cost; // this is a double field
    double cost2;
};

struct _show show;

typedef struct _show Show;

Show* pshow = &show;

int main() {

    show.channel = 10;
    show.name = "The 372 Show";
    show.cost = 100000.00;

    pshow->name = "The 372 Pointer Show";

    printf("%s\n",show.name);

    printf("sizeof(show) = %ld\n", sizeof(show));

}