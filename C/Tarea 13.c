/*##############################################
| Nombre del programa: Act15.c
| Proposito: Escribe un programa en C que, al 
| recibir como dato una matriz, calcule su traspuesta.
|
| Fecha Nombre 
|-----------------------------------------------
| 26/11/2023 IKGB
##############################################*/

#include <stdio.h>

void lecturaMat(int filas, int columnas, int mat[filas][columnas]);
void matrizTrans(int filas, int columnas, int mat[filas][columnas], int matrizT[columnas][filas]);
void imprimeMat(int filas, int columnas, int mat[filas][columnas], int matrizT[columnas][filas]);

int main() {
    int filas, columnas;

    printf("Introduce el número de filas que se desea en la matriz: ");
    scanf("%d", &filas);

    printf("Introduce el número de columnas que se desea en la matriz: ");
    scanf("%d", &columnas);

    int mat[filas][columnas];
    int matrizT[columnas][filas];

    lecturaMat(filas, columnas, mat);
    matrizTrans(filas, columnas, mat, matrizT);
    imprimeMat(filas, columnas, mat, matrizT);

    return 0;
}

void lecturaMat(int filas, int columnas, int mat[filas][columnas]) {
    printf("Introduce los elementos de la matriz (%dx%d):\n", filas, columnas);

    for (int i = 0; i < filas; ++i) {
        for (int j = 0; j < columnas; ++j) {
            printf("Matriz[%d][%d]: ", i + 1, j + 1);
            scanf("%d", &mat[i][j]);
        }
    }
}

void matrizTrans(int filas, int columnas, int mat[filas][columnas], int matrizT[columnas][filas]) {
    for (int i = 0; i < filas; ++i) {
        for (int j = 0; j < columnas; ++j) {
            matrizT[j][i] = mat[i][j];
        }
    }
}

void imprimeMat(int filas, int columnas, int mat[filas][columnas], int matrizT[columnas][filas]) {
    printf("\nMatriz ingresada originalmente:\n");
    for (int i = 0; i < filas; ++i) {
        for (int j = 0; j < columnas; ++j) {
            printf("%d\t", mat[i][j]);
        }
        printf("\n");
    }

    printf("\nMatriz Traspuesta:\n");
    for (int i = 0; i < columnas; ++i) {
        for (int j = 0; j < filas; ++j) {
            printf("%d\t", matrizT[i][j]); 
        }
        printf("\n");
    }
}
