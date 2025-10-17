/* Secuencial compatible con C89 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>

// Función para llenar la matriz con números aleatorios
void llenarMatriz(double *matriz, int n) {
    int i;  // Declaración fuera del for
    for (i = 0; i < n * n; i++) {
        matriz[i] = (double)rand() / RAND_MAX;
    }
}

// Función para multiplicar matrices de forma secuencial
void multiplicarMatrices(double *A, double *B, double *C, int n) {
    int i, j, k;   // Declaración fuera de los for
    double suma;

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            suma = 0.0;
            for (k = 0; k < n; k++) {
                suma += A[i * n + k] * B[k * n + j];
            }
            C[i * n + j] = suma;
        }
    }
}

int main(int argc, char *argv[]) {
    int n;
    double *A, *B, *C;
    struct timeval start, end;
    long seconds, micros;

    if (argc != 2) {
        fprintf(stderr, "Uso: %s <dimension>\n", argv[0]);
        return 1;
    }

    n = atoi(argv[1]);
    if (n <= 0) {
        fprintf(stderr, "La dimensión debe ser un entero positivo.\n");
        return 1;
    }

    // Reservar memoria para las matrices
    A = (double *)malloc(n * n * sizeof(double));
    B = (double *)malloc(n * n * sizeof(double));
    C = (double *)malloc(n * n * sizeof(double));

    if (A == NULL || B == NULL || C == NULL) {
        fprintf(stderr, "Error al reservar memoria.\n");
        return 1;
    }

    // Llenar matrices A y B
    srand(time(NULL));
    llenarMatriz(A, n);
    llenarMatriz(B, n);

    gettimeofday(&start, NULL);

    // Realizar la multiplicación
    multiplicarMatrices(A, B, C, n);

    gettimeofday(&end, NULL);

    // Calcular y mostrar el tiempo de ejecución en microsegundos
    seconds = end.tv_sec - start.tv_sec;
    micros = ((seconds * 1000000) + end.tv_usec) - (start.tv_usec);
    printf("%ld\n", micros);

    // Liberar memoria
    free(A);
    free(B);
    free(C);

    return 0;
}

