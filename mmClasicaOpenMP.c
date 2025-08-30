/*#######################################################################################
 #* Fecha: 2025-08-18
 #* Autor: Jorge Esteban Gomez
 #* Tema:
 #*   - Programa Multiplicación de Matrices algoritmo clásico (doble precisión)
 #*   - Paralelismo con OpenMP
######################################################################################*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <omp.h>

struct timeval inicio, fin;

static inline void InicioMuestra(void) {
    gettimeofday(&inicio, (void *)0);
}

static inline void FinMuestra(void) {
    gettimeofday(&fin, (void *)0);
    fin.tv_usec -= inicio.tv_usec;
    fin.tv_sec  -= inicio.tv_sec;
    double tiempo = (double)(fin.tv_sec * 1000000 + fin.tv_usec);
    printf("%9.0f \n", tiempo);
}

static void impMatrix(const double *matrix, int D) {
    if (D < 9) {
        printf("\n");
        for (int i = 0; i < D * D; i++) {
            if (i % D == 0) printf("\n");
            printf("%.2f ", matrix[i]);
        }
        printf("\n**-----------------------------**\n");
    }
}

static void iniMatrix(double *m1, double *m2, int D) {
    for (int i = 0; i < D * D; i++) {
        m1[i] = (double)(i * 2.0);
        m2[i] = (double)(i + 2.0);

    }
}

static void multiMatrix(const double *mA, const double *mB, double *mC, int D) {
    #pragma omp parallel for collapse(2)
    for (int i = 0; i < D; i++) {
        for (int j = 0; j < D; j++) {
            double suma = 0.0;
            const double *pA = mA + i * D;
            const double *pB = mB + j;
            for (int k = 0; k < D; k++, pA++, pB += D) {
                suma += (*pA) * (*pB);
            }
            mC[i * D + j] = suma;
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("\n Use: $./MM_ejecutable SIZE Hilos \n\n");
        return 0;
    }
    int N  = atoi(argv[1]);
    int TH = atoi(argv[2]);

    double *matrixA = (double *)calloc((size_t)N * N, sizeof(double));
    double *matrixB = (double *)calloc((size_t)N * N, sizeof(double));
    double *matrixC = (double *)calloc((size_t)N * N, sizeof(double));

    srand((unsigned)time(NULL));
    omp_set_num_threads(TH);

    iniMatrix(matrixA, matrixB, N);

    impMatrix(matrixA, N);
    impMatrix(matrixB, N);

    InicioMuestra();
    multiMatrix(matrixA, matrixB, matrixC, N);
    FinMuestra();

    impMatrix(matrixC, N);
    /*Liberación de Memoria*/
    free(matrixA);
    free(matrixB);
    free(matrixC);
    return 0;
}
