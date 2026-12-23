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
    
    printf("Esto es la suma, resta y multiplicacion de N1, N2 y N3: %i", Sum);
    printf(", %i", Rest);
    printf(", %i", Mult);
    printf( "\n");
    return 0;
}