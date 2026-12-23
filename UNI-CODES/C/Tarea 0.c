// Ejercicio #6
// IKGB

// Librerias

#include <stdio.h>

int N1, N2;
int Sum, Mult, Rest;

int main(){
    N1 = 16;
    N2 = 22;
    Sum = N1 + N2;
    Rest = N1 - N2;
    Mult = N1 * N2;
    printf("Esto es la suma de N1 y N2: %i", Sum);
    printf( "\n");
    printf("Esto es la resta de N1 y N2: %i", Rest);
    printf( "\n");
    printf("Esto es la multiplicacion de N1 y N2: %i", Mult);
    printf( "\n");
    return 0;
}