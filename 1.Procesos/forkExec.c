#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

void ejecutar_programa(int numero) {
    char argumento[10];

    sprintf(argumento, "%d", numero);

    printf("Hijo %d PID=%d: ejecutando fibo...\n", numero, getpid());

    execl("./fibo", argumento, NULL);

    // Solo se ejecuta si exec falla
    perror("Error al ejecutar exec");
    exit(EXIT_FAILURE);
}


int main() {

    for (int i = 0; i < 10; i++) {

        pid_t pid = fork();

        if (pid < 0) {
            perror("Error en fork");
            exit(EXIT_FAILURE);
        }

        if (pid == 0) {
            // Código ejecutado solamente por el hijo
            printf("Hijo creado: PID=%d, PPID=%d\n",getpid(), getppid());

            ejecutar_programa(i + 1);

            // No debería llegar aquí si exec funciona
            exit(EXIT_FAILURE);
        }
    }

    // Solo el proceso original llega aquí
    printf("Padre: se crearon los 10 procesos\n");

    for (int i = 0; i < 10; i++) {
        wait(NULL);
    }

    printf("Padre: todos los procesos terminaron\n");
    return 0;
}
