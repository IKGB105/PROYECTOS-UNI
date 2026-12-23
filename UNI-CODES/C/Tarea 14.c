// Ejercicio #6
// IKGB

#include <stdio.h>

int N1, N2, N3;
int Sum, Mult, Rest;

int main(){
    printf("Dame el primer numero entero ");
    scanf("%i", &N1);
    printf("Dame el segundo numero entero ");
    scanf("%i", &N2);
    printf("Dame el tercer numero entero ");
    scanf("%i", &N3);

    Sum = N1 + N2 + N3;
    Rest = N1 - N2 - N3;
    Mult = N1 * N2 * N3;
    printf("Esto es la suma de N1, N2 y N3: %i", Sum);
    printf( "\n");
    printf("Esto es la resta de N1, N2 y N3: %i", Rest);
    printf( "\n");
    printf("Esto es la multiplicacion deN1, N2 y N3: %i", Mult);
    printf( "\n");
    return 0;
}