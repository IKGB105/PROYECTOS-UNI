// TRABAJO DE UN CIRCULO
// IKGB

#include<stdio.h>

int main(){
    int Rad, AR, CIRC;
    const float Pi = 3.14159265358979323846264338327950; 
    printf("Introdusca el radio ");
    if (Rad != 15){
        scanf("%i", &Rad);
        AR = Pi * (Rad * Rad);
        CIRC = 2* Pi * Rad;
        printf("El Area del circulo es: %d", AR);
        printf("\n");
        printf("La circunferencia del circulo es: %d", CIRC);}

}