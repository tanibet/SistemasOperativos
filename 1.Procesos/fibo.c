#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[]) {


    int n = atoi(argv[0]);

    printf("Soy el hijo %d. PID=%d\n", n, getpid());

    int a = 0;
    int b = 1;

    for (int i = 0; i < n; i++) {
        printf("%d ", a);

        int siguiente = a + b;
        a = b;
        b = siguiente;
    }

    printf("\n");

    return 0;
}