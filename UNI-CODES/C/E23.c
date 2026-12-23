/*##############################################
| Nombre del programa: Ejemplo23.c
| Proposito:  Funciones y arreglos
| Fecha Nombre 
|-----------------------------------------------
| 08/11/2023 IKGB
##############################################*/

#include<stdio.h>
#include<math.h>

//Constantes
const int MAX = 20;

//Prototipado de funciones
//void lecturaArray(float [], int);
//void lecturaArray(float *, int);
//double sumaSquare(float *, int);

int main(void){

    float arrayNum[MAX];
    double res;
    lecturaArray(arrayNum, MAX);
    res = sumaSquare(arrayNum, MAX);
    printf("\nEl resultado de la sumatoria de los numeros elevados al cuadrado es: %lf", res);
    return 0;
}

// Implementacion de funciones
void lecturaArray(float A[], int tam){
    puts("Vamos a capturar los datos de tu vector");
    for(int i = 0; i < tam; i++){
        printf("\nDame el numero %d de tu vector", i+1);
        scanf("%f", &A[i]);
    }
}

double sumaSquare(float A[], int tam){

    double aux = 0;
    for(int i = 0; i < tam; i++){
        aux +=  (A[i]*A[i]);
    }
    return aux;
}