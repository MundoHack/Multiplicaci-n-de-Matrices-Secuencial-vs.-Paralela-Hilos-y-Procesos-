// usando hilos para MultiMatriz

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <sys/time.h>

#define MAX_HILOS 32 // Usar el número de hilos de la máquina de prueba

// Estructura para pasar datos a los hilos
typedef struct {
    int id_hilo;
    int num_hilos;
    int n;
    double *A;
    double *B;
    double *C;
} DatosHilos;

// Función para llenar la matriz con números aleatorios
void llenarMatriz(double *matriz, int n) {
    int i;
    for (i = 0; i < n * n; i++) {
        matriz[i] = (double)rand() / RAND_MAX;
    }
}

// Función que ejecuta cada hilo
void *trabajoHilo(void *arg) {
    DatosHilos *datos = (DatosHilos *)arg;
    int n = datos->n;
    int inicio_fila, fin_fila, i, j, k;
    double suma;

    // Calcular el rango de filas para este hilo
    inicio_fila = (datos->id_hilo * n) / datos->num_hilos;
    fin_fila = ((datos->id_hilo + 1) * n) / datos->num_hilos;

    for (i = inicio_fila; i < fin_fila; i++) {
        for (j = 0; j < n; j++) {
            suma = 0.0;
            for (k = 0; k < n; k++) {
                suma += datos->A[i * n + k] * datos->B[k * n + j];
            }
            datos->C[i * n + j] = suma;
        }
    }

    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    int n, num_hilos;
    double *A, *B, *C;
    pthread_t *hilos;
    DatosHilos *datos_hilos;
    int i;
    struct timeval start, end;
    long seconds, micros;

    if (argc != 3) {
        fprintf(stderr, "Uso: %s <dimension> <num_hilos>\n", argv[0]);
        return 1;
    }

    n = atoi(argv[1]);
    num_hilos = atoi(argv[2]);

    if (n <= 0 || num_hilos <= 0 || num_hilos > MAX_HILOS) {
        fprintf(stderr, "Dimensión o número de hilos no válido.\n");
        return 1;
    }

    A = (double *)malloc(n * n * sizeof(double));
    B = (double *)malloc(n * n * sizeof(double));
    C = (double *)malloc(n * n * sizeof(double));

    if (A == NULL || B == NULL || C == NULL) {
        fprintf(stderr, "Error al reservar memoria.\n");
        return 1;
    }

    srand(time(NULL));
    llenarMatriz(A, n);
    llenarMatriz(B, n);

    hilos = (pthread_t *)malloc(num_hilos * sizeof(pthread_t));
    datos_hilos = (DatosHilos *)malloc(num_hilos * sizeof(DatosHilos));

    gettimeofday(&start, NULL);

    // Crear los hilos
    for (i = 0; i < num_hilos; i++) {
        datos_hilos[i].id_hilo = i;
        datos_hilos[i].num_hilos = num_hilos;
        datos_hilos[i].n = n;
        datos_hilos[i].A = A;
        datos_hilos[i].B = B;
        datos_hilos[i].C = C;
        pthread_create(&hilos[i], NULL, trabajoHilo, (void *)&datos_hilos[i]);
    }

    // Esperar a que todos los hilos terminen
    for (i = 0; i < num_hilos; i++) {
        pthread_join(hilos[i], NULL);
    }

    gettimeofday(&end, NULL);

    seconds = end.tv_sec - start.tv_sec;
    micros = ((seconds * 1000000) + end.tv_usec) - (start.tv_usec);
    printf("%ld\n", micros);

    free(A);
    free(B);
    free(C);
    free(hilos);
    free(datos_hilos);

    return 0;
}

