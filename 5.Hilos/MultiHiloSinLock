
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_HILOS 5
#define ITERACIONES 100000

int contador = 0;

void *incrementar(void *arg) {
    int id = *(int *)arg;

    for (int i = 0; i < ITERACIONES; i++) {
        contador++;
    }

    printf("Hilo %d terminado\n", id);

    return NULL;
}

int main() {
    pthread_t hilos[NUM_HILOS];
    int ids[NUM_HILOS];

    for (int i = 0; i < NUM_HILOS; i++) {
        ids[i] = i + 1;
        pthread_create(&hilos[i], NULL, incrementar, &ids[i]);
    }

    for (int i = 0; i < NUM_HILOS; i++) {
        pthread_join(hilos[i], NULL);
    }

    printf("\nContador final: %d\n", contador);
    printf("Resultado esperado: %d\n",
           NUM_HILOS * ITERACIONES);

    return 0;
}
