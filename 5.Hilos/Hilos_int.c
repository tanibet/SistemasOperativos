#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void *funcion_hilo(void *arg) {
    int *ptr = (int *)arg;
    int resultado = *ptr + 10;

    int *ret = malloc(sizeof(int));
    *ret = resultado;

    free(ptr); // liberar memoria del argumento
    return (void *)ret;
}

int main() {
    pthread_t hilo;

    int *numero = malloc(sizeof(int));
    *numero = 7;

    pthread_create(&hilo, NULL, funcion_hilo, (void *)numero);

    void *resultado_hilo;
    pthread_join(hilo, &resultado_hilo);

    int resultado = *(int *)resultado_hilo;
    printf("Main: resultado recibido = %d\n", resultado);

    free(resultado_hilo);
    return 0;
}