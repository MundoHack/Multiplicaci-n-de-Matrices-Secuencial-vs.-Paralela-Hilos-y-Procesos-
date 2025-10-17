#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/time.h>
#include <sys/mman.h>

#define MAX_PROCESOS 32

// Función para llenar la matriz con números aleatorios
void llenarMatriz(double *matriz, int n) {
    for (int i = 0; i < n * n; i++) {
        matriz[i] = (double)rand() / RAND_MAX;
    }
}

// Obtener tiempo actual en segundos
double get_time() {
    struct timeval t;
    gettimeofday(&t, NULL);
    return t.tv_sec + t.tv_usec / 1e6;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Uso: %s <dimension> <num_procesos>\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);
    int num_procesos = atoi(argv[2]);

    if (n <= 0 || num_procesos <= 0 || num_procesos > MAX_PROCESOS) {
        fprintf(stderr, "Dimensión o número de procesos no válido.\n");
        return 1;
    }

    // Reservar memoria compartida para matrices
    double *A = mmap(NULL, n * n * sizeof(double),
                     PROT_READ | PROT_WRITE,
                     MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    double *B = mmap(NULL, n * n * sizeof(double),
                     PROT_READ | PROT_WRITE,
                     MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    double *C = mmap(NULL, n * n * sizeof(double),
                     PROT_READ | PROT_WRITE,
                     MAP_SHARED | MAP_ANONYMOUS, -1, 0);

    if (!A || !B || !C) {
        fprintf(stderr, "Error reservando memoria compartida.\n");
        return 1;
    }

    srand((unsigned int)time(NULL));
    llenarMatriz(A, n);
    llenarMatriz(B, n);

    double start = get_time();

    // Crear procesos hijos
    pid_t pids[MAX_PROCESOS];
    for (int i = 0; i < num_procesos; i++) {
        pids[i] = fork();
        if (pids[i] < 0) {
            perror("Error creando proceso");
            return 1;
        } else if (pids[i] == 0) {
            // Proceso hijo
            int inicio_fila = (i * n) / num_procesos;
            int fin_fila = ((i + 1) * n) / num_procesos;

            for (int fila = inicio_fila; fila < fin_fila; fila++) {
                for (int col = 0; col < n; col++) {
                    double suma = 0.0;
                    for (int k = 0; k < n; k++) {
                        suma += A[fila * n + k] * B[k * n + col];
                    }
                    C[fila * n + col] = suma;
                }
            }
            exit(0); // Importante: el hijo termina aquí
        }
    }

    // Esperar a que terminen los hijos
    for (int i = 0; i < num_procesos; i++) {
        waitpid(pids[i], NULL, 0);
    }

    double end = get_time();
    long micros = (long)((end - start) * 1e6);
    printf("%ld\n", micros);

    // Liberar memoria compartida
    munmap(A, n * n * sizeof(double));
    munmap(B, n * n * sizeof(double));
    munmap(C, n * n * sizeof(double));

    return 0;
}
