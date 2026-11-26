
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

pthread_mutex_t candado = PTHREAD_MUTEX_INITIALIZER;

void *trabajador(void *arg) {
    int id = *(int *)arg;
    printf("Hilo %d: esperando el candado\n", id);
    pthread_mutex_lock(&candado);
    printf("Hilo %d: entro a la seccion critica\n", id);

    sleep(2);

    printf("Hilo %d: salgo de la seccion critica\n", id);
    pthread_mutex_unlock(&candado);
    return NULL;
}

int main() {

    pthread_t h1, h2;

    int id1 = 1;
    int id2 = 2;

    pthread_create(&h1, NULL, trabajador, &id1);
    pthread_create(&h2, NULL, trabajador, &id2);

    pthread_join(h1, NULL);
    pthread_join(h2, NULL);

    pthread_mutex_destroy(&candado);

    return 0;
}
